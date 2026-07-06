// randstr — cryptographically secure random string generator
// Copyright (C) 2026  gituser
// SPDX-License-Identifier: AGPL-3.0-or-later

// ── 随机字符串生成器（命令行入口）─────────────────────────────────────────
// 用法: out [OPTIONS] [length] [count]
//
// POSITIONALS:
//   length UINT [16]            生成的字符串长度
//   count  INT  [1]             生成的字符串数量
//
// OPTIONS:
//   -h, --help              打印帮助信息并退出
//   -v, --version           显示版本信息
//   -s, --set TEXT ...      字符集来源 (dn, en, zh, sp, 或文件路径)
//   -c, --charset TEXT      直接提供字符集字符串（可与 -s 组合）
//       --show-charset      输出最终字符集后再生成字符串
//   -n, --per-line INT [1]  每行输出的字符串数量
//   -k, --key-bits INT [0]  等效密钥长度（比特数）

#include "charCodec.hpp"
#include "charSet.hpp"
#include "random.hpp"

#include <algorithm>
#include <cmath>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

static const char* VERSION = "3.4.0";

// ── 帮助 ──
static void print_help(const char* prog) {
    std::printf(
        "随机字符串生成器 (使用系统调用的密码学安全随机数)\n"
        "\n"
        "%s [OPTIONS] [length] [count]\n"
        "\n"
        "POSITIONALS:\n"
        "  length UINT [16]            生成的字符串长度\n"
        "  count  INT  [1]             生成的字符串数量\n"
        "\n"
        "OPTIONS:\n"
        "  -h,     --help              Print this help message and exit\n"
        "  -v,     --version           显示版本信息\n"
        "  -s,     --set TEXT ...      字符集来源 (dn, en, zh, sp,或文件路径)\n"
        "  -c,     --charset TEXT      直接提供字符集字符串（可与 -s 组合）\n"
        "          --show-charset      输出最终字符集后再生成字符串\n"
        "  -n,     --per-line INT [1]  每行输出的字符串数量\n"
        "  -k,     --key-bits INT [0]\n"
        "                              等效密钥长度（比特数），根据字符集熵自动计算字符串长度\n"
        "\n"
        "字符集说明\n"
        "  - dn: 数字 0-9\n"
        "  - en: 英文大小写字母\n"
        "  - zh: 常用汉字\n"
        "  - sp: 常见特殊符号\n"
        "  - 文件路径: 读取文件全部字符并剔除空白，重复字符会自动去重\n",
        prog);
}

// ── 从文件读取字符集（剔除空白）──
static std::string load_set_from_file(const char* path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return {};
    std::ostringstream ss;
    ss << f.rdbuf();
    std::string content = ss.str();
    content.erase(
        std::remove_if(content.begin(), content.end(),
                       [](unsigned char c) { return std::isspace(c) != 0; }),
        content.end());
    return content;
}

