// Opcode_dope: what c2 has to know about each machine instruction, as flags (opcodes.h).
#include "opcodes.h"

// @ 0x10009fd8 data
const __int64 Opcode_dope[OPCODE_COUNT] = {
    0,                                                                                                              // _first
    0,                                                                                                              // _emit
    DOPE_SETS_FLAGS | DOPE_READS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | 0x400,                               // adc
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | 0x400,                                                  // add
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66_0F,                             // addpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE,                                 // addps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_F2 | 0x10000000,                   // addsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE | DOPE_F3 | 0x10000000,                    // addss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // addsubpd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2,                                                   // addsubps
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | 0x400,                                                  // and
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // andnpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // andnps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66_0F,                             // andpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE,                                 // andps
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                     // bsf
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                     // bsr
    DOPE_0F | DOPE_TWO_ADDRESS,                                                                                     // bswap
    DOPE_SETS_FLAGS | DOPE_0F,                                                                                      // bt
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS,                                                                   // btc
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS,                                                                   // btr
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS,                                                                   // bts
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_LOCK,                                                                          // lock_btr
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_LOCK,                                                                          // lock_bts
    DOPE_SETS_FLAGS,                                                                                                // call
    DOPE_NO_SIZE_PREFIX,                                                                                            // cbw
    DOPE_NO_SIZE_PREFIX,                                                                                            // cdq
    DOPE_NO_SIZE_PREFIX,                                                                                            // cdqe
    DOPE_SETS_FLAGS,                                                                                                // clc
    DOPE_SETS_FLAGS,                                                                                                // cld
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_SSE2,                                                                      // clflush
    DOPE_SETS_FLAGS,                                                                                                // cli
    DOPE_0F,                                                                                                        // clts
    DOPE_SETS_FLAGS | DOPE_READS_FLAGS,                                                                             // cmc
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovo
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovno
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovb
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovae
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmove
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovne
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovbe
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmova
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovs
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovns
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovp
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovnp
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovl
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovge
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovle
    DOPE_READS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_DST_FIRST,                                                 // cmovg
    DOPE_SETS_FLAGS | DOPE_COMPARE | 0x400,                                                                         // cmp
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // cmpeqpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // cmpeqps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // cmpeqsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // cmpeqss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // cmplepd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // cmpleps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // cmplesd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // cmpless
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // cmpltpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // cmpltps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // cmpltsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // cmpltss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // cmpneqpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // cmpneqps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // cmpneqsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // cmpneqss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // cmpnlepd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // cmpnleps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // cmpnlesd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // cmpnless
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // cmpnltpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // cmpnltps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // cmpnltsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // cmpnltss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // cmpordpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // cmpordps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // cmpordsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // cmpordss
    DOPE_SETS_FLAGS | DOPE_STRING,                                                                                  // cmps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // cmpunordpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // cmpunordps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // cmpunordsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // cmpunordss
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS,                                                                   // cmpxchg
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS,                                             // cmpxchg8b
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS,                                             // cmpxchg16b
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_SSE2 | DOPE_66_0F | DOPE_COMPARE,                                  // comisd
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_SSE | DOPE_COMPARE,                                      // comiss
    DOPE_0F,                                                                                                        // cpuid
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_SSE2,                                                     // cvtdq2pd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2,                                                     // cvtdq2ps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_F2,                                                     // cvtpd2dq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F,                                                  // cvtpd2pi
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F | 0x10000000,                                     // cvtpd2ps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F,                                                  // cvtpi2pd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // cvtpi2ps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F,                                                  // cvtps2dq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2,                                                     // cvtps2pd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // cvtps2pi
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_F2,                                                     // cvtsd2si
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                        // cvtsd2ss
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                        // cvtsi2sd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | DOPE_F3 | 0x10000000,                                         // cvtsi2ss
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_SSE2 | 0x10000000,                                        // cvtss2sd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | DOPE_F3,                                                      // cvtss2si
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F,                                                  // cvttpd2dq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F,                                                  // cvttpd2pi
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_SSE2,                                                     // cvttps2dq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // cvttps2pi
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_F2,                                                     // cvttsd2si
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | DOPE_F3,                                                      // cvttss2si
    DOPE_NO_SIZE_PREFIX,                                                                                            // cwd
    DOPE_NO_SIZE_PREFIX,                                                                                            // cwde
    DOPE_SETS_FLAGS | DOPE_READS_FLAGS,                                                                             // daa
    DOPE_SETS_FLAGS | DOPE_READS_FLAGS,                                                                             // das
    0,                                                                                                              // _data
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                                     // dec
    DOPE_SETS_FLAGS,                                                                                                // div
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // divpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // divps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // divsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // divss
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | 0x400,                                                  // _eaddGCref
    0,                                                                                                              // _efwait
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_MMX,                                                                       // emms
    DOPE_DST_FIRST,                                                                                                 // _emov
    0,                                                                                                              // enter
    DOPE_DST_FIRST,                                                                                                 // _epop
    0x400,                                                                                                          // _epush
    DOPE_SETS_FLAGS,                                                                                                // _eret
    0,                                                                                                              // esc
    DOPE_X87,                                                                                                       // f2xm1
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fabs
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fadd
    DOPE_X87 | DOPE_TWO_ADDRESS | DOPE_X87_POP,                                                                     // faddp
    DOPE_X87 | DOPE_X87_PUSH,                                                                                       // fbld
    DOPE_X87 | DOPE_DST_FIRST | DOPE_X87_POP,                                                                       // fbstp
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fchs
    DOPE_X87 | DOPE_FWAIT,                                                                                          // fclex
    DOPE_X87,                                                                                                       // fcmovb
    DOPE_X87,                                                                                                       // fcmovbe
    DOPE_X87,                                                                                                       // fcmove
    DOPE_X87,                                                                                                       // fcmovb
    DOPE_X87,                                                                                                       // fcmovnbe
    DOPE_X87,                                                                                                       // fcmovne
    DOPE_X87,                                                                                                       // fcmovnu
    DOPE_X87,                                                                                                       // fcmovu
    DOPE_X87,                                                                                                       // fcom
    DOPE_X87 | DOPE_SETS_FLAGS,                                                                                     // fcomi
    DOPE_X87 | DOPE_SETS_FLAGS | DOPE_X87_POP,                                                                      // fcomip
    DOPE_X87 | DOPE_X87_POP,                                                                                        // fcomp
    DOPE_X87 | DOPE_X87_POP2,                                                                                       // fcompp
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fcos
    DOPE_X87,                                                                                                       // fdecstp
    DOPE_X87 | DOPE_FWAIT,                                                                                          // fdisi
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fdiv
    DOPE_X87 | DOPE_TWO_ADDRESS | DOPE_X87_POP,                                                                     // fdivp
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fdivr
    DOPE_X87 | DOPE_TWO_ADDRESS | DOPE_X87_POP,                                                                     // fdivrp
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_MMX | DOPE_3DNOW_CPU,                                                      // femms
    DOPE_X87 | DOPE_FWAIT,                                                                                          // feni
    DOPE_X87,                                                                                                       // ffree
    DOPE_X87,                                                                                                       // ffreep
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fiadd
    DOPE_X87,                                                                                                       // ficom
    DOPE_X87 | DOPE_X87_POP,                                                                                        // ficomp
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fidiv
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fidivr
    DOPE_X87 | DOPE_DST_FIRST | DOPE_X87_PUSH,                                                                      // fild
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fimul
    DOPE_X87,                                                                                                       // fincstp
    DOPE_X87 | DOPE_FWAIT,                                                                                          // finit
    DOPE_X87 | DOPE_DST_FIRST,                                                                                      // fist
    DOPE_X87 | DOPE_DST_FIRST | DOPE_X87_POP,                                                                       // fistp
    DOPE_X87 | DOPE_DST_FIRST | DOPE_X87_POP,                                                                       // fisttp
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fisub
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fisubr
    DOPE_X87 | DOPE_DST_FIRST | DOPE_X87_PUSH,                                                                      // fld
    DOPE_X87 | DOPE_X87_PUSH,                                                                                       // fld1
    DOPE_X87,                                                                                                       // fldcw
    DOPE_X87,                                                                                                       // fldenv
    DOPE_X87 | DOPE_X87_PUSH,                                                                                       // fldl2e
    DOPE_X87 | DOPE_X87_PUSH,                                                                                       // fldl2t
    DOPE_X87 | DOPE_X87_PUSH,                                                                                       // fldlg2
    DOPE_X87 | DOPE_X87_PUSH,                                                                                       // fldln2
    DOPE_X87 | DOPE_X87_PUSH,                                                                                       // fldpi
    DOPE_X87 | DOPE_DST_FIRST,                                                                                      // _fldt
    DOPE_X87 | DOPE_X87_PUSH,                                                                                       // fldz
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fmul
    DOPE_X87 | DOPE_TWO_ADDRESS | DOPE_X87_POP,                                                                     // fmulp
    DOPE_X87,                                                                                                       // fnclex
    DOPE_X87,                                                                                                       // fndisi
    DOPE_X87,                                                                                                       // fneni
    DOPE_X87,                                                                                                       // fninit
    DOPE_X87,                                                                                                       // fnop
    DOPE_X87 | DOPE_DST_FIRST,                                                                                      // fnsave
    DOPE_X87 | DOPE_X87_STATUS | DOPE_DST_FIRST,                                                                    // fnstcw
    DOPE_X87 | DOPE_DST_FIRST,                                                                                      // fnstenv
    DOPE_X87 | DOPE_X87_STATUS | DOPE_DST_FIRST,                                                                    // fnstsw
    DOPE_X87 | DOPE_X87_POP,                                                                                        // fpatan
    DOPE_X87,                                                                                                       // fprem
    DOPE_X87,                                                                                                       // fprem1
    DOPE_X87 | DOPE_X87_PUSH,                                                                                       // fptan
    DOPE_X87,                                                                                                       // frndint
    DOPE_X87,                                                                                                       // frstor
    DOPE_X87 | DOPE_FWAIT | DOPE_DST_FIRST,                                                                         // fsave
    DOPE_X87,                                                                                                       // fscale
    DOPE_X87,                                                                                                       // fsetpm
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fsin
    DOPE_X87 | DOPE_X87_PUSH,                                                                                       // fsincos
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fsqrt
    DOPE_X87 | DOPE_DST_FIRST,                                                                                      // fst
    DOPE_X87 | DOPE_X87_STATUS | DOPE_FWAIT | DOPE_DST_FIRST,                                                       // fstcw
    DOPE_X87 | DOPE_FWAIT | DOPE_DST_FIRST,                                                                         // fstenv
    DOPE_X87 | DOPE_DST_FIRST | DOPE_X87_POP,                                                                       // fstp
    DOPE_X87 | DOPE_X87_STATUS | DOPE_FWAIT | DOPE_DST_FIRST,                                                       // fstsw
    DOPE_X87 | DOPE_DST_FIRST,                                                                                      // _fsttp
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fsub
    DOPE_X87 | DOPE_TWO_ADDRESS | DOPE_X87_POP,                                                                     // fsubp
    DOPE_X87 | DOPE_TWO_ADDRESS,                                                                                    // fsubr
    DOPE_X87 | DOPE_TWO_ADDRESS | DOPE_X87_POP,                                                                     // fsubrp
    DOPE_X87,                                                                                                       // ftst
    DOPE_X87,                                                                                                       // fucom
    DOPE_X87 | DOPE_SETS_FLAGS,                                                                                     // fucomi
    DOPE_X87 | DOPE_SETS_FLAGS | DOPE_X87_POP,                                                                      // fucomip
    DOPE_X87 | DOPE_X87_POP,                                                                                        // fucomp
    DOPE_X87 | DOPE_X87_POP2,                                                                                       // fucompp
    DOPE_X87,                                                                                                       // fwait
    DOPE_X87,                                                                                                       // fxam
    DOPE_X87,                                                                                                       // fxch
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // fxrstor
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // fxrstor64
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST,                                                                 // fxsave
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST,                                                                 // fxsave64
    DOPE_X87 | DOPE_X87_PUSH,                                                                                       // fxtract
    DOPE_X87 | DOPE_X87_POP,                                                                                        // fyl2x
    DOPE_X87 | DOPE_X87_POP,                                                                                        // fyl2xp1
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // haddpd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2,                                                   // haddps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // hsubpd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2,                                                   // hsubps
    0,                                                                                                              // hlt
    DOPE_SETS_FLAGS,                                                                                                // idiv
    DOPE_SETS_FLAGS,                                                                                                // imul
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE,                                                // _imul2
    DOPE_SETS_FLAGS | DOPE_DST_FIRST,                                                                               // _imul3
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                                     // inc
    DOPE_DST_FIRST,                                                                                                 // in
    DOPE_STRING,                                                                                                    // ins
    DOPE_SETS_FLAGS | DOPE_READS_FLAGS,                                                                             // int
    DOPE_SETS_FLAGS | DOPE_READS_FLAGS,                                                                             // rgn_int
    DOPE_0F,                                                                                                        // invd
    DOPE_0F,                                                                                                        // invlpg
    DOPE_SETS_FLAGS,                                                                                                // iret
    DOPE_READS_FLAGS | DOPE_NO_SIZE_PREFIX,                                                                         // _jcc
    DOPE_READS_FLAGS | DOPE_NO_SIZE_PREFIX,                                                                         // _jcc
    0,                                                                                                              // jcxz
    0,                                                                                                              // jecxz
    DOPE_NO_SIZE_PREFIX,                                                                                            // jmp
    DOPE_NO_SIZE_PREFIX,                                                                                            // rex_jmp
    0,                                                                                                              // _jmp1632
    0,                                                                                                              // _jmp3216
    DOPE_NO_SIZE_PREFIX,                                                                                            // jmp
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // lar
    0,                                                                                                              // _lastp1
    DOPE_READS_FLAGS,                                                                                               // LDCARRY
    DOPE_READS_FLAGS,                                                                                               // LDCARRY1
    DOPE_READS_FLAGS,                                                                                               // LDCARRYI64
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_F2,                                                     // lddqu
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // ldmxcsr
    DOPE_MMX,                                                                                                       // LDONESMM
    DOPE_SETS_FLAGS,                                                                                                // LDZERO
    DOPE_MMX,                                                                                                       // LDZEROMM
    DOPE_SSE2,                                                                                                      // LDZEROPD
    DOPE_SSE,                                                                                                       // LDZEROPS
    DOPE_DST_FIRST,                                                                                                 // lea
    0,                                                                                                              // leave
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_SSE2,                                                                      // lfence
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // lfs
    DOPE_0F,                                                                                                        // lgdt
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // lgs
    DOPE_0F,                                                                                                        // lidt
    DOPE_READS_FLAGS,                                                                                               // _ljcc
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // lldt
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // lmsw
    DOPE_PREFIX,                                                                                                    // lock
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_LOCK | 0x400,                                      // lock add
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_LOCK | 0x400,                                      // lock and
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_LOCK,                                                       // lock cmpxchg
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_LOCK,                                 // lock cmpxchg16b
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_LOCK | 0x400,                                                         // lock inc
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_LOCK | 0x400,                                                         // lock dec
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_LOCK | 0x400,                                      // lock or
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_LOCK,                                                       // lock xadd
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_LOCK | 0x400,                                      // lock xor
    DOPE_STRING,                                                                                                    // lods
    DOPE_NO_SIZE_PREFIX,                                                                                            // loop
    DOPE_READS_FLAGS | DOPE_NO_SIZE_PREFIX,                                                                         // loopnz
    DOPE_READS_FLAGS | DOPE_NO_SIZE_PREFIX,                                                                         // loopz
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                     // lsl
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // lss
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // ltr
    DOPE_NO_SIZE_PREFIX | DOPE_SSE2 | DOPE_66_0F | 0x10000000,                                                      // maskmovdqu
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_MMX | 0x10000000,                                                          // maskmovq
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // maxpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // maxps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // maxsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // maxss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_SSE2,                                                                      // mfence
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // minpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // minps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // minsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // minss
    DOPE_SSE2 | DOPE_0F_01,                                                                                         // monitor
    DOPE_DST_FIRST,                                                                                                 // mov
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F,                                                  // movapd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // movaps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_66,                                            // movd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_F2,                                                     // movddup
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_SSE2 | DOPE_F2,                                          // movdq2q
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // _emovdqa
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F,                                                  // movdqa
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_SSE2,                                                     // movdqu
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | 0x10000000,                                         // movhlps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F | 0x10000000,                                     // movhpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | 0x10000000,                                         // movhps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | 0x10000000,                                         // movlhps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F | 0x10000000,                                     // movlpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | 0x10000000,                                         // movlps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F,                                                  // movmskpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // movmskps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | DOPE_66_0F,                                                   // movntdq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2,                                                     // movnti
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | DOPE_66_0F,                                                   // movntpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // movntps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX,                                                      // movntq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_66,                                            // movq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_F3 | DOPE_SSE2,                                          // movq2dq
    DOPE_STRING,                                                                                                    // movs
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                        // movsdx
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                        // _movsd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_SSE2,                                                     // movshdup
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_SSE2,                                                     // movsldup
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // _movsr
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | DOPE_F3 | 0x10000000,                                         // movss
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | DOPE_F3 | 0x10000000,                                         // _movss
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // movsx
    DOPE_DST_FIRST,                                                                                                 // movsxd
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // _movsxw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F,                                                  // movupd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // movups
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // movzx
    DOPE_DST_FIRST,                                                                                                 // movzxd
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // _movzxw
    DOPE_SETS_FLAGS,                                                                                                // mul
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66_0F,                             // mulpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE,                                 // mulps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_F2 | 0x10000000,                   // mulsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE | DOPE_F3 | 0x10000000,                    // mulss
    DOPE_SSE2 | DOPE_0F_01,                                                                                         // mwait
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                                     // neg
    DOPE_NO_SIZE_PREFIX,                                                                                            // nop
    DOPE_NO_SIZE_PREFIX,                                                                                            // rgn_nop
    DOPE_TWO_ADDRESS | 0x400,                                                                                       // not
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_COMPARE | 0x400,                                   // or
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66_0F,                             // orpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE,                                 // orps
    0,                                                                                                              // out
    DOPE_STRING,                                                                                                    // outs
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2,                                                             // _addxd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // _addxs
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // cmov
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // cmov16
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // _cmppd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_SSE,                                                                       // _cmpps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // _cmpsd
    DOPE_NO_SIZE_PREFIX | DOPE_SSE | DOPE_F3,                                                                       // _cmpss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2,                                                             // _divxd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // _divxs
    DOPE_X87 | DOPE_READS_FLAGS | DOPE_DST_FIRST,                                                                   // fcmov
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2,                                                             // _maxxd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // _maxxs
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2,                                                             // _minxd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // _minxs
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX,                                                      // _movmm
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX,                                                      // _movq168
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX,                                                      // _movq816
    DOPE_NO_SIZE_PREFIX | DOPE_SSE2,                                                                                // _mulxd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_SSE,                                                                       // _mulxs
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX,                                                    // _packss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX,                                                    // _padd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX,                                                    // _padds
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX,                                                    // _paddus
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_MMX,                                                                       // _pcmpeq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_MMX,                                                                       // _pcmpgt
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX,                                                    // _psll
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX,                                                    // _psra
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX,                                                    // _psrl
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX,                                                    // _psub
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX,                                                    // _psubs
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX,                                                    // _psubus
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_MMX,                                                                       // _punpckh
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_MMX,                                                                       // _punpckl
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // _rcpxs
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // _rsqrtxs
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // _scc
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2,                                                             // _sqrtxd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // _sqrtxs
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2,                                                             // _subxd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // _subxs
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // packssdw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // packsswb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // packuswb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // paddb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // paddd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_SSE2 | DOPE_66,           // paddq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // paddsb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // paddsw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // paddusb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // paddusw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // paddw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pand
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // pandn
    DOPE_NO_SIZE_PREFIX,                                                                                            // pause
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pavgb
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,             // pavgusb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pavgw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // pcmpeqb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // pcmpeqd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // pcmpeqw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // pcmpgtb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // pcmpgtd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // pcmpgtw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_66,                                            // pextrw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                  // pf2id
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_EXT,                                  // pf2iw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfacc
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfadd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfcmpeq
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfcmpge
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfcmpgt
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfmax
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfmin
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfmul
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_EXT,                                // pfnacc
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_EXT,                                // pfpnacc
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                  // pfrcp
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfrcpit1
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfrcpit2
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfrsqit1
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                  // pfrsqrt
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfsub
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                // pfsubr
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,                                  // pi2fd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_EXT,                                  // pi2fw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // pinsrw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pmaddwd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pmaxsw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pmaxub
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pminsw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pminub
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_66,                                            // pmovmskb
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_CPU,             // pmulhrw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pmulhuw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pmulhw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pmullw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_SSE2 | DOPE_66,           // pmuludq
    DOPE_DST_FIRST,                                                                                                 // pop
    DOPE_SETS_FLAGS,                                                                                                // popf
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // por
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_MMX | DOPE_3DNOW_CPU,                                                      // prefetch
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // prefetchnta
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // prefetcht0
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // prefetcht1
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // prefetcht2
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_MMX | DOPE_3DNOW_CPU,                                                      // prefetchw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // psadbw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F,                                                  // pshufd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_SSE2,                                                     // pshufhw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_F2,                                                     // pshuflw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX,                                                      // pshufw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // pslld
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // pslldq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psllq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psllw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psrad
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psraw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psrld
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // psrldq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psrlq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psrlw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psubb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psubd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_SSE2 | DOPE_66,                              // psubq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psubsb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psubsw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psubusb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psubusw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // psubw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_MMX | DOPE_3DNOW | DOPE_3DNOW_EXT,                                  // pswapd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // punpckhbw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // punpckhdq
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // punpckhqdq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // punpckhwd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // punpcklbw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // punpckldq
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // punpcklqdq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_MMX | DOPE_66,                                          // punpcklwd
    0x400,                                                                                                          // push
    DOPE_READS_FLAGS,                                                                                               // pushf
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_MMX | DOPE_66,                       // pxor
    DOPE_SETS_FLAGS | DOPE_READS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                  // rcl
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // rcpps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | DOPE_F3 | 0x10000000,                                         // rcpss
    DOPE_SETS_FLAGS | DOPE_READS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                  // rcr
    DOPE_0F,                                                                                                        // rdmsr
    DOPE_0F,                                                                                                        // _rdxmsr
    DOPE_0F,                                                                                                        // rdpmc
    DOPE_0F,                                                                                                        // rdtsc
    DOPE_PREFIX,                                                                                                    // rep
    0,                                                                                                              // repe cmps
    0,                                                                                                              // rep ins
    0,                                                                                                              // rep lods
    0,                                                                                                              // rep movs
    0,                                                                                                              // rep outs
    0,                                                                                                              // repne scas
    0,                                                                                                              // rep stos
    DOPE_PREFIX,                                                                                                    // repnz
    DOPE_PREFIX,                                                                                                    // repz
    DOPE_SETS_FLAGS,                                                                                                // ret
    DOPE_SETS_FLAGS,                                                                                                // fatret
    DOPE_SETS_FLAGS,                                                                                                // retf
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                                     // rol
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                                     // ror
    0,                                                                                                              // _rpush
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // rsqrtps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | DOPE_F3 | 0x10000000,                                         // rsqrtss
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                                     // sar
    DOPE_SETS_FLAGS | DOPE_READS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                  // sbb
    DOPE_SETS_FLAGS | DOPE_READS_FLAGS | DOPE_STRING,                                                               // scas
    DOPE_SETS_FLAGS | DOPE_STRING,                                                                                  // cmps
    0,                                                                                                              // _seg
    DOPE_0F_01,                                                                                                     // clgi
    DOPE_0F_01,                                                                                                     // invlpga
    DOPE_SETS_FLAGS | DOPE_0F_01,                                                                                   // skinit
    DOPE_0F_01,                                                                                                     // stgi
    DOPE_0F_01,                                                                                                     // vmload
    DOPE_0F_01,                                                                                                     // vmrun
    DOPE_0F_01,                                                                                                     // vmsave
    DOPE_SETS_FLAGS | DOPE_F3,                                                                                      // vmxon
    DOPE_SETS_FLAGS | DOPE_66_0F,                                                                                   // vmclear
    DOPE_SETS_FLAGS | DOPE_0F,                                                                                      // vmptrld
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // vmptrst
    DOPE_0F_01,                                                                                                     // vmxoff
    DOPE_SETS_FLAGS | DOPE_0F_01,                                                                                   // vmlaunch
    DOPE_SETS_FLAGS | DOPE_0F_01,                                                                                   // vmresume
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                     // vmread
    DOPE_SETS_FLAGS | DOPE_0F,                                                                                      // vmwrite
    DOPE_SETS_FLAGS | DOPE_66_0F | DOPE_BYTE2,                                                                      // invept
    DOPE_SETS_FLAGS | DOPE_66_0F | DOPE_BYTE2,                                                                      // invvpid
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // phaddw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // phaddd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // phaddsw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // phsubw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // phsubd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // phsubsw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pmaddubsw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pmulhrsw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // pshufb
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66 | 0x10000000,                                      // psignb
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66 | 0x10000000,                                      // psignw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66 | 0x10000000,                                      // psignd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // palignr
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pabsb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pabsw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pabsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66 | 0x10000000,                                      // blendpd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66 | 0x10000000,                                      // blendps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66 | 0x10000000,                                      // blendvpd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66 | 0x10000000,                                      // blendvps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // dppd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // dpps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // extractps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // insertps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // movntdqa
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // mpsadbw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // packusdw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66 | 0x10000000,                                      // pblendvb
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66 | 0x10000000,                                      // pblendw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // pcmpeqq
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // pcmpgtq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pextrb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pextrd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pextrq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // phminposuw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // pinsrb
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // pinsrd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // pinsrq
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pmaxsb
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pmaxsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pmaxud
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pmaxuw
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pminsb
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pminsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pminud
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pminuw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovsxbw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovsxbd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovsxbq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovsxwd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovsxwq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovsxdq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovzxbw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovzxbd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovzxbq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovzxwd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovzxwq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // pmovzxdq
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pmuldq
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66,                                // pmulld
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_SSE2 | DOPE_66 | DOPE_COMPARE,                                     // ptest
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // roundpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // roundps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66 | 0x10000000,                                      // roundsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66 | 0x10000000,                                      // roundss
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_SSE2 | DOPE_66 | DOPE_COMPARE,                                     // pcmpistri
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_SSE2 | DOPE_66 | DOPE_COMPARE,                                     // pcmpistrm
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_SSE2 | DOPE_66 | DOPE_COMPARE,                                     // pcmpestri
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_SSE2 | DOPE_66 | DOPE_COMPARE,                                     // pcmpestrm
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // seto
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setno
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setb
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setae
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // sete
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setne
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setbe
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // seta
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // sets
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setns
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setp
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setnp
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setl
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setge
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setle
    DOPE_READS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                    // setg
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // sfence
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // sgdt
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                                     // shl
    DOPE_0F | DOPE_TWO_ADDRESS,                                                                                     // shld
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                                     // shr
    DOPE_0F | DOPE_TWO_ADDRESS,                                                                                     // shrd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // shufpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // shufps
    DOPE_0F | DOPE_DST_FIRST,                                                                                       // sidt
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST,                                                                 // sldt
    DOPE_STRING,                                                                                                    // lods
    DOPE_STRING | DOPE_DST_FIRST,                                                                                   // movs
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST,                                                                 // smsw
    DOPE_STRING,                                                                                                    // outs
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66_0F,                                                  // sqrtpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // sqrtps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                        // sqrtsd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE | DOPE_F3 | 0x10000000,                                         // sqrtss
    DOPE_SETS_FLAGS,                                                                                                // stc
    DOPE_SETS_FLAGS,                                                                                                // std
    DOPE_SETS_FLAGS,                                                                                                // sti
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE,                                                      // stmxcsr
    DOPE_STRING,                                                                                                    // stos
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST,                                                                 // str
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | 0x400,                                                                     // sub
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // subpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // subps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2 | 0x10000000,                                      // subsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3 | 0x10000000,                                       // subss
    0,                                                                                                              // xlat
    DOPE_SETS_FLAGS | DOPE_COMMUTATIVE | DOPE_COMPARE | 0x400,                                                      // test
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_SSE2 | DOPE_66_0F | DOPE_COMPARE,                                  // ucomisd
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_SSE | DOPE_COMPARE,                                      // ucomiss
    DOPE_0F,                                                                                                        // ud2
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // unpckhpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // unpckhps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // unpcklpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE,                                                    // unpcklps
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // verr
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // verw
    0,                                                                                                              // wait
    DOPE_0F,                                                                                                        // wbinvd
    DOPE_0F,                                                                                                        // wrmsr
    DOPE_0F,                                                                                                        // _wrxmsr
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS,                                                                   // xadd
    DOPE_TWO_ADDRESS | 0x400,                                                                                       // xchg
    0,                                                                                                              // xlat
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | 0x400,                                                  // xor
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE2 | DOPE_66_0F,                             // xorpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_SSE,                                 // xorps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66_0F,                                                // cmppd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2,                                                   // cmpps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_F2,                                                   // cmpsd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE | DOPE_F3,                                                    // cmpss
    DOPE_DST_FIRST,                                                                                                 // check
    DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_SSE4A,                                                                     // extrq
    DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_SSE4A,                                                                     // extrq
    DOPE_TWO_ADDRESS | DOPE_F2 | DOPE_SSE4A,                                                                        // insertq
    DOPE_TWO_ADDRESS | DOPE_F2 | DOPE_SSE4A,                                                                        // insertq
    DOPE_SETS_FLAGS | DOPE_DST_FIRST | DOPE_F3,                                                                     // lzcnt
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_SSE4A,                                                    // movntsd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_SSE4A,                                                    // movntss
    DOPE_0F_01,                                                                                                     // rdtscp
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // xrstor
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST,                                                                 // xsave
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST,                                                                 // xsaveopt
    DOPE_0F | DOPE_NO_SIZE_PREFIX,                                                                                  // xrstor64
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST,                                                                 // xsave64
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST,                                                                 // xsaveopt64
    DOPE_0F_01,                                                                                                     // xgetbv
    DOPE_0F_01,                                                                                                     // xsetbv
    DOPE_SETS_FLAGS | DOPE_DST_FIRST | DOPE_F3,                                                                     // popcnt
    DOPE_TWO_ADDRESS | DOPE_F2 | DOPE_BYTE2,                                                                        // crc32
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // aesenc
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // aesenclast
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // aesdec
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // aesdeclast
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // aesimc
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_SSE2 | DOPE_66,                                                     // aeskeygenassist
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_SSE2 | DOPE_66,                                                   // pclmulqdq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vaddpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_VEX | DOPE_VVVV,                       // vaddps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000, // vaddsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000, // vaddss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vaddsubpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV,                                // vaddsubps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vaesdec
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vaesdeclast
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vaesenc
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vaesenclast
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vaesimc
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vaeskeygenassist
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vandnpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vandnps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vandpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_VEX | DOPE_VVVV,                       // vandps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A | 0x10000000,             // vblendpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A | 0x10000000,             // vblendps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A | 0x10000000,             // vblendvpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A | 0x10000000,             // vblendvps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vbroadcastf128
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vbroadcastsd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vbroadcastss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vcmppd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vcmpps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV,                                // vcmpsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV,                                // vcmpss
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_66_0F | DOPE_VEX | DOPE_COMPARE,                         // vcomisd
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_VEX | DOPE_COMPARE,                                      // vcomiss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX,                                            // vcvtdq2pd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vcvtdq2ps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX,                                            // vcvtpd2dq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vcvtpd2pi
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | 0x10000000,                            // vcvtpd2ps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vcvtpi2pd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vcvtpi2ps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vcvtps2dq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vcvtps2pd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vcvtps2pi
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX,                                            // vcvtsd2si
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV,                                // vcvtsd2ss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV,                                // vcvtsi2sd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV,                                // vcvtsi2ss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV,                                // vcvtss2sd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX,                                            // vcvtss2si
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vcvttpd2dq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vcvttpd2pi
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX,                                            // vcvttps2dq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vcvttps2pi
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX,                                            // vcvttsd2si
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX,                                            // vcvttss2si
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vdivpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vdivps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vdivsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vdivss
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vdppd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vdpps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vextractf128
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vextractps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vhaddpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV,                                // vhaddps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vhsubpd
    DOPE_0F | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV,                                                      // vhsubps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vinsertf128
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vinsertps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX,                                            // vlddqu
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_VEX,                                                                       // vldmxcsr
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_66_0F | DOPE_VEX | 0x10000000,                                             // vmaskmovdqu
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vmaskmovpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // _vmovpdmem
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vmaskmovps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // _vmovpsmem
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vmaxpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vmaxps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vmaxsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vmaxss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vminpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vminps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vminsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vminss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vmovapd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vmovaps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vmovd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX,                                            // vmovddup
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vmovdqa
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX,                                            // vmovdqu
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV | 0x10000000,                             // vmovhlps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | 0x10000000,                            // vmovhpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | 0x10000000,                // vmovhpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | 0x10000000,                                         // vmovhps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV | 0x10000000,                             // vmovhps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV | 0x10000000,                             // vmovlhps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | 0x10000000,                            // vmovlpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | 0x10000000,                // vmovlpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | 0x10000000,                                         // vmovlps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV | 0x10000000,                             // vmovlps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vmovmskpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vmovmskps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vmovntdq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vmovntdqa
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vmovntpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vmovntps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX,                                            // vmovq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vmovq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | 0x10000000,                               // vmovsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vmovsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX,                                            // vmovshdup
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX,                                            // vmovsldup
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | 0x10000000,                               // vmovss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vmovss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vmovupd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vmovups
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vmpsadbw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vmulpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_VEX | DOPE_VVVV,                       // vmulps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000, // vmulsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000, // vmulss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vorpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_VEX | DOPE_VVVV,                       // vorps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpabsb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpabsd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpabsw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpackssdw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpacksswb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpackusdw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpackuswb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpaddb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpaddd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpaddq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpaddsb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpaddsw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpaddusb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpaddusw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpaddw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vpalignr
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpand
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpandn
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpavgb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpavgw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A | 0x10000000,             // vpblendvb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A | 0x10000000,             // vpblendw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vpclmulqdq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpeqb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpeqd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpcmpeqq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpeqw
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A | DOPE_COMPARE,                      // vpcmpestri
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A | DOPE_COMPARE,                      // vpcmpestrm
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpgtb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpgtd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpcmpgtq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpgtw
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A | DOPE_COMPARE,                      // vpcmpistri
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A | DOPE_COMPARE,                      // vpcmpistrm
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vperm2f128
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vpermilpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpermilpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vpermilps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpermilps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vpextrb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vpextrd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vpextrq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vpextrw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vpextrw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vphaddd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vphaddsw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vphaddw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vphminposuw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vphsubd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vphsubsw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vphsubw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vpinsrb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vpinsrd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A | DOPE_W1,                // vpinsrq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpinsrw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpmaddubsw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpmaddwd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpmaxsb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpmaxsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpmaxsw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpmaxub
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpmaxud
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpmaxuw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpminsb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpminsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpminsw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpminub
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpminud
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpminuw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vpmovmskb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovsxbd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovsxbq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovsxbw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovsxdq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovsxwd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovsxwq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovzxbd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovzxbq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovzxbw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovzxdq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovzxwd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpmovzxwq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpmuldq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpmulhrsw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpmulhrw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpmulhuw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpmulhw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,       // vpmulld
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpmullw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpmuludq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpor
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpsadbw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpshufb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vpshufd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX,                                            // vpshufhw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX,                                            // vpshuflw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | 0x10000000,             // vpsignb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | 0x10000000,             // vpsignd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | 0x10000000,             // vpsignw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpslld
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpslldq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsllq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsllw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsrad
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsraw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsrld
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsrldq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsrlq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsrlw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsubb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsubd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsubq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsubsb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsubsw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsubusb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsubusw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpsubw
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_66_0F | DOPE_VEX | DOPE_0F_38 | DOPE_COMPARE,                      // vptest
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpunpckhbw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpunpckhdq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpunpckhqdq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpunpckhwd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpunpcklbw
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpunpckldq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpunpcklqdq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpunpcklwd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vpxor
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vrcpps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vrcpss
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vroundpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vroundps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A | 0x10000000,             // vroundsd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A | 0x10000000,             // vroundss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vrsqrtps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vrsqrtss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vshufpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vshufps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX,                                         // vsqrtpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vsqrtps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV,                                // vsqrtsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV,                                // vsqrtss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vstmxcsr
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vsubpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vsubps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vsubsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vsubss
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                     // vtestpd
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                     // vtestps
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_66_0F | DOPE_VEX | DOPE_COMPARE,                         // vucomisd
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_VEX | DOPE_COMPARE,                                      // vucomiss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vunpckhpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vunpckhps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vunpcklpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vunpcklps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,          // vxorpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_COMMUTATIVE | DOPE_VEX | DOPE_VVVV,                       // vxorps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vzeroall
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX,                                                      // vzeroupper
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vcmpeqpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vcmpeqps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpeqsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpeqss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vcmplepd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vcmpleps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmplesd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpless
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vcmpltpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vcmpltps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpltsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpltss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vcmpneqpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vcmpneqps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpneqsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpneqss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vcmpnlepd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vcmpnleps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpnlesd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpnless
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vcmpnltpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vcmpnltps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpnltsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpnltss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vcmpordpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vcmpordps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpordsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpordss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vcmpunordpd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV,                                          // vcmpunordps
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpunordsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // vcmpunordss
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpeqb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpeqd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpeqw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpcmpeqq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpgtb
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpgtd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV,                             // vpcmpgtw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpcmpgtq
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // _vcvtsd2ss2
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // _vcvtsi2sd2
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // _vcvtsi2ss2
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // _vcvtss2sd2
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // _vrcpss2
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // _vrsqrtss2
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // _vsqrtsd
    DOPE_0F | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | 0x10000000,                   // _vsqrtss
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vpermil2pd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vpermil2ps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmaddps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmaddpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmaddss
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmaddsd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmaddsubps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmaddsubpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmsubaddps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmsubaddpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmsubps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmsubpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmsubss
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfmsubsd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfnmaddps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfnmaddpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfnmaddss
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfnmaddsd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfnmsubps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfnmsubpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfnmsubss
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VVVV | DOPE_0F_3A | DOPE_XOP | DOPE_XOP_MEM_FIRST,     // vfnmsubsd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpcomb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpcomw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpcomd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpcomq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpcomub
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpcomuw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpcomud
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpcomuq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8 | DOPE_XOP_MEM_FIRST,                  // vpcmov
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8 | DOPE_XOP_MEM_FIRST,                  // vpperm
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmacssww
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmacsww
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmacsswd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmacswd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmacssdd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmacsdd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmacssdql
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmacsdql
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmacssdqh
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmacsdqh
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmadcsswd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_8,                                       // vpmadcswd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_8,                                                   // vprotb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_8,                                                   // vprotw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_8,                                                   // vprotd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_8,                                                   // vprotq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vprotb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vprotw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vprotd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vprotq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vpshlb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vpshlw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vpshld
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vpshlq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vpshab
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vpshaw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vpshad
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_XOP_MEM_FIRST,                  // vpshaq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vfrczps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vfrczpd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_XOP | DOPE_XOP_9 | 0x10000000,                                    // vfrczss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_XOP | DOPE_XOP_9 | 0x10000000,                                    // vfrczsd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphaddbw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphaddbd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphaddbq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphaddwd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphaddwq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphadddq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphaddubw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphaddubd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphaddubq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphadduwd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphadduwq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphaddudq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphsubbw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphsubwd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // vphsubdq
    DOPE_NO_SIZE_PREFIX | DOPE_XOP | DOPE_XOP_9,                                                                    // llwpcb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_9,                                                   // slwpcb
    DOPE_NO_SIZE_PREFIX | DOPE_VVVV | DOPE_XOP | DOPE_XOP_A,                                                        // lwpval
    DOPE_NO_SIZE_PREFIX | DOPE_VVVV | DOPE_XOP | DOPE_XOP_A,                                                        // lwpins
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3,                                                                 // rdfsbase
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3,                                                                 // rdgsbase
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_DST_FIRST,                                                                     // rdrand
    DOPE_NO_SIZE_PREFIX | DOPE_F3,                                                                                  // wrfsbase
    DOPE_NO_SIZE_PREFIX | DOPE_F3,                                                                                  // wrgsbase
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vcvtph2ps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vcvtps2ph
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,  // bextr
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,  // andn
    DOPE_SETS_FLAGS | DOPE_DST_FIRST | DOPE_F3,                                                                     // tzcnt
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,  // blsr
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,  // blsmsk
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,  // blsi
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_XOP | DOPE_XOP_A | DOPE_W_FROM_SIZE,              // bextr
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_W_FROM_SIZE,  // blcfill
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_W_FROM_SIZE,  // blsfill
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_W_FROM_SIZE,  // blcs
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_W_FROM_SIZE,  // tzmsk
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_W_FROM_SIZE,  // blcic
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_W_FROM_SIZE,  // blsic
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_W_FROM_SIZE,  // t1mskc
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_W_FROM_SIZE,  // blcmsk
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VVVV | DOPE_XOP | DOPE_XOP_9 | DOPE_W_FROM_SIZE,  // blci
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmadd132pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmadd213pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmadd231pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmaddsub132pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmaddsub213pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmaddsub231pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmsub132pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmsub213pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmsub231pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmsubadd132pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmsubadd213pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfmsubadd231pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfnmadd132pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfnmadd213pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfnmadd231pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfnmsub132pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfnmsub213pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND, // vfnmsub231pd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmadd132ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmadd213ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmadd231ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmaddsub132ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmaddsub213ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmaddsub231ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmsub132ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmsub213ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmsub231ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmsubadd132ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmsubadd213ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfmsubadd231ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfnmadd132ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfnmadd213ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfnmadd231ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfnmsub132ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfnmsub213ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND,     // vfnmsub231ps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfmadd132sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfmadd213sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfmadd231sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfmsub132sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfmsub213sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfmsub231sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfnmadd132sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfnmadd213sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfnmadd231sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfnmsub132sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfnmsub213sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | DOPE_VVVV_SECOND | 0x10000000, // vfnmsub231sd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfmadd132ss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfmadd213ss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfmadd231ss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfmsub132ss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfmsub213ss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfmsub231ss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfnmadd132ss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfnmadd213ss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfnmadd231ss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfnmsub132ss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfnmsub213ss
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_VVVV_SECOND | 0x10000000, // vfnmsub231ss
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A,                                      // vextracti128
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vinserti128
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vpblendd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpbroadcastb
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpbroadcastw
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpbroadcastd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vpbroadcastq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_38,                                      // vbroadcasti128
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpermd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A | DOPE_W1,                            // vpermq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_0F_3A | DOPE_W1,                            // vpermpd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpermps
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_3A,                          // vperm2i128
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpmaskmovd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1,                // vpmaskmovq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpmaskmovd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1,                // vpmaskmovq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpsllvd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1,                // vpsllvq
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpsravd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38,                          // vpsrlvd
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1,                // vpsrlvq
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | 0x10000000, // vgatherdpd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | 0x10000000,           // vgatherdps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | 0x10000000, // vgatherqpd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | 0x10000000,           // vgatherqps
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | 0x10000000,           // vpgatherdd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | 0x10000000, // vpgatherdq
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | 0x10000000,           // vpgatherqd
    DOPE_NO_SIZE_PREFIX | DOPE_TWO_ADDRESS | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W1 | 0x10000000, // vpgatherqq
    DOPE_SETS_FLAGS | DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,  // bzhi
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,          // mulx
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,          // pdep
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,          // pext
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_0F_3A | DOPE_W_FROM_SIZE,                      // rorx
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F3 | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,          // sarx
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_66_0F | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,       // shlx
    DOPE_NO_SIZE_PREFIX | DOPE_DST_FIRST | DOPE_F2 | DOPE_VEX | DOPE_VVVV | DOPE_0F_38 | DOPE_W_FROM_SIZE,          // shrx
    DOPE_66_0F | DOPE_BYTE2,                                                                                        // invpcid
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_LOCK | DOPE_HLE | 0x400,                           // xacquire lock add
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_LOCK | DOPE_HLE,                                            // xacquire lock cmpxchg
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_LOCK | DOPE_HLE,                                            // xacquire lock xadd
    DOPE_SETS_FLAGS | DOPE_TWO_ADDRESS | DOPE_COMMUTATIVE | DOPE_LOCK | DOPE_HLE | 0x400,                           // xrelease lock add
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_LOCK | DOPE_HLE,                                            // xrelease lock cmpxchg
    DOPE_SETS_FLAGS | DOPE_0F | DOPE_TWO_ADDRESS | DOPE_LOCK | DOPE_HLE,                                            // xrelease lock xadd
    DOPE_DST_FIRST | DOPE_HLE,                                                                                      // xrelease mov
    DOPE_BYTE2,                                                                                                     // xbegin $+6
    DOPE_BYTE2,                                                                                                     // xbegin
    DOPE_BYTE2,                                                                                                     // xabort
    DOPE_0F | DOPE_BYTE2,                                                                                           // xend
    DOPE_0F | DOPE_BYTE2,                                                                                           // xtest
    0,                                                                                                              // _last
};
