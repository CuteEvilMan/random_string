// randstr — cryptographically secure random string generator
// Copyright (C) 2026  gituser
// SPDX-License-Identifier: AGPL-3.0-or-later

#include "charCodec.hpp"
#include "random.hpp"

#include <unordered_set>
#include <utility>   // std::swap

// ── UTF-8 码点长度（根据首字节前导位）──
static int utf8_codepoint_len(unsigned char lead) {
    if ((lead & 0x80u) == 0)   return 1; // 0xxxxxxx
    if ((lead & 0xE0u) == 0xC0) return 2;// 110xxxxx
    if ((lead & 0xF0u) == 0xE0) return 3;// 1110xxxx
    if ((lead & 0xF8u) == 0xF0) return 4;// 11110xxx
    return 1; // 非法字节，当作单字节处理
}

// ── 构造：解析 → 去重 → Fisher-Yates 随机排列 ──
CharCodec::CharCodec(const char* utf8_chars) {
    // 1. 按 UTF-8 码点切分，用 hash set 去重
    std::unordered_set<std::string> seen;
    const auto* p = reinterpret_cast<const unsigned char*>(utf8_chars);

    while (*p != 0) {
        int len = utf8_codepoint_len(*p);
        std::string cp(reinterpret_cast<const char*>(p),
                       static_cast<std::size_t>(len));
        seen.insert(std::move(cp));
        p += static_cast<std::size_t>(len);
    }

    // 2. 转为 vector 以便随机排列
    std::vector<std::string> chars(seen.begin(), seen.end());
    seen.clear();

    // 3. Fisher-Yates 洗牌（使用密码学安全的 random_uniform）
    for (std::size_t i = chars.size(); i > 1; --i) {
        std::size_t j = random_uniform(i); // [0, i)
        std::swap(chars[i - 1], chars[j]);
    }

    // 4. 拼接为连续字节串，并记录每个字符的偏移
    off_.reserve(chars.size());
    for (const auto& s : chars) {
        off_.push_back(data_.size());
        data_ += s;
    }
}

// ── 查询 ──
std::size_t CharCodec::size() const {
    return off_.size();
}

std::string_view CharCodec::at(std::size_t code) const {
    if (code >= off_.size()) return {};
    std::size_t start = off_[code];
    std::size_t end = (code + 1 < off_.size())
                          ? off_[code + 1]
                          : data_.size();
    return std::string_view(data_).substr(start, end - start);
}

int CharCodec::code_of(std::string_view ch) const {
    for (std::size_t i = 0; i < off_.size(); ++i) {
        if (at(i) == ch) return static_cast<int>(i);
    }
    return -1;
}

const std::string& CharCodec::data() const {
    return data_;
}
