#include "engine/core/data/utf16.hpp"

#include <windows.h>

namespace engine::utf16 {

    namespace {

        std::string Narrow(UINT cp, std::wstring_view wide)
        {
            if (wide.empty()) return {};
            const int n = ::WideCharToMultiByte(cp, 0, wide.data(),
                                               static_cast<int>(wide.size()),
                                               nullptr, 0, nullptr, nullptr);
            if (n <= 0) return {};
            std::string out(static_cast<size_t>(n), '\0');
            if (::WideCharToMultiByte(cp, 0, wide.data(),
                                     static_cast<int>(wide.size()),
                                     out.data(), n, nullptr, nullptr) != n)
                return {};
            return out;
        }

    } // namespace

    std::wstring ToWide(std::string_view utf8)
    {
        if (utf8.empty()) return {};
        const int n = ::MultiByteToWideChar(CP_UTF8, 0, utf8.data(),
                                           static_cast<int>(utf8.size()),
                                           nullptr, 0);
        if (n <= 0) return {};
        std::wstring out(static_cast<size_t>(n), L'\0');
        if (::MultiByteToWideChar(CP_UTF8, 0, utf8.data(),
                                 static_cast<int>(utf8.size()),
                                 out.data(), n) != n)
            return {};
        return out;
    }

    std::string ToUtf8(std::wstring_view wide)
    {
        return Narrow(CP_UTF8, wide);
    }

    std::string WideToAcp(std::wstring_view wide)
    {
        return Narrow(CP_ACP, wide);
    }

} // namespace engine::utf16
