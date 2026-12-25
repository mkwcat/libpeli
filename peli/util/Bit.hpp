// peli/util/Bit.hpp
//   Written by mkwcat
//
// Copyright (c) 2025 mkwcat
// SPDX-License-Identifier: MIT

#pragma once

#include "../cmn/Types.hpp"
#include "Concept.hpp"

namespace peli::util {

template <class T> constexpr int BitSizeOf = sizeof(T) * 8;

template <bool BigEndian = true>
constexpr u32 BitMask(int left, int right) noexcept {
  u32 mask = 0xFFFFFFFFu >> (BigEndian ? left : 31 - left);
  right += 1;
  mask ^= right >= 32 ? 0 : 0xFFFFFFFFu >> (BigEndian ? right : 31 - right);
  if (right < left) {
    mask = ~mask;
  }
  return mask;
}

static_assert(BitMask<true>(0, 0) == 0x80000000u);
static_assert(BitMask<true>(0, 1) == 0xC0000000u);
static_assert(BitMask<true>(30, 32) == 0x00000003u);

template <bool BigEndian = true> constexpr u32 BitMask(int bit) noexcept {
  return 1 << (BigEndian ? 31 - bit : bit);
}

template <bool BigEndian = true>
constexpr u32 BitMask(EnumType auto value) noexcept {
  return BitMask<BigEndian>(static_cast<int>(value));
}

template <bool BigEndian = true>
constexpr u32 BitMask(EnumType auto left, EnumType auto right) noexcept {
  return BitMask<BigEndian>(static_cast<int>(left), static_cast<int>(right));
}

template <bool BigEndian = true, IntegralType T>
constexpr T BitExtract(T value, int start, int size) {
  value <<= BigEndian ? start : BitSizeOf<T> - start - size;
  value >>= BitSizeOf<T> - size;
  return value;
}

static_assert(BitExtract<true>(0x00008000u, 15, 2) == 1);
static_assert(BitExtract<false>(0x00000420u, 3, 8) == 0x84);
static_assert(BitExtract<true>(0x00008000, 16, 1) == -1);

template <bool BigEndian = true, IntegralType T>
constexpr T BitInsert(T value, int start, int size) {
  value <<= BigEndian ? BitSizeOf<T> - start - size : start;
  return value;
}

static_assert(BitInsert<true>(3, 16, 2) == 0xC000);
static_assert(BitInsert<false>(3, 14, 2) == 0xC000);

constexpr int CountLeadingZero(IntegralType auto value) {
#if defined(__GNUC__)
  return __builtin_clzg(value);
#else // __GNUC__
  int count = 0;
  constexpr decltype(value) mask = 1 << (sizeof(value) * 8 - 1);
  while ((value & mask) == 0) {
    ++count;
    value <<= 1;
  }
  return count;
#endif
}

template <class T> constexpr T BitCast(auto &&from) {
  return __builtin_bit_cast(T, from);
}

} // namespace peli::util
