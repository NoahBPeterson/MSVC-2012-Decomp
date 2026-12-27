// OpSchedInfoAtom: what the scheduler knows about each machine instruction when the code is for an Intel Atom
// (/favor:ATOM).
#include "opcodes.h"

struct tagOPSCHEDINFO {
    int latency;                    // cycles until the result is there, less one
    int throughput;                 // cycles until the next one of its kind can start, less one
    int ports;
};

// The low byte is the number for an instruction that does not touch memory; the second is added when it does.
#define CYCLES(plain, memory) ((plain) & 0xff | ((memory) & 0xff) << 8)
enum { ASK = 0x10000 };             // not in the table: SchmdLatencyCallbacks, SchmdThroughputCallbacks compute it

// The first byte is for an instruction that does not touch memory, the second for one that does; when its high half is 0, the
// first serves for both (SchmdDagIssuePort). The names are those of Intel's manual, and the numbers agree with it.
enum { PORT_0 = 0x10, PORT_1 = 0x20, BOTH_PORTS = 0x30, ANY_PORT = 0x40 };
enum { MULTIPLIER = 1, INTEGER = 2, FLOATING = 4 };
#define PORTS(plain, memory) ((plain) | (memory) << 8)
enum { ASK_PORT = 0x20000 };        // SchmdPortCallbacks knows
extern const tagOPSCHEDINFO OpSchedInfoAtom[OPCODE_COUNT];

