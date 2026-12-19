#pragma once

#include "engine/core/net/socket.hpp"
#include <cstdint>
#include <winsock2.h>

namespace net {

	int EnsureWinsock();

}

namespace net::transport {

	bool Open(uint16_t bindPort);
	void Close();
	bool IsOpen();

	int  Send(const ::engine::net::UdpAddr& to, const void* data, int len);
	int  Recv(void* buf, int cap, ::engine::net::UdpAddr* from);

	int  LastError();

	bool OpenRelay(const char* relayIp, uint16_t relayPort, uint32_t sessionId, uint8_t mySlot);
	bool IsRelay();

	// The relay endpoint when it is the Steam helper's loopback socket (ext kNetCtx +0 /
	// +0x10). netdirect uses this to find the helper's direct-message port; a non-loopback
	// relay is a real server and must not be used as a helper.
	bool RelayEndpoint(::engine::net::UdpAddr* out);

	int  DatagramOverhead();

	::engine::net::UdpAddr RelayVirtualAddr(uint8_t slot);
	bool RelaySlotForAddr(const ::engine::net::UdpAddr& a, uint8_t* slot);

	bool SameAddr(const ::engine::net::UdpAddr& a, const ::engine::net::UdpAddr& b);
	bool MakeAddr(const char* ip, uint16_t port, ::engine::net::UdpAddr* out); // false = bad IP

}