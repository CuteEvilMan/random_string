# randstr

密码学安全的随机字符串生成器。使用 Windows CNG API 的 `BCryptGenRandom`，不消耗熵池，非用户态 PRNG。

Cryptographically secure random string generator. Uses Windows `BCryptGenRandom` via the CNG API — no entropy pool depletion, no userspace PRNG.

```
randstr [OPTIONS] [length] [count]
```

## 快速上手 / Quick start

```
cmake -B build -G Ninja
cmake --build build
build\out.exe -h
```

**依赖 / Prerequisites:** MSVC BuildTools（或带 C++ 工作负载的 Visual Studio）、CMake ≥ 3.15、Ninja。

## 用法 / Usage

| 选项 / Option | 说明 / Description |
|---|---|
| `-s, --set NAME …` | 字符集来源: `dn` 数字、`en` 字母、`zh` 汉字、`sp` 符号、或文件路径 |
| | Character set source: `dn` (digits), `en` (letters), `zh` (CJK), `sp` (symbols), or a file path |
| `-c, --charset TEXT` | 直接指定字符集字符串 / Inline character set string |
| `--show-charset` | 生成前输出最终字符集 / Print the resolved character set before generating |
| `-n, --per-line N` | 每行输出字符串数（默认 1）/ Strings per output line (default 1) |
| `-k, --key-bits N` | 根据目标熵值自动计算字符串长度 / Derive string length from target entropy |
| `-h, --help` | 打印帮助并退出 / Print help and exit |
| `-v, --version` | 显示版本信息 / Print version |

位置参数: `[length]` 长度（默认 16）、`[count]` 数量（默认 1）。
Positional arguments: `[length]` (default 16), `[count]` (default 1).

### 示例 / Examples

```sh
# 32 位字母数字混合字符串
# 32-character alphanumeric string
randstr 32

# 10 位纯数字
# 10 random digits
randstr -s dn 10

# 5 个密码，各 20 位
# 5 passwords, 20 chars each
randstr -s en -s dn -s sp 20 5

# 128 位等效熵，使用文件中的自定义字符集
# 128-bit equivalent entropy, custom character set from file
randstr -k 128 -s emoji.txt
```

## 许可证 / License

AGPL-3.0-or-later. 详见 / See [LICENSE](LICENSE).
