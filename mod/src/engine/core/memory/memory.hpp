#pragma once

#include <windows.h>

#include <cstdint>
#include <cstdio>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <safetyhook.hpp>

#include "engine/core/memory/memory-map.hpp"
#include "engine/core/exec/patterns.hpp"

#if NDEBUG
#define BREAK()\
{ \
    if (!IsDebuggerPresent()) \
    { \
        while (true) \
        { \
            Sleep(1000); \
        } \
    } \
    else \
    { \
        __debugbreak(); \
    } \
}
#else
#define BREAK() __debugbreak();
#endif

namespace Assertion
{
    void always_assert_(const char* reason, size_t line_num, const char* msg = nullptr);
    #define always_assert(reason, message) if (reason) { Assertion::always_assert_(#reason, __LINE__, message); BREAK() }
}

#ifdef TO1_DEBUG
#define TO1_NAME(s) L##s
#else
#define TO1_NAME(s) L""
#endif

#define FUNCTION_PTR(return_type, func_name, func_addr, ...) \
    always_assert(func_addr == 0, "Unable to resolve " #return_type " " #func_name "(" #__VA_ARGS__ ")" "!"); \
    typedef return_type (*func_name##_t)(__VA_ARGS__); \
    func_name##_t func_name = (func_name##_t)(void*)(func_addr)

#define TYPEDEF_EXTERN_FUNCTION_PTR(ret_type, func_name, ...) \
    typedef ret_type (*func_name##_ptr)(__VA_ARGS__); \
    extern func_name##_ptr func_name

#define INIT_FUNCTION_PTR(func_name) \
    func_name##_ptr func_name = nullptr



namespace Utility::memory
{
    struct Address {
    public:
        Address(void* ptr) : m_ptr(ptr) {};
        Address(uintptr_t addr) : m_ptr((void*)addr) {};

        void* get() const {
            return m_ptr;
        }

        operator uintptr_t() const {
            return (uintptr_t)m_ptr;
        }

        operator void* () const {
            return m_ptr;
        }

    private:
        void* m_ptr { nullptr };
    };

    class Pattern {
    public:
        Pattern() = delete;
        explicit Pattern(const Patterns::Pattern& pattern);
        ~Pattern() = default;

        uint8_t* find(std::uint8_t* scanBytes, size_t sizeOfImage);
        uint8_t* find(HMODULE module);
        std::wstring patternName() const noexcept { return m_name; }

    private:
        std::wstring m_name;
        std::vector<int32_t> m_pattern;
    };

    class Patch {
    public:
        using Ptr = std::shared_ptr<Patch>;
        Patch(uintptr_t Address, const std::vector<int16_t>& patchb, std::wstring name, bool enable);
        virtual ~Patch();
        bool toggle(bool state);
        Address GetPatchAddress() const noexcept { return m_address; }
        size_t GetPatchSize() const noexcept { return m_patchb.size(); }
        std::wstring GetName() const noexcept { return m_name; }

        static Ptr create(uintptr_t Address, const std::vector<int16_t>& patchb, std::wstring name, bool enable = true);
        static bool PatchBytes(uintptr_t Address, const unsigned char* pattern, unsigned int numBytes);
        static bool PatchBytes(uintptr_t Address, const std::vector<int16_t>& patchb);
        static std::optional<DWORD> protect(uintptr_t Address, size_t size, DWORD protection);
    private:
        uintptr_t m_address;
        std::wstring m_name;
        std::vector<int16_t> m_patchb;
        std::vector<int16_t> m_original_patchb;
        bool m_enabled;
    };

    std::optional<size_t> get_module_size(HMODULE module);
    std::string get_module_name(HMODULE module);

    uintptr_t char_Scan(HMODULE module, const char* text);

    bool InitMemoryMap(HMODULE game);
    bool StaticMemoryMapPatch(MemoryMapId id, uint64_t newSizeBytes);
}

namespace Utility
{
    memory::Patch::Ptr WritePatchPattern(HMODULE module, const Patterns::Pattern& pattern, const std::vector<int16_t>& Patch_Bytes, bool enable = true);
    memory::Patch::Ptr WritePatchPattern(HMODULE module, const Patterns::Pattern& pattern, const unsigned char* Patch_Bytes, size_t Patch_Size, bool enable = true);
    uintptr_t FindAndPrintPattern(HMODULE module, const Patterns::Pattern& pattern, size_t extraOffset = 0);
    uintptr_t ReadLEA32(HMODULE module, const Patterns::Pattern& pattern, size_t lea_size, size_t lea_opcode_size);
    safetyhook::MidHook MakeMidHook(void* source_target, safetyhook::MidHookFn target_jmp, const wchar_t* source_name, const wchar_t* hook_name);
}
