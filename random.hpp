// randstr — cryptographically secure random string generator
// Copyright (C) 2026  gituser
// SPDX-License-Identifier: AGPL-3.0-or-later

#ifndef RANDOM_HPP
#define RANDOM_HPP

#include <cstddef>

// 返回 [0, max) 均匀分布的密码学安全随机整数
// max 为 0 或 1 时直接返回 0
std::size_t random_uniform(std::size_t max);

#endif // RANDOM_HPP
