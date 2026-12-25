// peli/ppc/Hid4.hpp - Hardware Implementation-Dependent 4
//   Written by mkwcat
//
// Copyright (c) 2025 mkwcat
// SPDX-License-Identifier: MIT

#pragma once

#include "../util/Bit.hpp"
#include "SprInterface.hpp"

namespace peli::ppc {

struct Hid4Bits {
  static constexpr Spr SPR = Spr::HID4;

  /* 0 */ u32 H4A : 1 = 0;
  /* 1-2 */ u32 L2FM : 2 = 0;
  /* 3-4 */ u32 BPD : 2 = 0;
  /* 5 */ u32 RESV26 : 1 = 0;
  /* 6 */ u32 SBE : 1 = 0;
  /* 7 */ u32 ST0 : 1 = 0;
  /* 8 */ u32 LPE : 1 = 0;
  /* 9 */ u32 DBP : 1 = 0;
  /* 10 */ u32 L2MUM : 1 = 0;
  /* 11 */ u32 L2CFI : 1 = 0;
  /* 12-31 */ u32 RESV0 : 20 = 0;

  constexpr operator u32() const {
    using util::BitInsert;
    u32 packed = {};
    packed |= BitInsert(H4A, 0, 1);
    packed |= BitInsert(L2FM, 1, 2);
    packed |= BitInsert(BPD, 3, 2);
    packed |= BitInsert(RESV26, 5, 1);
    packed |= BitInsert(SBE, 6, 1);
    packed |= BitInsert(ST0, 7, 1);
    packed |= BitInsert(LPE, 8, 1);
    packed |= BitInsert(DBP, 9, 1);
    packed |= BitInsert(L2MUM, 10, 1);
    packed |= BitInsert(L2CFI, 11, 1);
    packed |= BitInsert(RESV0, 12, 20);
    return packed;
  }

  static constexpr Hid4Bits Decode(u32 packed) {
    using util::BitExtract;
    return {
        .H4A = BitExtract(packed, 0, 1),
        .L2FM = BitExtract(packed, 1, 2),
        .BPD = BitExtract(packed, 3, 2),
        .RESV26 = BitExtract(packed, 5, 1),
        .SBE = BitExtract(packed, 6, 1),
        .ST0 = BitExtract(packed, 7, 1),
        .LPE = BitExtract(packed, 8, 1),
        .DBP = BitExtract(packed, 9, 1),
        .L2MUM = BitExtract(packed, 10, 1),
        .L2CFI = BitExtract(packed, 11, 1),
        .RESV0 = BitExtract(packed, 12, 20),
    };
  }
};

using Hid4 = SprInterface<Hid4Bits>;

} // namespace peli::ppc
