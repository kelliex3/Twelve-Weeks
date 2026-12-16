#pragma once

// The chat's wire core: the ext peer packet, the native v2 fragment group, the
// receiver (per-peer dedupe / reassembly) and the resender.

#include "chat-common.hpp"
#include "chat-text.hpp"

#include <array>
#include <cstring>

namespace net::chat::core {

    struct WirePacket {
        uint8_t data[kMaxEventBytes]{};
        uint8_t size = 0;
    };

    struct ParsedPacket {
        uint8_t  version  = 0;
        uint8_t  channel  = 0;
        uint16_t seq      = 0;
        uint16_t bytes    = 0;   // total text bytes (v2) or this packet's bytes (v1)
        uint8_t  index    = 0;
        uint8_t  count    = 0;
        uint16_t offset   = 0;   // v2 chunk's offset inside the total text
        const uint8_t* text = nullptr;
        size_t   textLen  = 0;
    };

    inline size_t TrimUtf8(const char* s, size_t n)
    {
        while (n > 0 && (static_cast<unsigned char>(s[n]) & 0xC0) == 0x80) n--;
        return n;
    }

    inline bool ParsePacket(const uint8_t* b, size_t len, ParsedPacket& out)
    {
        if (!b || len < 7) return false;
        out = ParsedPacket{};
        if (b[1] > kTeam) return false;
        const size_t bytes = static_cast<size_t>(b[4]) | (static_cast<size_t>(b[5]) << 8);
        if (!bytes || bytes > kLineBytes) return false;
        out.channel = b[1];
        out.seq = static_cast<uint16_t>(static_cast<unsigned>(b[2]) | (static_cast<unsigned>(b[3]) << 8));
        out.bytes = static_cast<uint16_t>(bytes);

        if (b[0] == kPacketVer) {
            if (len < 6 + bytes) return false;
            out.version = kPacketVer;
            out.count = 1;
            out.text = b + 6;
            out.textLen = bytes;
            return true;
        }
        if (b[0] == kFragmentVer) {
            if (len < 8 || b[6] >= b[7] || b[7] == 0 || b[7] > kMaxFragments) return false;
            const size_t chunkLen = len - 8;
            if (!chunkLen) return false;
            const size_t offset = static_cast<size_t>(b[6]) * kFragmentCap;
            if (offset >= bytes || offset + chunkLen > bytes) return false;
            out.version = kFragmentVer;
            out.index = b[6];
            out.count = b[7];
            out.offset = static_cast<uint16_t>(offset);
            out.text = b + 8;
            out.textLen = chunkLen;
            return true;
        }
        return false;
    }

    // Build one ext v1 packet for short text, or a v2 fragment group when the line
    // cannot fit one native event. Returns the number of packets written (0 = error).
    inline size_t BuildPackets(WirePacket* out, size_t cap, uint8_t channel,
        uint16_t seq, const char* text, size_t maxEventBytes = kMaxEventBytes)
    {
        if (!out || cap == 0 || !text || (channel != kMatch && channel != kTeam)) return 0;
        if (maxEventBytes < 7 || maxEventBytes > kMaxEventBytes) return 0;
        size_t total = std::strlen(text);
        if (total > kLineBytes) total = TrimUtf8(text, kLineBytes);
        if (!total) return 0;

        if (6 + total <= maxEventBytes) {
            out[0].data[0] = kPacketVer;
            out[0].data[1] = channel;
            out[0].data[2] = static_cast<uint8_t>(seq);
            out[0].data[3] = static_cast<uint8_t>(seq >> 8);
            out[0].data[4] = static_cast<uint8_t>(total);
            out[0].data[5] = static_cast<uint8_t>(total >> 8);
            std::memcpy(out[0].data + 6, text, total);
            out[0].size = static_cast<uint8_t>(6 + total);
            return 1;
        }
        if (maxEventBytes < 8 + kFragmentCap) return 0;   // native channel is 255 bytes

        size_t spans[kMaxFragments + 1]{};
        size_t count = 0;
        size_t at = 0;
        spans[0] = 0;
        while (at < total && count < kMaxFragments) {
            size_t end = std::min(total, at + kFragmentCap);
            end = TrimUtf8(text, end);
            if (end <= at) return 0;
            spans[++count] = end;
            at = end;
        }
        if (at < total || count < 2 || count > cap) return 0;

        for (size_t i = 0; i < count; i++) {
            const size_t begin = spans[i], end = spans[i + 1], n = end - begin;
            WirePacket& p = out[i];
            p = WirePacket{};
            p.data[0] = kFragmentVer;
            p.data[1] = channel;
            p.data[2] = static_cast<uint8_t>(seq);
            p.data[3] = static_cast<uint8_t>(seq >> 8);
            p.data[4] = static_cast<uint8_t>(total);
            p.data[5] = static_cast<uint8_t>(total >> 8);
            p.data[6] = static_cast<uint8_t>(i);
            p.data[7] = static_cast<uint8_t>(count);
            std::memcpy(p.data + 8, text + begin, n);
            p.size = static_cast<uint8_t>(8 + n);
        }
        return count;
    }

