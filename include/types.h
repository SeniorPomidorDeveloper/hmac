#ifndef TYPES_H
#define TYPES_H

#include <array>
#include <cstddef>
#include <span>
#include <vector>

using VBytes = std::vector<std::byte>;
using Bytes = std::span<const std::byte>;

template <size_t N> using ABytes = std::array<std::byte, N>;

constexpr size_t AES_BLOCK_SIZE = 16;
constexpr size_t AES_IV_SIZE = 16;
constexpr size_t AES_KEY_SIZE = 16;
constexpr size_t SHA256_BLOCK_SIZE = 64;
constexpr size_t SHA256_DIGEST_SIZE = 32;
constexpr size_t MAC_TAG_SIZE = 32; // HMAC-SHA256 full size

#endif // TYPES_H