int main(int argc, char* argv[]) {
    // ── 解析参数 ──
    std::vector<std::string> set_names;
    std::vector<std::string> direct_charsets;
    int   length       = 16;
    int   count        = 1;
    int   per_line     = 1;
    int   key_bits     = 0;
    bool  show_charset = false;

    int i = 1;
    // 第一阶段：解析选项
    while (i < argc) {
        if (std::strcmp(argv[i], "--") == 0) {
            ++i;
            break;
        }
        if (std::strcmp(argv[i], "-h") == 0 ||
            std::strcmp(argv[i], "--help") == 0) {
            print_help(argv[0]);
            return 0;
        }
        if (std::strcmp(argv[i], "-v") == 0 ||
            std::strcmp(argv[i], "--version") == 0) {
            std::printf("randstr %s\n", VERSION);
            return 0;
        }
        if (std::strcmp(argv[i], "--show-charset") == 0) {
            show_charset = true;
            ++i;
            continue;
        }
        if (std::strcmp(argv[i], "-s") == 0 ||
            std::strcmp(argv[i], "--set") == 0) {
            ++i;
            while (i < argc && argv[i][0] != '-') {
                const char* val = argv[i];
                if (std::strcmp(val, "dn") == 0 ||
                    std::strcmp(val, "en") == 0 ||
                    std::strcmp(val, "zh") == 0 ||
                    std::strcmp(val, "sp") == 0) {
                    set_names.push_back(val);
                    ++i;
                } else {
                    // 检查是否是有效的文件路径
                    std::ifstream test(val, std::ios::binary);
                    if (test.good()) {
                        set_names.push_back(val);
                        ++i;
                    } else {
                        break;
                    }
                }
            }
            continue;
        }
        if (std::strcmp(argv[i], "-c") == 0 ||
            std::strcmp(argv[i], "--charset") == 0) {
            ++i;
            if (i < argc) {
                direct_charsets.push_back(argv[i]);
                ++i;
            }
            continue;
        }
        if (std::strcmp(argv[i], "-n") == 0 ||
            std::strcmp(argv[i], "--per-line") == 0) {
            ++i;
            if (i < argc) {
                per_line = std::atoi(argv[i]);
                ++i;
            }
            continue;
        }
        if (std::strcmp(argv[i], "-k") == 0 ||
            std::strcmp(argv[i], "--key-bits") == 0) {
            ++i;
            if (i < argc) {
                key_bits = std::atoi(argv[i]);
                ++i;
            }
            continue;
        }
        // 无法识别的非选项参数 → 位置参数
        break;
    }

    // 第二阶段：解析位置参数 [length] [count]
    if (i < argc) {
        length = std::atoi(argv[i++]);
        if (length <= 0) length = 16;
    }
    if (i < argc) {
        count = std::atoi(argv[i++]);
        if (count <= 0) count = 1;
    }

    // ── 解析字符集 ──
    if (set_names.empty() && direct_charsets.empty()) {
        set_names.push_back("en");
        set_names.push_back("dn");
    }

    std::string combined;
    for (const auto& sn : set_names) {
        if (sn == "dn") {
            combined += digit_nw;
        } else if (sn == "en") {
            combined += en_nw;
        } else if (sn == "zh") {
            combined += zh;
        } else if (sn == "sp") {
            combined += special;
        } else {
            std::string file_content = load_set_from_file(sn.c_str());
            if (!file_content.empty()) {
                combined += file_content;
            } else {
                std::fprintf(stderr, "error: unknown set or file not found: '%s'\n", sn.c_str());
                return 1;
            }
        }
    }
    for (const auto& cs : direct_charsets) {
        combined += cs;
    }

    if (combined.empty()) {
        std::fprintf(stderr, "error: no character set specified\n");
        return 1;
    }

    // ── 构建编码器 ──
    CharCodec codec(combined.c_str());

    // ── 根据 key_bits 计算长度 ──
    if (key_bits > 0) {
        std::size_t set_size = codec.size();
        if (set_size <= 1) {
            std::fprintf(stderr, "error: character set too small for key-bits calculation\n");
            return 1;
        }
        double entropy_per_char = std::log2(static_cast<double>(set_size));
        length = static_cast<int>(std::ceil(key_bits / entropy_per_char));
    }

    if (length <= 0) {
        std::fprintf(stderr, "error: length must be > 0\n");
        return 1;
    }

    // ── 输出字符集信息 ──
    if (show_charset) {
        std::printf("character set (%zu unique):\n%s\n",
                    codec.size(), codec.data().c_str());
    }

    // ── 生成字符串 ──
    for (int c = 0; c < count; ++c) {
        for (int pos = 0; pos < length; ++pos) {
            std::size_t      idx = random_uniform(codec.size());
            std::string_view ch  = codec.at(idx);
            std::fwrite(ch.data(), 1, ch.size(), stdout);
        }
        if ((c + 1) % per_line == 0) {
            std::fputc('\n', stdout);
        } else if (c + 1 < count) {
            std::fputc(' ', stdout);
        }
    }
    if (count > 0 && count % per_line != 0) {
        std::fputc('\n', stdout);
    }

    return 0;
}