// @ 0x10023ac0 data
const tagOPSCHEDINFO OpSchedInfoAtom[OPCODE_COUNT] = {
    { 0, 0, 0 },                                                          // _first
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _emit
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // adc
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // add
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // addpd
    { CYCLES(4, 0), 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },            // addps
    { CYCLES(4, 0), 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },            // addsd
    { CYCLES(4, 0), 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },            // addss
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // addsubpd
    { CYCLES(4, 0), 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },            // addsubps
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // and
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // andnpd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // andnps
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // andpd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // andps
    { CYCLES(15, 0), CYCLES(14, 0), PORTS(BOTH_PORTS | INTEGER, 0) },     // bsf
    { CYCLES(15, 0), CYCLES(14, 0), PORTS(BOTH_PORTS | INTEGER, 0) },     // bsr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // bswap
    { ASK, ASK, PORTS(PORT_1 | INTEGER, 0) | ASK_PORT },                  // bt
    { ASK, ASK, PORTS(PORT_1 | INTEGER, BOTH_PORTS) },                    // btc
    { ASK, ASK, PORTS(PORT_1 | INTEGER, BOTH_PORTS) },                    // btr
    { ASK, ASK, PORTS(PORT_1 | INTEGER, BOTH_PORTS) },                    // bts
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lock_btr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lock_bts
    { ASK, ASK, PORTS(BOTH_PORTS | INTEGER, 0) },                         // call
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cbw
    { 0, 0, PORTS(ANY_PORT | INTEGER, 0) },                               // cdq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cdqe
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // clc
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cld
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // clflush
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cli
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // clts
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cmc
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovo
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovno
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovb
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovae
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmove
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovne
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovbe
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmova
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovs
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovns
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovp
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovnp
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovl
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovge
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovle
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmovg
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // cmp
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpeqpd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpeqps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpeqsd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpeqss
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmplepd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpleps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmplesd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpless
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpltpd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpltps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpltsd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpltss
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpneqpd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpneqps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpneqsd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpneqss
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpnlepd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpnleps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpnlesd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpnless
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpnltpd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpnltps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpnltsd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpnltss
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpordpd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpordps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpordsd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpordss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cmps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpunordpd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpunordps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpunordsd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // cmpunordss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cmpxchg
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cmpxchg8b
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cmpxchg16b
    { CYCLES(8, 1), CYCLES(7, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // comisd
    { CYCLES(8, 1), CYCLES(7, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // comiss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cpuid
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtdq2pd
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtdq2ps
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtpd2dq
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtpd2pi
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtpd2ps
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtpi2pd
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtpi2ps
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtps2dq
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtps2pd
    { CYCLES(4, 0), CYCLES(0, 4), PORTS(PORT_1 | FLOATING, BOTH_PORTS) }, // cvtps2pi
    { CYCLES(7, 1), CYCLES(6, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtsd2si
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtsd2ss
    { ASK, CYCLES(4, -1), PORTS(BOTH_PORTS | FLOATING, 0) },              // cvtsi2sd
    { ASK, CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },               // cvtsi2ss
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvtss2sd
    { ASK, ASK, PORTS(BOTH_PORTS | FLOATING, 0) },                        // cvtss2si
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvttpd2dq
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvttpd2pi
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvttps2dq
    { CYCLES(4, 0), CYCLES(0, 4), PORTS(PORT_1 | FLOATING, BOTH_PORTS) }, // cvttps2pi
    { CYCLES(7, 1), CYCLES(6, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cvttsd2si
    { ASK, ASK, PORTS(BOTH_PORTS | FLOATING, 0) },                        // cvttss2si
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cwd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cwde
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // daa
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // das
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _data
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // dec
    { ASK, ASK, PORTS(BOTH_PORTS | INTEGER, 0) },                         // div
    { CYCLES(124, 0), CYCLES(123, 0), PORTS(BOTH_PORTS | FLOATING, 0) },  // divpd
    { CYCLES(69, 0), CYCLES(68, 0), PORTS(BOTH_PORTS | FLOATING, 0) },    // divps
    { CYCLES(61, 0), CYCLES(60, 0), PORTS(BOTH_PORTS | FLOATING, 0) },    // divsd
    { CYCLES(33, 0), CYCLES(32, 0), PORTS(BOTH_PORTS | FLOATING, 0) },    // divss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _eaddGCref
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // _efwait
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // emms
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // _emov
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // enter
    { CYCLES(0, 2), CYCLES(0, 1), PORTS(BOTH_PORTS | INTEGER, 0) },       // _epop
    { CYCLES(0, 1), 0, PORTS(BOTH_PORTS | INTEGER, 0) },                  // _epush
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _eret
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // esc
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // f2xm1
    { 0, 0, PORTS(ANY_PORT | FLOATING, 0) },                              // fabs
    { CYCLES(4, 0), CYCLES(0, 3), PORTS(PORT_1 | FLOATING, BOTH_PORTS) }, // fadd
    { CYCLES(4, 0), CYCLES(0, 3), PORTS(PORT_1 | FLOATING, BOTH_PORTS) }, // faddp
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fbld
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fbstp
    { 0, 0, PORTS(ANY_PORT | FLOATING, 0) },                              // fchs
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fclex
    { CYCLES(5, 0), CYCLES(4, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fcmovb
    { CYCLES(5, 0), CYCLES(4, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fcmovbe
    { CYCLES(5, 0), CYCLES(4, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fcmove
    { CYCLES(5, 0), CYCLES(4, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fcmovb
    { CYCLES(5, 0), CYCLES(4, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fcmovnbe
    { CYCLES(5, 0), CYCLES(4, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fcmovne
    { CYCLES(5, 0), CYCLES(4, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fcmovnu
    { CYCLES(5, 0), CYCLES(4, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fcmovu
    { 0, 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },                       // fcom
    { CYCLES(8, 0), CYCLES(7, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fcomi
    { CYCLES(8, 0), CYCLES(7, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fcomip
    { 0, 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },                       // fcomp
    { 0, 0, PORTS(PORT_1 | FLOATING, 0) },                                // fcompp
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | FLOATING, 0) },    // fcos
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fdecstp
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fdisi
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // fdiv
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // fdivp
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // fdivr
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // fdivrp
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // femms
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // feni
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // ffree
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // ffreep
    { CYCLES(10, 0), CYCLES(9, 0), PORTS(BOTH_PORTS | FLOATING, 0) },     // fiadd
    { CYCLES(6, 0), CYCLES(5, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // ficom
    { CYCLES(6, 0), CYCLES(5, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // ficomp
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // fidiv
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // fidivr
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fild
    { CYCLES(10, 0), CYCLES(9, 0), PORTS(BOTH_PORTS | FLOATING, 0) },     // fimul
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fincstp
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // finit
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fist
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fistp
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fisttp
    { CYCLES(10, 0), CYCLES(9, 0), PORTS(BOTH_PORTS | FLOATING, 0) },     // fisub
    { CYCLES(10, 0), CYCLES(9, 0), PORTS(BOTH_PORTS | FLOATING, 0) },     // fisubr
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // fld
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // fld1
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fldcw
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fldenv
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fldl2e
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fldl2t
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fldlg2
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fldln2
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fldpi
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // _fldt
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fldz
    { CYCLES(4, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // fmul
    { CYCLES(4, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // fmulp
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fnclex
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fndisi
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fneni
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fninit
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fnop
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fnsave
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fnstcw
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fnstenv
    { CYCLES(9, 4), CYCLES(8, 4), PORTS(BOTH_PORTS | FLOATING, 0) },      // fnstsw
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | FLOATING, 0) },    // fpatan
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // fprem
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // fprem1
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | FLOATING, 0) },    // fptan
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // frndint
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // frstor
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fsave
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fscale
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fsetpm
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | FLOATING, 0) },    // fsin
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | FLOATING, 0) },    // fsincos
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // fsqrt
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | FLOATING, BOTH_PORTS) },          // fst
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fstcw
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fstenv
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | FLOATING, BOTH_PORTS) },          // fstp
    { CYCLES(9, 4), CYCLES(8, 4), PORTS(BOTH_PORTS | FLOATING, 0) },      // fstsw
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | FLOATING, BOTH_PORTS) },          // _fsttp
    { CYCLES(4, 0), CYCLES(0, 3), PORTS(PORT_1 | FLOATING, BOTH_PORTS) }, // fsub
    { CYCLES(4, 0), CYCLES(0, 3), PORTS(PORT_1 | FLOATING, BOTH_PORTS) }, // fsubp
    { CYCLES(4, 0), CYCLES(0, 3), PORTS(PORT_1 | FLOATING, BOTH_PORTS) }, // fsubr
    { CYCLES(4, 0), CYCLES(0, 3), PORTS(PORT_1 | FLOATING, BOTH_PORTS) }, // fsubrp
    { 0, 0, PORTS(PORT_1 | FLOATING, 0) },                                // ftst
    { 0, 0, PORTS(PORT_1 | FLOATING, 0) },                                // fucom
    { CYCLES(8, 0), CYCLES(7, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fucomi
    { CYCLES(8, 0), CYCLES(7, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fucomip
    { 0, 0, PORTS(PORT_1 | FLOATING, 0) },                                // fucomp
    { 0, 0, PORTS(PORT_1 | FLOATING, 0) },                                // fucompp
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fwait
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // fxam
    { 0, 0, PORTS(ANY_PORT | FLOATING, 0) },                              // fxch
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fxrstor
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fxrstor64
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fxsave
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fxsave64
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fxtract
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fyl2x
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fyl2xp1
    { CYCLES(7, 1), CYCLES(6, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // haddpd
    { CYCLES(7, 1), CYCLES(6, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // haddps
    { CYCLES(7, 1), CYCLES(6, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // hsubpd
    { CYCLES(7, 1), CYCLES(6, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // hsubps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // hlt
    { ASK, ASK, PORTS(BOTH_PORTS | INTEGER, 0) },                         // idiv
    { CYCLES(5, 2), CYCLES(4, 2), PORTS(BOTH_PORTS | MULTIPLIER, 0) },    // imul
    { ASK, ASK, PORTS(PORT_0 | MULTIPLIER, 0) | ASK_PORT },               // _imul2
    { ASK, ASK, PORTS(PORT_0 | MULTIPLIER, 0) | ASK_PORT },               // _imul3
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // inc
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // in
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // ins
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // int
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // rgn_int
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // invd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // invlpg
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // iret
    { 0, 0, PORTS(PORT_1 | INTEGER, 0) },                                 // _jcc
    { 0, 0, PORTS(PORT_1 | INTEGER, 0) },                                 // _jcc
    { CYCLES(3, 0), 0, PORTS(BOTH_PORTS | INTEGER, 0) },                  // jcxz
    { CYCLES(3, 0), 0, PORTS(BOTH_PORTS | INTEGER, 0) },                  // jecxz
    { ASK, 0, PORTS(PORT_1 | INTEGER, 0) | ASK_PORT },                    // jmp
    { CYCLES(1, 0), 0, PORTS(BOTH_PORTS | INTEGER, 0) },                  // rex_jmp
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _jmp1632
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _jmp3216
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // jmp
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lar
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _lastp1
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // LDCARRY
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // LDCARRY1
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // LDCARRYI64
    { CYCLES(2, 0), CYCLES(1, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // lddqu
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // ldmxcsr
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // LDONESMM
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // LDZERO
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // LDZEROMM
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // LDZEROPD
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // LDZEROPS
    { 0, 0, PORTS(PORT_1 | INTEGER, 0) },                                 // lea
    { CYCLES(1, 0), CYCLES(1, 0), PORTS(BOTH_PORTS | INTEGER, 0) },       // leave
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lfence
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lfs
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lgdt
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lgs
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lidt
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _ljcc
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lldt
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lmsw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lock
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lock add
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lock and
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lock cmpxchg
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lock cmpxchg16b
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // lock inc
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // lock dec
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lock or
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lock xadd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lock xor
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lods
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // loop
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // loopnz
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // loopz
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lsl
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // ltr
    { CYCLES(1, 0), 0, PORTS(ANY_PORT | FLOATING, 0) },                   // maskmovdqu
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // maskmovq
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // maxpd
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // maxps
    { CYCLES(4, 0), 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },            // maxsd
    { CYCLES(4, 0), 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },            // maxss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // mfence
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // minpd
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // minps
    { CYCLES(4, 0), 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },            // minsd
    { CYCLES(4, 0), 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },            // minss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // monitor
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // mov
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // movapd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // movaps
    { ASK, 0, PORTS(PORT_0 | FLOATING, 0) },                              // movd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // movddup
    { 0, 0, PORTS(ANY_PORT | FLOATING, 0) },                              // movdq2q
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // _emovdqa
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // movdqa
    { ASK, CYCLES(0, 1), PORTS(ANY_PORT | FLOATING, BOTH_PORTS) },        // movdqu
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // movhlps
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // movhpd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // movhps
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // movlhps
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // movlpd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // movlps
    { CYCLES(2, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // movmskpd
    { CYCLES(2, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // movmskps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // movntdq
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // movnti
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // movntpd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // movntps
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // movntq
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // movq
    { 0, 0, PORTS(ANY_PORT | FLOATING, 0) },                              // movq2dq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // movs
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // movsdx
    { 0, 0, PORTS(ANY_PORT | FLOATING, 0) },                              // _movsd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // movshdup
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // movsldup
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _movsr
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // movss
    { 0, 0, PORTS(ANY_PORT | FLOATING, 0) },                              // _movss
    { ASK, 0, PORTS(PORT_0 | INTEGER, 0) },                               // movsx
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // movsxd
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // _movsxw
    { ASK, CYCLES(0, 1), PORTS(ANY_PORT | FLOATING, BOTH_PORTS) },        // movupd
    { ASK, CYCLES(0, 1), PORTS(ANY_PORT | FLOATING, BOTH_PORTS) },        // movups
    { ASK, 0, PORTS(PORT_0 | INTEGER, 0) },                               // movzx
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // movzxd
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // _movzxw
    { ASK, ASK, PORTS(BOTH_PORTS | MULTIPLIER, 0) },                      // mul
    { CYCLES(8, 1), CYCLES(7, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // mulpd
    { CYCLES(4, 0), CYCLES(1, 0), PORTS(PORT_0 | FLOATING, 0) },          // mulps
    { CYCLES(4, 0), CYCLES(1, 0), PORTS(PORT_0 | FLOATING, 0) },          // mulsd
    { CYCLES(3, 0), CYCLES(1, 0), PORTS(PORT_0 | FLOATING, 0) },          // mulss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // mwait
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // neg
    { 0, 0, PORTS(ANY_PORT | INTEGER, 0) },                               // nop
    { 0, 0, PORTS(ANY_PORT | INTEGER, 0) },                               // rgn_nop
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // not
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // or
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // orpd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // orps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // out
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // outs
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _addxd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _addxs
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cmov
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cmov16
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _cmppd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _cmpps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _cmpsd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _cmpss
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _divxd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _divxs
    { CYCLES(4, 0), CYCLES(3, 0), PORTS(BOTH_PORTS | FLOATING, 0) },      // fcmov
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _maxxd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _maxxs
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _minxd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _minxs
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _movmm
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _movq168
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _movq816
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _mulxd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _mulxs
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _packss
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _padd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _padds
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _paddus
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _pcmpeq
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _pcmpgt
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _psll
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _psra
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _psrl
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _psub
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _psubs
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _psubus
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _punpckh
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _punpckl
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _rcpxs
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _rsqrtxs
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _scc
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _sqrtxd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _sqrtxs
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _subxd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // _subxs
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // packssdw
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // packsswb
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // packuswb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // paddb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // paddd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // paddq
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // paddsb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // paddsw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // paddusb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // paddusw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // paddw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pand
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pandn
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // pause
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pavgb
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pavgusb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pavgw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pcmpeqb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pcmpeqd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pcmpeqw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pcmpgtb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pcmpgtd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pcmpgtw
    { CYCLES(3, 0), 0, PORTS(BOTH_PORTS | FLOATING, 0) },                 // pextrw
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pf2id
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pf2iw
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfacc
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfadd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfcmpeq
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfcmpge
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfcmpgt
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfmax
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfmin
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfmul
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfnacc
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfpnacc
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfrcp
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfrcpit1
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfrcpit2
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfrsqit1
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfrsqrt
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfsub
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pfsubr
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pi2fd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pi2fw
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // pinsrw
    { CYCLES(4, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // pmaddwd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pmaxsw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pmaxub
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pminsw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pminub
    { CYCLES(2, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // pmovmskb
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmulhrw
    { CYCLES(4, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // pmulhuw
    { CYCLES(4, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // pmulhw
    { CYCLES(4, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // pmullw
    { CYCLES(4, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // pmuludq
    { CYCLES(0, 2), CYCLES(0, 1), PORTS(BOTH_PORTS | INTEGER, 0) },       // pop
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // popf
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // por
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // prefetch
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // prefetchnta
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // prefetcht0
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // prefetcht1
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // prefetcht2
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // prefetchw
    { CYCLES(4, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // psadbw
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // pshufd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // pshufhw
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // pshuflw
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // pshufw
    { ASK, 0, PORTS(BOTH_PORTS | FLOATING, 0) | ASK_PORT },               // pslld
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // pslldq
    { ASK, 0, PORTS(BOTH_PORTS | FLOATING, 0) | ASK_PORT },               // psllq
    { ASK, 0, PORTS(BOTH_PORTS | FLOATING, 0) | ASK_PORT },               // psllw
    { ASK, ASK, PORTS(BOTH_PORTS | FLOATING, 0) | ASK_PORT },             // psrad
    { ASK, ASK, PORTS(BOTH_PORTS | FLOATING, 0) | ASK_PORT },             // psraw
    { ASK, CYCLES(0, 1), PORTS(BOTH_PORTS | FLOATING, 0) | ASK_PORT },    // psrld
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // psrldq
    { ASK, CYCLES(0, 1), PORTS(BOTH_PORTS | FLOATING, 0) | ASK_PORT },    // psrlq
    { ASK, CYCLES(0, 1), PORTS(BOTH_PORTS | FLOATING, 0) | ASK_PORT },    // psrlw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // psubb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // psubd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // psubq
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // psubsb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // psubsw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // psubusb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // psubusw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // psubw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // pswapd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // punpckhbw
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // punpckhdq
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // punpckhqdq
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // punpckhwd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // punpcklbw
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // punpckldq
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // punpcklqdq
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // punpcklwd
    { CYCLES(0, 1), 0, PORTS(BOTH_PORTS | INTEGER, 0) },                  // push
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // pushf
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pxor
    { ASK, ASK, PORTS(BOTH_PORTS | INTEGER, 0) | ASK_PORT },              // rcl
    { CYCLES(7, 1), CYCLES(6, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // rcpps
    { CYCLES(3, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // rcpss
    { ASK, ASK, PORTS(BOTH_PORTS | INTEGER, 0) },                         // rcr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // rdmsr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _rdxmsr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // rdpmc
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // rdtsc
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // rep
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | INTEGER, 0) },     // repe cmps
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | INTEGER, 0) },     // rep ins
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | INTEGER, 0) },     // rep lods
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | INTEGER, 0) },     // rep movs
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | INTEGER, 0) },     // rep outs
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | INTEGER, 0) },     // repne scas
    { CYCLES(24, 0), CYCLES(23, 0), PORTS(BOTH_PORTS | INTEGER, 0) },     // rep stos
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // repnz
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // repz
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // ret
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // fatret
    { CYCLES(78, 0), CYCLES(77, 0), PORTS(BOTH_PORTS | INTEGER, 0) },     // retf
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // rol
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // ror
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _rpush
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // rsqrtps
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // rsqrtss
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // sar
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // sbb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // scas
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // cmps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _seg
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // clgi
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // invlpga
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // skinit
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // stgi
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmload
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmrun
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmsave
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmxon
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmclear
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmptrld
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmptrst
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmxoff
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmlaunch
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmresume
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmread
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmwrite
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // invept
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // invvpid
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // phaddw
    { CYCLES(2, 1), CYCLES(1, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // phaddd
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // phaddsw
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // phsubw
    { CYCLES(2, 1), CYCLES(1, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // phsubd
    { CYCLES(6, 1), CYCLES(5, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // phsubsw
    { CYCLES(4, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // pmaddubsw
    { CYCLES(4, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // pmulhrsw
    { CYCLES(3, 1), CYCLES(2, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // pshufb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // psignb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // psignw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // psignd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // palignr
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pabsb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pabsw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pabsd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // blendpd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // blendps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // blendvpd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // blendvps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // dppd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // dpps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // extractps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // insertps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // movntdqa
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // mpsadbw
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // packusdw
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pblendvb
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pblendw
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pcmpeqq
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pcmpgtq
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pextrb
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pextrd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pextrq
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // phminposuw
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pinsrb
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pinsrd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pinsrq
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pmaxsb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pmaxsd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pmaxud
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pmaxuw
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pminsb
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pminsd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pminud
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // pminuw
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovsxbw
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovsxbd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovsxbq
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovsxwd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovsxwq
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovsxdq
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovzxbw
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovzxbd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovzxbq
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovzxwd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovzxwq
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmovzxdq
    { CYCLES(4, 0), 0, PORTS(PORT_0 | FLOATING, 0) },                     // pmuldq
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pmulld
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // ptest
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // roundpd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // roundps
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // roundsd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // roundss
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pcmpistri
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pcmpistrm
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pcmpestri
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pcmpestrm
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // seto
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setno
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setb
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setae
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // sete
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setne
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setbe
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // seta
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // sets
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setns
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setp
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setnp
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setl
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setge
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setle
    { CYCLES(0, 1), 0, PORTS(ANY_PORT | INTEGER, 0) },                    // setg
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // sfence
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // sgdt
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // shl
    { ASK, ASK, PORTS(BOTH_PORTS | INTEGER, 0) },                         // shld
    { 0, 0, PORTS(PORT_0 | INTEGER, 0) },                                 // shr
    { ASK, ASK, PORTS(BOTH_PORTS | INTEGER, 0) },                         // shrd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // shufpd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // shufps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // sidt
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // sldt
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lods
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // movs
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // smsw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // outs
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // sqrtpd
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // sqrtps
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // sqrtsd
    { CYCLES(64, 0), CYCLES(63, 0), PORTS(PORT_0 | FLOATING, 0) },        // sqrtss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // stc
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // std
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // sti
    { CYCLES(14, 0), CYCLES(13, 0), PORTS(BOTH_PORTS | FLOATING, 0) },    // stmxcsr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // stos
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // str
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // sub
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // subpd
    { CYCLES(4, 0), 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },            // subps
    { CYCLES(4, 0), 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },            // subsd
    { CYCLES(4, 0), 0, PORTS(PORT_1 | FLOATING, BOTH_PORTS) },            // subss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xlat
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // test
    { CYCLES(8, 1), CYCLES(7, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // ucomisd
    { CYCLES(8, 1), CYCLES(7, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // ucomiss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // ud2
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // unpckhpd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // unpckhps
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // unpcklpd
    { 0, 0, PORTS(PORT_0 | FLOATING, 0) },                                // unpcklps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // verr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // verw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // wait
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // wbinvd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // wrmsr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _wrxmsr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xadd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xchg
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xlat
    { 0, 0, PORTS(ANY_PORT | INTEGER, PORT_0) },                          // xor
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // xorpd
    { 0, 0, PORTS(ANY_PORT | FLOATING, PORT_0) },                         // xorps
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cmppd
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cmpps
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cmpsd
    { CYCLES(5, 1), CYCLES(4, 1), PORTS(BOTH_PORTS | FLOATING, 0) },      // cmpss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // check
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // extrq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // extrq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // insertq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // insertq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lzcnt
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // movntsd
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // movntss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // rdtscp
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xrstor
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xsave
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xsaveopt
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xrstor64
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xsave64
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xsaveopt64
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xgetbv
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xsetbv
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // popcnt
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // crc32
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // aesenc
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // aesenclast
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // aesdec
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // aesdeclast
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // aesimc
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // aeskeygenassist
    { 0, 0, PORTS(BOTH_PORTS | FLOATING, 0) },                            // pclmulqdq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaddpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaddps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaddsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaddss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaddsubpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaddsubps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaesdec
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaesdeclast
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaesenc
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaesenclast
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaesimc
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vaeskeygenassist
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vandnpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vandnps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vandpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vandps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vblendpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vblendps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vblendvpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vblendvps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vbroadcastf128
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vbroadcastsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vbroadcastss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmppd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcomisd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcomiss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtdq2pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtdq2ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtpd2dq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtpd2pi
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtpd2ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtpi2pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtpi2ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtps2dq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtps2pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtps2pi
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtsd2si
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtsd2ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtsi2sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtsi2ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtss2sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtss2si
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvttpd2dq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvttpd2pi
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvttps2dq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvttps2pi
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvttsd2si
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvttss2si
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vdivpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vdivps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vdivsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vdivss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vdppd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vdpps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vextractf128
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vextractps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vhaddpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vhaddps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vhsubpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vhsubps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vinsertf128
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vinsertps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vlddqu
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vldmxcsr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmaskmovdqu
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmaskmovpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _vmovpdmem
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmaskmovps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _vmovpsmem
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmaxpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmaxps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmaxsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmaxss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vminpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vminps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vminsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vminss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovapd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovaps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovddup
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovdqa
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovdqu
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovhlps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovhpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovhpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovhps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovhps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovlhps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovlpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovlpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovlps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovlps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovmskpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovmskps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovntdq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovntdqa
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovntpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovntps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovshdup
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovsldup
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovupd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmovups
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmpsadbw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmulpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmulps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmulsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vmulss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vorpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vorps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpabsb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpabsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpabsw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpackssdw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpacksswb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpackusdw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpackuswb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpaddb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpaddd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpaddq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpaddsb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpaddsw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpaddusb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpaddusw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpaddw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpalignr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpand
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpandn
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpavgb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpavgw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpblendvb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpblendw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpclmulqdq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpeqb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpeqd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpeqq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpeqw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpestri
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpestrm
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpgtb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpgtd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpgtq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpgtw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpistri
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpistrm
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vperm2f128
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpermilpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpermilpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpermilps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpermilps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpextrb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpextrd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpextrq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpextrw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpextrw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddsw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphminposuw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphsubd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphsubsw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphsubw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpinsrb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpinsrd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpinsrq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpinsrw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaddubsw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaddwd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaxsb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaxsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaxsw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaxub
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaxud
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaxuw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpminsb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpminsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpminsw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpminub
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpminud
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpminuw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovmskb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovsxbd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovsxbq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovsxbw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovsxdq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovsxwd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovsxwq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovzxbd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovzxbq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovzxbw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovzxdq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovzxwd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmovzxwq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmuldq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmulhrsw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmulhrw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmulhuw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmulhw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmulld
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmullw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmuludq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpor
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsadbw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshufb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshufd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshufhw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshuflw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsignb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsignd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsignw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpslld
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpslldq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsllq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsllw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsrad
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsraw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsrld
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsrldq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsrlq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsrlw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsubb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsubd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsubq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsubsb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsubsw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsubusb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsubusw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsubw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vptest
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpunpckhbw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpunpckhdq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpunpckhqdq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpunpckhwd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpunpcklbw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpunpckldq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpunpcklqdq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpunpcklwd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpxor
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vrcpps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vrcpss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vroundpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vroundps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vroundsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vroundss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vrsqrtps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vrsqrtss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vshufpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vshufps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vsqrtpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vsqrtps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vsqrtsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vsqrtss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vstmxcsr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vsubpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vsubps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vsubsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vsubss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vtestpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vtestps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vucomisd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vucomiss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vunpckhpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vunpckhps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vunpcklpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vunpcklps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vxorpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vxorps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vzeroall
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vzeroupper
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpeqpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpeqps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpeqsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpeqss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmplepd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpleps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmplesd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpless
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpltpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpltps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpltsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpltss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpneqpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpneqps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpneqsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpneqss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpnlepd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpnleps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpnlesd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpnless
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpnltpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpnltps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpnltsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpnltss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpordpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpordps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpordsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpordss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpunordpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpunordps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpunordsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcmpunordss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpeqb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpeqd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpeqw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpeqq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpgtb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpgtd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpgtw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmpgtq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _vcvtsd2ss2
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _vcvtsi2sd2
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _vcvtsi2ss2
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _vcvtss2sd2
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _vrcpss2
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _vrsqrtss2
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _vsqrtsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // _vsqrtss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpermil2pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpermil2ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddsubps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddsubpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubaddps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubaddpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmaddps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmaddpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmaddss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmaddsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsubps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsubpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsubss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsubsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcomb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcomw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcomd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcomq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcomub
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcomuw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcomud
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcomuq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpcmov
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpperm
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmacssww
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmacsww
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmacsswd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmacswd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmacssdd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmacsdd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmacssdql
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmacsdql
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmacssdqh
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmacsdqh
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmadcsswd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmadcswd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vprotb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vprotw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vprotd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vprotq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vprotb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vprotw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vprotd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vprotq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshlb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshlw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshld
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshlq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshab
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshaw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshad
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpshaq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfrczps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfrczpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfrczss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfrczsd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddbw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddbd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddbq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddwd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddwq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphadddq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddubw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddubd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddubq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphadduwd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphadduwq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphaddudq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphsubbw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphsubwd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vphsubdq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // llwpcb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // slwpcb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lwpval
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // lwpins
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // rdfsbase
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // rdgsbase
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // rdrand
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // wrfsbase
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // wrgsbase
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtph2ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vcvtps2ph
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // bextr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // andn
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // tzcnt
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // blsr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // blsmsk
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // blsi
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // bextr
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // blcfill
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // blsfill
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // blcs
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // tzmsk
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // blcic
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // blsic
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // t1mskc
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // blcmsk
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // blci
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd132pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd213pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd231pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddsub132pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddsub213pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddsub231pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub132pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub213pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub231pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubadd132pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubadd213pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubadd231pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd132pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd213pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd231pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub132pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub213pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub231pd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd132ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd213ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd231ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddsub132ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddsub213ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmaddsub231ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub132ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub213ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub231ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubadd132ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubadd213ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsubadd231ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd132ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd213ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd231ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub132ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub213ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub231ps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd132sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd213sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd231sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub132sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub213sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub231sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd132sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd213sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd231sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub132sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub213sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub231sd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd132ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd213ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmadd231ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub132ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub213ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfmsub231ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd132ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd213ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmadd231ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub132ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub213ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vfnmsub231ss
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vextracti128
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vinserti128
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpblendd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpbroadcastb
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpbroadcastw
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpbroadcastd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpbroadcastq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vbroadcasti128
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpermd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpermq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpermpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpermps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vperm2i128
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaskmovd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaskmovq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaskmovd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpmaskmovq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsllvd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsllvq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsravd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsrlvd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpsrlvq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vgatherdpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vgatherdps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vgatherqpd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vgatherqps
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpgatherdd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpgatherdq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpgatherqd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // vpgatherqq
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // bzhi
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // mulx
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // pdep
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // pext
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // rorx
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // sarx
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // shlx
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // shrx
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // invpcid
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xacquire lock add
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xacquire lock cmpxchg
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xacquire lock xadd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xrelease lock add
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xrelease lock cmpxchg
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xrelease lock xadd
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xrelease mov
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xbegin $+6
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xbegin
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xabort
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xend
    { 0, 0, PORTS(BOTH_PORTS | INTEGER, 0) },                             // xtest
    { 0, 0, 0 },                                                          // _last
};