    struct Reassembled {
        uint8_t  channel = 0;
        uint16_t seq = 0;
        char text[kLineBytes]{};
    };

    // One receiver's dedupe + fragment assembly. A seq is accepted once per peer;
    // v2 fragments are keyed by (seq, index) and the line is emitted when all arrive.
    class Receiver {
    public:
        struct Seen {
            uint16_t seq = 0;
            uint8_t  index = 0;
            bool     used = false;
        };
        struct Assembly {
            bool     active = false;
            uint16_t seq = 0;
            uint8_t  channel = 0;
            uint8_t  count = 0;
            uint8_t  have = 0;
            uint16_t bytes = 0;
            char raw[kLineBytes]{};
        };

        void Reset()
        {
            for (auto& s : m_seen) s.fill(Seen{});
            for (auto& n : m_seenN) n = 0;
            for (auto& a : m_asm) a = Assembly{};
        }

        bool Accept(uint8_t slot, const uint8_t* data, size_t len, Reassembled& out)
        {
            if (!data || slot >= kMaxPeers) return false;
            ParsedPacket p;
            if (!ParsePacket(data, len, p)) return false;
            if (MarkSeen(slot, p.seq, p.version == kFragmentVer ? p.index : 0))
                return false;

            if (p.version == kPacketVer) {
                out = Reassembled{};
                out.channel = p.channel;
                out.seq = p.seq;
                return Clean(reinterpret_cast<const char*>(p.text), p.textLen,
                    out.text, sizeof(out.text), static_cast<int>(kMaxChars)) > 0;
            }

            Assembly* a = nullptr;
            for (Assembly& c : m_asm) {
                if (c.active && c.seq == p.seq && c.channel == p.channel) {
                    a = &c;
                    break;
                }
            }
            if (!a) {
                for (Assembly& c : m_asm) {
                    if (!c.active) { a = &c; break; }
                }
                if (!a) return false;
                *a = Assembly{};
                a->active = true;
                a->seq = p.seq;
                a->channel = p.channel;
                a->count = p.count;
                a->bytes = p.bytes;
            }
            if (a->count != p.count || a->bytes != p.bytes
                || p.index >= kMaxFragments || (a->have & (1u << p.index)))
                return false;
            if (p.offset + p.textLen > sizeof(a->raw)) return false;
            std::memcpy(a->raw + p.offset, p.text, p.textLen);
            a->have = static_cast<uint8_t>(a->have | (1u << p.index));
            if (a->have != static_cast<uint8_t>((1u << a->count) - 1)) return false;

            out = Reassembled{};
            out.channel = a->channel;
            out.seq = a->seq;
            const bool ok = Clean(a->raw, a->bytes, out.text, sizeof(out.text),
                static_cast<int>(kMaxChars)) > 0;
            *a = Assembly{};
            return ok;
        }

    private:
        bool MarkSeen(uint8_t slot, uint16_t seq, uint8_t index)
        {
            auto& list = m_seen[slot];
            for (size_t i = 0; i < m_seenN[slot]; i++)
                if (list[i].used && list[i].seq == seq && list[i].index == index)
                    return true;
            const size_t at = m_seenN[slot]++ % list.size();
            list[at] = Seen{ seq, index, true };
            return false;
        }

        std::array<std::array<Seen, kSeenPerPeer>, kMaxPeers> m_seen{};
        std::array<size_t, kMaxPeers> m_seenN{};
        std::array<Assembly, 4> m_asm{};
    };

    class Resender {
    public:
        void Add(const WirePacket& p, uint64_t now)
        {
            for (Pending& e : m_pending) {
                if (e.active) continue;
                e = Pending{};
                e.active = true;
                e.packet = p;
                e.step = 0;
                e.at = now;
                return;
            }
        }

        template <typename Fn>
        void Tick(uint64_t now, Fn&& send)
        {
            for (Pending& e : m_pending) {
                if (!e.active) continue;
                const uint64_t due = e.at + (e.step == 0 ? 150u : 450u);
                if (now < due) continue;
                send(e.packet);
                if (++e.step >= 2) e.active = false;
            }
        }

        void Reset()
        {
            for (Pending& e : m_pending) e = Pending{};
        }

    private:
        struct Pending {
            bool active = false;
            WirePacket packet{};
            int step = 0;
            uint64_t at = 0;
        };
        std::array<Pending, 8> m_pending{};
    };


} // namespace net::chat::core
