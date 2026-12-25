// peli/ppc/Hid0.hpp - Hardware Implementation-Dependent 0
//   Written by mkwcat
//
// Copyright (c) 2025 mkwcat
// SPDX-License-Identifier: MIT

#pragma once

#include "../cmn/Types.hpp"
#include "../util/Bit.hpp"
#include "Spr.hpp"
#include "SprInterface.hpp"
#include "SprRwCtl.hpp"

namespace peli::ppc {

struct Hid0Bits {
  static constexpr Spr SPR = Spr::HID0;

  /* 0 */ u32 EMCP : 1 = 0;
  /* 1 */ u32 DBP : 1 = 0;
  /* 2 */ u32 EBA : 1 = 0;
  /* 3 */ u32 EBD : 1 = 0;
  /* 4 */ u32 BCLK : 1 = 0;
  /* 5 */ u32 RESV5 : 1 = 0;
  /* 6 */ u32 ECLK : 1 = 0;
  /* 7 */ u32 PAR : 1 = 0;

  /**
   * Doze Mode Available.
   */
  /* 8 */ u32 DOZE : 1 = 0;

  /* 9 */ u32 NAP : 1 = 0;
  /* 10 */ u32 SLEEP : 1 = 0;
  /* 11 */ u32 DPM : 1 = 0;
  /* 12-14 */ u32 RESV17 : 3 = 0;

  /**
   * Not Hard Reset. This bit is only an indicator for software.
   */
  /* 15 */ u32 NHR : 1 = 0;

  /**
   * Instruction Cache Enable.
   */
  /* 16 */ u32 ICE : 1 = 0;

  /**
   * Data Cache Enable.
   */
  /* 17 */ u32 DCE : 1 = 0;

  /**
   * Instruction Cache Lock.
   */
  /* 18 */ u32 ILOCK : 1 = 0;

  /**
   * Data Cache Lock.
   */
  /* 19 */ u32 DLOCK : 1 = 0;

  /**
   * Instruction Cache Flash Invalidate.
   */
  /* 20 */ u32 ICFI : 1 = 0;

  /**
   * Data Cache Flash Invalidate.
   */
  /* 21 */ u32 DCFI : 1 = 0;

  /* 22 */ u32 SPD : 1 = 0;
  /* 23 */ u32 IFEM : 1 = 0;

  /**
   * Speculation Guard Enable.
   */
  /* 24 */ u32 SGE : 1 = 0;

  /**
   * Data Cache Flush Assist.
   */
  /* 25 */ u32 DCFA : 1 = 0;

  /**
   * Branch Target Instruction Cache.
   */
  /* 26 */ u32 BTIC : 1 = 0;
  /* 27 */ u32 RESV27 : 1 = 0;

  /**
   * Address Broadcast Enable.
   */
  /* 28 */ u32 ABE : 1 = 0;

  /**
   * Branch History Table.
   */
  /* 29 */ u32 BHT : 1 = 0;

  /* 30 */ u32 RESV30 : 1 = 0;
  /* 31 */ u32 NOOPTI : 1 = 0;

  constexpr operator u32() const {
    using util::BitInsert;
    u32 packed = {};
    packed |= BitInsert(EMCP, 0, 1);
    packed |= BitInsert(DBP, 1, 1);
    packed |= BitInsert(EBA, 2, 1);
    packed |= BitInsert(EBD, 3, 1);
    packed |= BitInsert(BCLK, 4, 1);
    packed |= BitInsert(RESV5, 5, 1);
    packed |= BitInsert(ECLK, 6, 1);
    packed |= BitInsert(PAR, 7, 1);
    packed |= BitInsert(DOZE, 8, 1);
    packed |= BitInsert(NAP, 9, 1);
    packed |= BitInsert(SLEEP, 10, 1);
    packed |= BitInsert(DPM, 11, 1);
    packed |= BitInsert(RESV17, 12, 3);
    packed |= BitInsert(NHR, 15, 1);
    packed |= BitInsert(ICE, 16, 1);
    packed |= BitInsert(DCE, 17, 1);
    packed |= BitInsert(ILOCK, 18, 1);
    packed |= BitInsert(DLOCK, 19, 1);
    packed |= BitInsert(ICFI, 20, 1);
    packed |= BitInsert(DCFI, 21, 1);
    packed |= BitInsert(SPD, 22, 1);
    packed |= BitInsert(IFEM, 23, 1);
    packed |= BitInsert(SGE, 24, 1);
    packed |= BitInsert(DCFA, 25, 1);
    packed |= BitInsert(BTIC, 26, 1);
    packed |= BitInsert(RESV27, 27, 1);
    packed |= BitInsert(ABE, 28, 1);
    packed |= BitInsert(BHT, 29, 1);
    packed |= BitInsert(RESV30, 30, 1);
    packed |= BitInsert(NOOPTI, 31, 1);
    return packed;
  }

  static constexpr Hid0Bits Decode(u32 packed) {
    using util::BitExtract;
    return {
        .EMCP = BitExtract(packed, 0, 1),
        .DBP = BitExtract(packed, 1, 1),
        .EBA = BitExtract(packed, 2, 1),
        .EBD = BitExtract(packed, 3, 1),
        .BCLK = BitExtract(packed, 4, 1),
        .RESV5 = BitExtract(packed, 5, 1),
        .ECLK = BitExtract(packed, 6, 1),
        .PAR = BitExtract(packed, 7, 1),
        .DOZE = BitExtract(packed, 8, 1),
        .NAP = BitExtract(packed, 9, 1),
        .SLEEP = BitExtract(packed, 10, 1),
        .DPM = BitExtract(packed, 11, 1),
        .RESV17 = BitExtract(packed, 12, 3),
        .NHR = BitExtract(packed, 15, 1),
        .ICE = BitExtract(packed, 16, 1),
        .DCE = BitExtract(packed, 17, 1),
        .ILOCK = BitExtract(packed, 18, 1),
        .DLOCK = BitExtract(packed, 19, 1),
        .ICFI = BitExtract(packed, 20, 1),
        .DCFI = BitExtract(packed, 21, 1),
        .SPD = BitExtract(packed, 22, 1),
        .IFEM = BitExtract(packed, 23, 1),
        .SGE = BitExtract(packed, 24, 1),
        .DCFA = BitExtract(packed, 25, 1),
        .BTIC = BitExtract(packed, 26, 1),
        .RESV27 = BitExtract(packed, 27, 1),
        .ABE = BitExtract(packed, 28, 1),
        .BHT = BitExtract(packed, 29, 1),
        .RESV30 = BitExtract(packed, 30, 1),
        .NOOPTI = BitExtract(packed, 31, 1),
    };
  }
};

using Hid0 = SprInterface<Hid0Bits>;

inline void EnableSpeculation(bool enable) noexcept {
  SprRwCtl<Hid0>()->SGE = enable;
}

} // namespace peli::ppc
