// peli/ppc/Msr.hpp - Machine State Register
//   Written by mkwcat
//
// Copyright (c) 2025 mkwcat
// SPDX-License-Identifier: MIT

#pragma once

#include "../cmn/Types.hpp"
#include "../rt/SystemCall.hpp"
#include "../util/Bit.hpp"
#include "SprInterface.hpp"

namespace peli::ppc {

struct MsrBits {
  static constexpr Spr SPR = Spr::MSR;

  /* 0-12 */ u32 RESV0 : 13 = 0;
  /* 13 */ u32 POW : 1 = 0;
  /* 14 */ u32 RESV14 : 1 = 0;
  /* 15 */ u32 ILE : 1 = 0;
  /* 16 */ u32 EE : 1 = 0;
  /* 17 */ u32 PR : 1 = 0;
  /* 18 */ u32 FP : 1 = 0;
  /* 19 */ u32 ME : 1 = 0;
  /* 20 */ u32 FE0 : 1 = 0;
  /* 21 */ u32 SE : 1 = 0;
  /* 22 */ u32 BE : 1 = 0;
  /* 23 */ u32 FE1 : 1 = 0;
  /* 24 */ u32 RESV24 : 1 = 0;
  /* 25 */ u32 IP : 1 = 0;
  /* 26 */ u32 IR : 1 = 0;
  /* 27 */ u32 DR : 1 = 0;
  /* 28 */ u32 RESV28 : 1 = 0;
  /* 29 */ u32 PM : 1 = 0;
  /* 30 */ u32 RI : 1 = 0;
  /* 31 */ u32 LE : 1 = 0;

  constexpr operator u32() const {
    using util::BitInsert;
    u32 packed = {};
    packed |= BitInsert(RESV0, 0, 13);
    packed |= BitInsert(POW, 13, 1);
    packed |= BitInsert(RESV14, 14, 1);
    packed |= BitInsert(ILE, 15, 1);
    packed |= BitInsert(EE, 16, 1);
    packed |= BitInsert(PR, 17, 1);
    packed |= BitInsert(FP, 18, 1);
    packed |= BitInsert(ME, 19, 1);
    packed |= BitInsert(FE0, 20, 1);
    packed |= BitInsert(SE, 21, 1);
    packed |= BitInsert(BE, 22, 1);
    packed |= BitInsert(FE1, 23, 1);
    packed |= BitInsert(RESV24, 24, 1);
    packed |= BitInsert(IP, 25, 1);
    packed |= BitInsert(IR, 26, 1);
    packed |= BitInsert(DR, 27, 1);
    packed |= BitInsert(RESV28, 28, 1);
    packed |= BitInsert(PM, 29, 1);
    packed |= BitInsert(RI, 30, 1);
    packed |= BitInsert(LE, 31, 1);
    return packed;
  }

  static constexpr MsrBits Decode(u32 packed) {
    using util::BitExtract;
    return {
        .RESV0 = BitExtract(packed, 0, 13),
        .POW = BitExtract(packed, 13, 1),
        .RESV14 = BitExtract(packed, 14, 1),
        .ILE = BitExtract(packed, 15, 1),
        .EE = BitExtract(packed, 16, 1),
        .PR = BitExtract(packed, 17, 1),
        .FP = BitExtract(packed, 18, 1),
        .ME = BitExtract(packed, 19, 1),
        .FE0 = BitExtract(packed, 20, 1),
        .SE = BitExtract(packed, 21, 1),
        .BE = BitExtract(packed, 22, 1),
        .FE1 = BitExtract(packed, 23, 1),
        .RESV24 = BitExtract(packed, 24, 1),
        .IP = BitExtract(packed, 25, 1),
        .IR = BitExtract(packed, 26, 1),
        .DR = BitExtract(packed, 27, 1),
        .RESV28 = BitExtract(packed, 28, 1),
        .PM = BitExtract(packed, 29, 1),
        .RI = BitExtract(packed, 30, 1),
        .LE = BitExtract(packed, 31, 1),
    };
  }
};

struct Msr : public SprInterface<MsrBits> {
  Msr() noexcept : SprInterface<MsrBits>() {}
  Msr(u32 value) noexcept : SprInterface<MsrBits>(value) {}
  Msr(const Msr &rhs) noexcept : SprInterface<MsrBits>(rhs) {}
  Msr(const MsrBits &rhs) noexcept : SprInterface<MsrBits>(rhs) {}

  static u32 EnterRealMode() noexcept;
  static void ExitRealMode(u32 prevMsr) noexcept;

  static bool EnableInterrupts() noexcept {
    // Done in ASM to ensure no floating point operations are performed between
    // reading and writing to the MSR
    u32 tmp;
    bool flag;
    __asm__ __volatile__("mfmsr %0;"
                         "rlwinm. %1, %0, 32-15, 1;"
                         "bne +12;"
                         "ori %0, %0, 0x8000;"
                         "mtmsr %0"
                         : "=r"(tmp), "=r"(flag)
                         :
                         : "cr0");
    return flag;
  }

  static bool DisableInterrupts() noexcept {
    if (!MoveFrom().EE) {
      return false;
    }
    // Call DisableInterrupts syscall to ensure atomic write to MSR
    rt::SystemCall::DisableInterrupts();
    return true;
  }

  static void SetInterrupts(bool enable) noexcept {
    if (enable) {
      EnableInterrupts();
    } else {
      DisableInterrupts();
    }
  }

  class RealModeScope {
  public:
    RealModeScope() noexcept : msr(EnterRealMode()) {}

    ~RealModeScope() noexcept { ExitRealMode(msr.Hex()); }

    SprInterface<MsrBits> msr;
  };

  class OverrideScope {
  public:
    OverrideScope(Msr msrOvr) noexcept {
      msr = MoveFrom();
      msrOvr.MoveTo();
    }

    ~OverrideScope() noexcept { msr.MoveTo(); }

    SprInterface<MsrBits> msr;
  };

  class NoInterruptsScope {
  public:
    NoInterruptsScope() noexcept { prev = DisableInterrupts(); }

    ~NoInterruptsScope() noexcept {
      if (prev) {
        EnableInterrupts();
      }
    }

    bool prev;
  };

  class EnableInterruptsScope {
  public:
    EnableInterruptsScope() noexcept { prev = EnableInterrupts(); }

    ~EnableInterruptsScope() noexcept {
      if (!prev) {
        DisableInterrupts();
      }
    }

    bool prev;
  };
};

} // namespace peli::ppc
