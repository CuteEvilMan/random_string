// randstr — cryptographically secure random string generator
// Copyright (C) 2026  gituser
// SPDX-License-Identifier: AGPL-3.0-or-later

#include "random.hpp"
#include <cstdint>
#include <stdexcept>

// ── 平台：获取密码学安全随机字节 ──
#ifdef _WIN32

// 手动声明 BCryptGenRandom，避免 <windows.h> 的 500KB+ 膨胀
using NTSTATUS = long;

extern "C" {
NTSTATUS __stdcall BCryptGenRandom(
    void*           hAlgorithm,
    unsigned char*  pbBuffer,
    unsigned long   cbBuffer,
    unsigned long   dwFlags);
}

constexpr unsigned long BCRYPT_USE_SYSTEM_PREFERRED_RNG = 0x00000002;
#pragma comment(lib, "bcrypt.lib")

static void fill_random_bytes(void* buf, std::size_t len) {
    NTSTATUS st = BCryptGenRandom(
        nullptr,
        static_cast<unsigned char*>(buf),
        static_cast<unsigned long>(len),
        BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    if (st < 0) { // NT_SUCCESS 即 st >= 0
        throw std::runtime_error("BCryptGenRandom failed");
    }
}

#else // Linux

#include <cerrno>
#include <cstdio>
#include <sys/types.h>  // ssize_t，部分 libc 的 <sys/random.h> 不会引入此定义
#include <sys/random.h>

static void fill_random_bytes(void* buf, std::size_t len) {
    unsigned char* p = static_cast<unsigned char*>(buf);
    std::size_t rem = len;
    while (rem > 0) {
        auto n = getrandom(p, rem, 0);
        if (n < 0) {
            if (errno == EINTR) continue;
            break; // 回退到 /dev/urandom
        }
        p += static_cast<std::size_t>(n);
        rem -= static_cast<std::size_t>(n);
    }
    if (rem > 0) {
        FILE* f = std::fopen("/dev/urandom", "rb");
        if (!f) throw std::runtime_error("cannot open /dev/urandom");
        std::size_t r = std::fread(p, 1, rem, f);
        std::fclose(f);
        if (r != rem)
            throw std::runtime_error("short read from /dev/urandom");
    }
}

#endif

// ── 公开接口 ──
std::size_t random_uniform(std::size_t max) {
    if (max <= 1) return 0;

    // 拒绝采样：只接受 [0, N*max) 范围内的值，其中 N = 2^64 / max（向下取整）
    // r = 2^64 % max = (-max) % max（无符号回绕），是需要拒绝的尾部值个数
    // 对于字符集下标（max < 2^16），拒绝概率接近 0
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable: 4146)  // 一元负运算符用于无符号类型（此处为有意回绕）
#endif
    std::uint64_t r = static_cast<std::uint64_t>(-max) % max;
    std::uint64_t bits;
    do {
        fill_random_bytes(&bits, sizeof(bits));
    } while (r != 0 && bits >=
             static_cast<std::uint64_t>(-r));  // -r == 2^64 - r
#ifdef _MSC_VER
#pragma warning(pop)
#endif

    return static_cast<std::size_t>(bits % max);
}
