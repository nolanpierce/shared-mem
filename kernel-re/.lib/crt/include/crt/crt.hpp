#pragma once
#include <cstdint>

namespace crt {

    // =========================================================
    // ASCII helpers
    // =========================================================
    namespace ascii {

        // lower-case a single ASCII char
        inline char tolower(char c) {
            if (c >= 'A' && c <= 'Z')
                return static_cast<char>(c + ('a' - 'A'));
            return c;
        }

        // case-insensitive compare
        //  0  => equal
        // <0  => a < b
        // >0  => a > b
        inline int cmp_str(const char* a, const char* b) {
            for (;;) {
                unsigned char ra = static_cast<unsigned char>(*a);
                unsigned char rb = static_cast<unsigned char>(*b);

                char ca = tolower(static_cast<char>(ra));
                char cb = tolower(static_cast<char>(rb));

                if (ca != cb)
                    return (int)(unsigned char)ca - (int)(unsigned char)cb;

                if (ca == 0)  // both hit '\0'
                    return 0;

                ++a;
                ++b;
            }
        }

        // init a null-terminated ASCII buffer from a raw char array
        // dst_cap = total capacity of dst (in chars)
        inline void init_str(char* dst,
            size_t dst_cap,
            const char* src,
            size_t src_len)
        {
            if (!dst || dst_cap == 0)
                return;

            size_t n = (src_len < (dst_cap - 1)) ? src_len : (dst_cap - 1);

            for (size_t i = 0; i < n; ++i)
                dst[i] = src ? src[i] : 0;

            dst[n] = '\0';
        }


    }

    // =========================================================
    // Wide-char helpers
    // =========================================================
    namespace wchar {

        inline wchar_t tolower_w(wchar_t c) {
            if (c >= L'A' && c <= L'Z')
                return static_cast<wchar_t>(c + (L'a' - L'A'));
            return c;
        }

        inline int cmp_wstr(const wchar_t* a, const wchar_t* b) {
            for (;;) {
                wchar_t ca = tolower_w(*a);
                wchar_t cb = tolower_w(*b);

                if (ca != cb)
                    return (int)ca - (int)cb;

                if (ca == 0)  // both hit L'\0'
                    return 0;

                ++a;
                ++b;
            }
        }

        // init a null-terminated wide buffer from a raw wchar_t array
        inline void init_string(wchar_t* dst,
            size_t dst_cap,
            const wchar_t* src,
            size_t src_len)
        {
            if (!dst || dst_cap == 0)
                return;

            size_t n = (src_len < (dst_cap - 1)) ? src_len : (dst_cap - 1);

            for (size_t i = 0; i < n; ++i)
                dst[i] = src ? src[i] : 0;

            dst[n] = L'\0';
        }
    }

    // =========================================================
    // Memory helpers (memcpy/memset/memcmp clones)
    // =========================================================

    inline void* copy_mem(void* dst, const void* src, size_t size)
    {
        auto* d = static_cast<std::uint8_t*>(dst);
        auto* s = static_cast<const std::uint8_t*>(src);

        for (size_t i = 0; i < size; ++i)
            d[i] = s[i];

        return dst;
    }

    inline void* set_mem(void* dst, int value, size_t size)
    {
        auto* d = static_cast<std::uint8_t*>(dst);
        std::uint8_t v = static_cast<std::uint8_t>(value);

        for (size_t i = 0; i < size; ++i)
            d[i] = v;

        return dst;
    }

    inline void* zero_mem(void* dst, size_t size)
    {
        return set_mem(dst, 0, size);
    }

    inline int cmp_mem(const void* a, const void* b, size_t size)
    {
        auto* pa = static_cast<const std::uint8_t*>(a);
        auto* pb = static_cast<const std::uint8_t*>(b);

        for (size_t i = 0; i < size; ++i) {
            if (pa[i] != pb[i])
                return (int)pa[i] - (int)pb[i];
        }
        return 0;
    }

} // namespace crt
