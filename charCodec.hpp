// randstr — cryptographically secure random string generator
// Copyright (C) 2026  gituser
// SPDX-License-Identifier: AGPL-3.0-or-later

#ifndef CHARCODEC_HPP
#define CHARCODEC_HPP

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

// ── UTF-8 字符随机编码器 ──
// 接收 UTF-8 字符串，去重后将每个唯一字符随机映射到 [0, N-1] 的整数编码。
// 排列使用密码学安全的 random_uniform()，编码即字符在排列中的位置。
class CharCodec {
public:
    // 从 UTF-8 字符串构造，自动去重并随机排列
    explicit CharCodec(const char* utf8_chars);

    // 唯一字符个数
    std::size_t size() const;

    // 编码 → UTF-8 字符（空串表示 code 越界）
    std::string_view at(std::size_t code) const;

    // UTF-8 字符 → 编码（-1 表示未找到）
    int code_of(std::string_view ch) const;

    // 所有唯一字符按编码顺序拼接的原始字节串
    const std::string& data() const;

private:
    std::string          data_;      // 按编码顺序拼接的唯一字符
    std::vector<std::size_t> off_;   // 每个字符在 data_ 中的字节偏移
};

#endif // CHARCODEC_HPP
