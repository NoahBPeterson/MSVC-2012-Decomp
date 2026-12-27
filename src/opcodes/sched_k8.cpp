// OpSchedInfoK8: what the scheduler knows about each machine instruction when the code is not for an Atom. The numbers are
// those of AMD's K8, and serve for every other processor too: SchmdInitialize chooses between this table and OpSchedInfoAtom.
#include "opcodes.h"

struct tagOPSCHEDINFO {
    int latency;                    // cycles until the result is there, less one
    int decoder;                    // how the processor takes it apart
    int units;                      // the units that can do it
};

// The low byte is the number for an instruction that does not touch memory; the second is added when it does.
#define CYCLES(plain, memory) ((plain) & 0xff | ((memory) & 0xff) << 8)
enum { ASK = 0x10000 };             // not in the table: SchmdLatencyCallbacks computes it

// AMD's names: one operation, two, or many from the microcode, which stop the other decoders. For an instruction
// without memory, with a source in memory, with the destination in memory (SchmdDagDecoder).
enum { DIRECT = 1, DOUBLE = 2, VECTOR = 3 };
#define DECODE(plain, load, store) ((plain) | (load) << 2 | (store) << 4)
enum { ASK_DECODER = 0x40 };        // SchmdDecoderCallbacks knows
enum { MULTIPLIER = 1, INTEGER = 2, FADD = 4, FMUL = 8, FMISC = 0x10 };    // units, by AMD's names
extern const tagOPSCHEDINFO OpSchedInfoK8[OPCODE_COUNT];

// @ 0x10012788 data
const tagOPSCHEDINFO OpSchedInfoK8[OPCODE_COUNT] = {
    { 0x80000, 0x80, 0 },                                                            // _first
    { 0x80000, 0x80, 0 },                                                            // _emit
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // adc
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // add
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // addpd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // addps
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // addsd
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // addss
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },                       // addsubpd
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },                       // addsubps
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // and
    { CYCLES(3, 5), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // andnpd
    { CYCLES(3, 5), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // andnps
    { CYCLES(3, 5), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // andpd
    { CYCLES(3, 5), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // andps
    { CYCLES(9, 3), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // bsf
    { ASK, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                                // bsr
    { CYCLES(1, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },             // bswap
    { ASK, DECODE(DOUBLE, VECTOR, VECTOR), INTEGER },                                // bt
    { ASK, DECODE(DOUBLE, VECTOR, VECTOR), INTEGER },                                // btc
    { ASK, DECODE(DOUBLE, VECTOR, VECTOR), INTEGER },                                // btr
    { ASK, DECODE(DOUBLE, VECTOR, VECTOR), INTEGER },                                // bts
    { CYCLES(9, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },             // lock_btr
    { CYCLES(9, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },             // lock_bts
    { CYCLES(3, 1), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // call
    { CYCLES(1, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },             // cbw
    { CYCLES(1, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },             // cdq
    { CYCLES(1, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },             // cdqe
    { CYCLES(1, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },             // clc
    { CYCLES(1, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },             // cld
    { CYCLES(1, 0) | 0x20000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },             // clflush
    { CYCLES(4, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },             // cli
    { CYCLES(10, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // clts
    { CYCLES(1, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },             // cmc
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovo
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovno
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovb
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovae
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmove
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovne
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovbe
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmova
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovs
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovns
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovp
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovnp
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovl
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovge
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovle
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmovg
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // cmp
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpeqpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpeqps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpeqsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpeqss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmplepd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpleps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmplesd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpless
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpltpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpltps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpltsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpltss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpneqpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpneqps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpneqsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpneqss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpnlepd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpnleps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpnlesd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpnless
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpnltpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpnltps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpnltsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpnltss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpordpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpordps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpordsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpordss
    { CYCLES(6, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },             // cmps
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpunordpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpunordps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpunordsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // cmpunordss
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // cmpxchg
    { CYCLES(10, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), FADD },               // cmpxchg8b
    { CYCLES(10, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), FADD },               // cmpxchg16b
    { CYCLES(4, 1), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // comisd
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // comiss
    { CYCLES(33, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // cpuid
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // cvtdq2pd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // cvtdq2ps
    { CYCLES(8, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // cvtpd2dq
    { CYCLES(8, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // cvtpd2pi
    { CYCLES(8, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // cvtpd2ps
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // cvtpi2pd
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL | FMISC },           // cvtpi2ps
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // cvtps2dq
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // cvtps2pd
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL | FMISC },           // cvtps2pi
    { CYCLES(9, 1), DECODE(DOUBLE, VECTOR, VECTOR), FADD | FMUL | FMISC },           // cvtsd2si
    { CYCLES(12, -3), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },         // cvtsd2ss
    { CYCLES(11, -5), DECODE(DIRECT, DOUBLE, DOUBLE), FADD | FMUL | FMISC },         // cvtsi2sd
    { CYCLES(14, -5), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },         // cvtsi2ss
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL | FMISC },           // cvtss2sd
    { CYCLES(9, 1), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // cvtss2si
    { CYCLES(8, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // cvttpd2dq
    { CYCLES(8, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // cvttpd2pi
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // cvttps2dq
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL | FMISC },           // cvttps2pi
    { CYCLES(9, 1), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // cvttsd2si
    { CYCLES(9, 1), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // cvttss2si
    { CYCLES(1, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },             // cwd
    { CYCLES(1, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },             // cwde
    { CYCLES(7, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },             // daa
    { CYCLES(7, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },             // das
    { 0, 0x80, 0 },                                                                  // _data
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // dec
    { ASK, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                                // div
    { CYCLES(37, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                         // divpd
    { CYCLES(33, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                         // divps
    { CYCLES(20, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                         // divsd
    { CYCLES(16, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                         // divss
    { 0, 0x80, 0 },                                                                  // _eaddGCref
    { 0x40000, DECODE(DIRECT, DIRECT, DIRECT), 0 },                                  // _efwait
    { CYCLES(6, 0), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL | FMISC },           // emms
    { ASK, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                                // _emov
    { ASK, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                                // enter
    { CYCLES(3, 0), DECODE(DOUBLE, VECTOR, VECTOR), INTEGER },                       // _epop
    { CYCLES(3, 0), DECODE(DIRECT, VECTOR, VECTOR), INTEGER },                       // _epush
    { CYCLES(5, 0) | 0x40000, DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },             // _eret
    { 0x80000, 0x80, 0 },                                                            // esc
    { 0x80000, 0x80, 0 },                                                            // f2xm1
    { 0x80000, 0x80, 0 },                                                            // fabs
    { 0x80000, 0x80, 0 },                                                            // fadd
    { 0x80000, 0x80, 0 },                                                            // faddp
    { 0x80000, 0x80, 0 },                                                            // fbld
    { 0x80000, 0x80, 0 },                                                            // fbstp
    { 0x80000, 0x80, 0 },                                                            // fchs
    { 0x80000, 0x80, 0 },                                                            // fclex
    { 0x80000, 0x80, 0 },                                                            // fcmovb
    { 0x80000, 0x80, 0 },                                                            // fcmovbe
    { 0x80000, 0x80, 0 },                                                            // fcmove
    { 0x80000, 0x80, 0 },                                                            // fcmovb
    { 0x80000, 0x80, 0 },                                                            // fcmovnbe
    { 0x80000, 0x80, 0 },                                                            // fcmovne
    { 0x80000, 0x80, 0 },                                                            // fcmovnu
    { 0x80000, 0x80, 0 },                                                            // fcmovu
    { 0x80000, 0x80, 0 },                                                            // fcom
    { 0x80000, 0x80, 0 },                                                            // fcomi
    { 0x80000, 0x80, 0 },                                                            // fcomip
    { 0x80000, 0x80, 0 },                                                            // fcomp
    { 0x80000, 0x80, 0 },                                                            // fcompp
    { 0x80000, 0x80, 0 },                                                            // fcos
    { 0x80000, 0x80, 0 },                                                            // fdecstp
    { 0x80000, 0x80, 0 },                                                            // fdisi
    { 0x80000, 0x80, 0 },                                                            // fdiv
    { 0x80000, 0x80, 0 },                                                            // fdivp
    { 0x80000, 0x80, 0 },                                                            // fdivr
    { 0x80000, 0x80, 0 },                                                            // fdivrp
    { CYCLES(2, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL | FMISC }, // femms
    { 0x80000, 0x80, 0 },                                                            // feni
    { 0x80000, 0x80, 0 },                                                            // ffree
    { 0x80000, 0x80, 0 },                                                            // ffreep
    { 0x80000, 0x80, 0 },                                                            // fiadd
    { 0x80000, 0x80, 0 },                                                            // ficom
    { 0x80000, 0x80, 0 },                                                            // ficomp
    { 0x80000, 0x80, 0 },                                                            // fidiv
    { 0x80000, 0x80, 0 },                                                            // fidivr
    { 0x80000, 0x80, 0 },                                                            // fild
    { 0x80000, 0x80, 0 },                                                            // fimul
    { 0x80000, 0x80, 0 },                                                            // fincstp
    { 0x80000, 0x80, 0 },                                                            // finit
    { 0x80000, 0x80, 0 },                                                            // fist
    { 0x80000, 0x80, 0 },                                                            // fistp
    { 0x80000, 0x80, 0 },                                                            // fisttp
    { 0x80000, 0x80, 0 },                                                            // fisub
    { 0x80000, 0x80, 0 },                                                            // fisubr
    { 0x80000, 0x80, 0 },                                                            // fld
    { 0x80000, 0x80, 0 },                                                            // fld1
    { 0x80000, 0x80, 0 },                                                            // fldcw
    { 0x80000, 0x80, 0 },                                                            // fldenv
    { 0x80000, 0x80, 0 },                                                            // fldl2e
    { 0x80000, 0x80, 0 },                                                            // fldl2t
    { 0x80000, 0x80, 0 },                                                            // fldlg2
    { 0x80000, 0x80, 0 },                                                            // fldln2
    { 0x80000, 0x80, 0 },                                                            // fldpi
    { 0x80000, 0x80, 0 },                                                            // _fldt
    { 0x80000, 0x80, 0 },                                                            // fldz
    { 0x80000, 0x80, 0 },                                                            // fmul
    { 0x80000, 0x80, 0 },                                                            // fmulp
    { 0x80000, 0x80, 0 },                                                            // fnclex
    { 0x80000, 0x80, 0 },                                                            // fndisi
    { 0x80000, 0x80, 0 },                                                            // fneni
    { 0x80000, 0x80, 0 },                                                            // fninit
    { 0x80000, 0x80, 0 },                                                            // fnop
    { 0x80000, 0x80, 0 },                                                            // fnsave
    { 0x80000, 0x80, 0 },                                                            // fnstcw
    { 0x80000, 0x80, 0 },                                                            // fnstenv
    { 0x80000, 0x80, 0 },                                                            // fnstsw
    { 0x80000, 0x80, 0 },                                                            // fpatan
    { 0x80000, 0x80, 0 },                                                            // fprem
    { 0x80000, 0x80, 0 },                                                            // fprem1
    { 0x80000, 0x80, 0 },                                                            // fptan
    { 0x80000, 0x80, 0 },                                                            // frndint
    { 0x80000, 0x80, 0 },                                                            // frstor
    { 0x80000, 0x80, 0 },                                                            // fsave
    { 0x80000, 0x80, 0 },                                                            // fscale
    { 0x80000, 0x80, 0 },                                                            // fsetpm
    { 0x80000, 0x80, 0 },                                                            // fsin
    { 0x80000, 0x80, 0 },                                                            // fsincos
    { 0x80000, 0x80, 0 },                                                            // fsqrt
    { 0x80000, 0x80, 0 },                                                            // fst
    { 0x80000, 0x80, 0 },                                                            // fstcw
    { 0x80000, 0x80, 0 },                                                            // fstenv
    { 0x80000, 0x80, 0 },                                                            // fstp
    { 0x80000, 0x80, 0 },                                                            // fstsw
    { 0x80000, 0x80, 0 },                                                            // _fsttp
    { 0x80000, 0x80, 0 },                                                            // fsub
    { 0x80000, 0x80, 0 },                                                            // fsubp
    { 0x80000, 0x80, 0 },                                                            // fsubr
    { 0x80000, 0x80, 0 },                                                            // fsubrp
    { 0x80000, 0x80, 0 },                                                            // ftst
    { 0x80000, 0x80, 0 },                                                            // fucom
    { 0x80000, 0x80, 0 },                                                            // fucomi
    { 0x80000, 0x80, 0 },                                                            // fucomip
    { 0x80000, 0x80, 0 },                                                            // fucomp
    { 0x80000, 0x80, 0 },                                                            // fucompp
    { 0x80000, 0x80, 0 },                                                            // fwait
    { 0x80000, 0x80, 0 },                                                            // fxam
    { 0x80000, 0x80, 0 },                                                            // fxch
    { 0x80000, 0x80, 0 },                                                            // fxrstor
    { 0x80000, 0x80, 0 },                                                            // fxrstor64
    { 0x80000, 0x80, 0 },                                                            // fxsave
    { 0x80000, 0x80, 0 },                                                            // fxsave64
    { 0x80000, 0x80, 0 },                                                            // fxtract
    { 0x80000, 0x80, 0 },                                                            // fyl2x
    { 0x80000, 0x80, 0 },                                                            // fyl2xp1
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // haddpd
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // haddps
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // hsubpd
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // hsubps
    { 0x80000, 0x80, 0 },                                                            // hlt
    { ASK, DECODE(VECTOR, VECTOR, VECTOR), MULTIPLIER },                             // idiv
    { ASK, DECODE(DIRECT, DIRECT, DIRECT), MULTIPLIER },                             // imul
    { ASK, ASK_DECODER, MULTIPLIER },                                                // _imul2
    { ASK, DECODE(VECTOR, VECTOR, VECTOR), MULTIPLIER },                             // _imul3
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // inc
    { CYCLES(127, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // in
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // ins
    { CYCLES(127, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                     // int
    { CYCLES(127, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                     // rgn_int
    { CYCLES(127, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // invd
    { CYCLES(90, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // invlpg
    { 0x80000, 0x80, 0 },                                                            // iret
    { CYCLES(1, 0), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // _jcc
    { CYCLES(1, 0), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // _jcc
    { CYCLES(1, 0), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // jcxz
    { CYCLES(1, 0), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // jecxz
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // jmp
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // rex_jmp
    { 0, 0x80, 0 },                                                                  // _jmp1632
    { 0, 0x80, 0 },                                                                  // _jmp3216
    { CYCLES(4, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // jmp
    { CYCLES(22, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // lar
    { 0x80000, 0x80, 0 },                                                            // _lastp1
    { 0x80000, 0x80, 0 },                                                            // LDCARRY
    { 0x80000, 0x80, 0 },                                                            // LDCARRY1
    { 0x80000, 0x80, 0 },                                                            // LDCARRYI64
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                         // lddqu
    { CYCLES(13, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // ldmxcsr
    { 0x80000, 0x80, 0 },                                                            // LDONESMM
    { 0x80000, 0x80, 0 },                                                            // LDZERO
    { 0x80000, 0x80, 0 },                                                            // LDZEROMM
    { 0x80000, 0x80, 0 },                                                            // LDZEROPD
    { 0x80000, 0x80, 0 },                                                            // LDZEROPS
    { ASK, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                                // lea
    { CYCLES(3, 0) | 0x40000, DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },             // leave
    { 0, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                                  // lfence
    { 0x80000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                            // lfs
    { CYCLES(37, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // lgdt
    { 0x80000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                            // lgs
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // lidt
    { 0x80000, 0x80, 0 },                                                            // _ljcc
    { 0x80000, 0x80, 0 },                                                            // lldt
    { 0x80000, 0x80, 0 },                                                            // lmsw
    { 0, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                                  // lock
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // lock add
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // lock and
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // lock cmpxchg
    { CYCLES(10, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), FADD },               // lock cmpxchg16b
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // lock inc
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // lock dec
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // lock or
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // lock xadd
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // lock xor
    { CYCLES(4, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // lods
    { ASK, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                                // loop
    { ASK, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                                // loopnz
    { ASK, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                                // loopz
    { CYCLES(21, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // lsl
    { 0x80000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                            // lss
    { 0x80000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                            // ltr
    { CYCLES(24, 0), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },          // maskmovdqu
    { CYCLES(24, 0), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },          // maskmovq
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // maxpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // maxps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // maxsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // maxss
    { 0, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                                  // mfence
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // minpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // minps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // minsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // minss
    { CYCLES(6, 0) | 0x40000, DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },             // monitor
    { ASK, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                                // mov
    { ASK, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                                  // movapd
    { ASK, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                                  // movaps
    { ASK, ASK_DECODER, FMISC },                                                     // movd
    { CYCLES(4, 4), DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                         // movddup
    { CYCLES(2, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), FMISC },               // movdq2q
    { ASK, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                                  // _emovdqa
    { ASK, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                                  // movdqa
    { ASK, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                                  // movdqu
    { CYCLES(2, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), FMISC },               // movhlps
    { ASK, DECODE(DIRECT, DIRECT, DIRECT), FMISC },                                  // movhpd
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), FMISC },                         // movhps
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), FMISC },                         // movlhps
    { ASK, DECODE(DIRECT, DIRECT, DIRECT), FMISC },                                  // movlpd
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), FMISC },                         // movlps
    { CYCLES(3, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), FMISC },               // movmskpd
    { CYCLES(3, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), FMISC },               // movmskps
    { CYCLES(3, 0) | 0x20000, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },               // movntdq
    { CYCLES(3, 0) | 0x20000, DECODE(DIRECT, DIRECT, DIRECT), FMISC },               // movnti
    { CYCLES(3, 0) | 0x20000, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },               // movntpd
    { CYCLES(3, 0) | 0x20000, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },               // movntps
    { CYCLES(2, 0) | 0x20000, DECODE(DIRECT, DIRECT, DIRECT), FMISC },               // movntq
    { CYCLES(3, 2), ASK_DECODER, FADD | FMUL | FMISC },                              // movq
    { 0x80000, 0x80, 0 },                                                            // movq2dq
    { CYCLES(5, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },             // movs
    { ASK, DECODE(DIRECT, DOUBLE, DIRECT), FADD | FMUL | FMISC },                    // movsdx
    { ASK, DECODE(DIRECT, DOUBLE, DIRECT), FADD | FMUL | FMISC },                    // _movsd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                         // movshdup
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                         // movsldup
    { ASK, ASK_DECODER, INTEGER },                                                   // _movsr
    { ASK, DECODE(DIRECT, DOUBLE, DIRECT), FADD | FMUL | FMISC },                    // movss
    { ASK, DECODE(DIRECT, DOUBLE, DIRECT), FADD | FMUL | FMISC },                    // _movss
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // movsx
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // movsxd
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // _movsxw
    { ASK, DECODE(DOUBLE, VECTOR, VECTOR), FADD | FMUL | FMISC },                    // movupd
    { ASK, DECODE(DOUBLE, VECTOR, VECTOR), FADD | FMUL | FMISC },                    // movups
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // movzx
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // movzxd
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // _movzxw
    { ASK, ASK_DECODER, MULTIPLIER },                                                // mul
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // mulpd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // mulps
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // mulsd
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // mulss
    { CYCLES(50, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },                      // mwait
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // neg
    { 0x40000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                            // nop
    { 0x40000, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                            // rgn_nop
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // not
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // or
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // orpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // orps
    { CYCLES(127, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // out
    { CYCLES(127, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // outs
    { 0x80000, 0x80, 0 },                                                            // _addxd
    { 0x80000, 0x80, 0 },                                                            // _addxs
    { 0x80000, 0x80, 0 },                                                            // cmov
    { 0x80000, 0x80, 0 },                                                            // cmov16
    { 0x80000, 0x80, 0 },                                                            // _cmppd
    { 0x80000, 0x80, 0 },                                                            // _cmpps
    { 0x80000, 0x80, 0 },                                                            // _cmpsd
    { 0x80000, 0x80, 0 },                                                            // _cmpss
    { 0x80000, 0x80, 0 },                                                            // _divxd
    { 0x80000, 0x80, 0 },                                                            // _divxs
    { 0x80000, 0x80, 0 },                                                            // fcmov
    { 0x80000, 0x80, 0 },                                                            // _maxxd
    { 0x80000, 0x80, 0 },                                                            // _maxxs
    { 0x80000, 0x80, 0 },                                                            // _minxd
    { 0x80000, 0x80, 0 },                                                            // _minxs
    { 0x80000, 0x80, 0 },                                                            // _movmm
    { 0x80000, 0x80, 0 },                                                            // _movq168
    { 0x80000, 0x80, 0 },                                                            // _movq816
    { 0x80000, 0x80, 0 },                                                            // _mulxd
    { 0x80000, 0x80, 0 },                                                            // _mulxs
    { 0x80000, 0x80, 0 },                                                            // _packss
    { 0x80000, 0x80, 0 },                                                            // _padd
    { 0x80000, 0x80, 0 },                                                            // _padds
    { 0x80000, 0x80, 0 },                                                            // _paddus
    { 0x80000, 0x80, 0 },                                                            // _pcmpeq
    { 0x80000, 0x80, 0 },                                                            // _pcmpgt
    { 0x80000, 0x80, 0 },                                                            // _psll
    { 0x80000, 0x80, 0 },                                                            // _psra
    { 0x80000, 0x80, 0 },                                                            // _psrl
    { 0x80000, 0x80, 0 },                                                            // _psub
    { 0x80000, 0x80, 0 },                                                            // _psubs
    { 0x80000, 0x80, 0 },                                                            // _psubus
    { 0x80000, 0x80, 0 },                                                            // _punpckh
    { 0x80000, 0x80, 0 },                                                            // _punpckl
    { 0x80000, 0x80, 0 },                                                            // _rcpxs
    { 0x80000, 0x80, 0 },                                                            // _rsqrtxs
    { 0x80000, 0x80, 0 },                                                            // _scc
    { 0x80000, 0x80, 0 },                                                            // _sqrtxd
    { 0x80000, 0x80, 0 },                                                            // _sqrtxs
    { 0x80000, 0x80, 0 },                                                            // _subxd
    { 0x80000, 0x80, 0 },                                                            // _subxs
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // packssdw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // packsswb
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // packuswb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // paddb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // paddd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // paddq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // paddsb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // paddsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // paddusb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // paddusw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // paddw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pand
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pandn
    { 0, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                                  // pause
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pavgb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pavgusb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pavgw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pcmpeqb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pcmpeqd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pcmpeqw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pcmpgtb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pcmpgtd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pcmpgtw
    { CYCLES(4, 0) | 0x40000, DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },             // pextrw
    { 0x80000, 0x80, 0 },                                                            // pf2id
    { 0x80000, 0x80, 0 },                                                            // pf2iw
    { 0x80000, 0x80, 0 },                                                            // pfacc
    { 0x80000, 0x80, 0 },                                                            // pfadd
    { 0x80000, 0x80, 0 },                                                            // pfcmpeq
    { 0x80000, 0x80, 0 },                                                            // pfcmpge
    { 0x80000, 0x80, 0 },                                                            // pfcmpgt
    { 0x80000, 0x80, 0 },                                                            // pfmax
    { 0x80000, 0x80, 0 },                                                            // pfmin
    { 0x80000, 0x80, 0 },                                                            // pfmul
    { 0x80000, 0x80, 0 },                                                            // pfnacc
    { 0x80000, 0x80, 0 },                                                            // pfpnacc
    { 0x80000, 0x80, 0 },                                                            // pfrcp
    { 0x80000, 0x80, 0 },                                                            // pfrcpit1
    { 0x80000, 0x80, 0 },                                                            // pfrcpit2
    { 0x80000, 0x80, 0 },                                                            // pfrsqit1
    { 0x80000, 0x80, 0 },                                                            // pfrsqrt
    { 0x80000, 0x80, 0 },                                                            // pfsub
    { 0x80000, 0x80, 0 },                                                            // pfsubr
    { 0x80000, 0x80, 0 },                                                            // pi2fd
    { 0x80000, 0x80, 0 },                                                            // pi2fw
    { CYCLES(10, -6), DECODE(VECTOR, DOUBLE, DOUBLE), INTEGER },                     // pinsrw
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // pmaddwd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pmaxsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pmaxub
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pminsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pminub
    { CYCLES(3, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // pmovmskb
    { 0x80000, 0x80, 0 },                                                            // pmulhrw
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // pmulhuw
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // pmulhw
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // pmullw
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // pmuludq
    { CYCLES(3, 0), DECODE(DOUBLE, VECTOR, VECTOR), INTEGER },                       // pop
    { CYCLES(15, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // popf
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // por
    { 0, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                                  // prefetch
    { 0, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                                  // prefetchnta
    { 0, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                                  // prefetcht0
    { 0, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                                  // prefetcht1
    { 0, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                                  // prefetcht2
    { 0, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                                  // prefetchw
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // psadbw
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pshufd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pshufhw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pshuflw
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL },                   // pshufw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pslld
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pslldq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psllq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psllw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psrad
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psraw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psrld
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psrldq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psrlq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psrlw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psubb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psubd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psubq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psubsb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psubsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psubusb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psubusw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psubw
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL },                   // pswapd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // punpckhbw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // punpckhdq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // punpckhqdq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // punpckhwd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // punpcklbw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // punpckldq
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL },                   // punpcklqdq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // punpcklwd
    { CYCLES(3, 0), DECODE(DIRECT, VECTOR, VECTOR), INTEGER },                       // push
    { CYCLES(4, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // pushf
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pxor
    { ASK, ASK_DECODER, INTEGER },                                                   // rcl
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // rcpps
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // rcpss
    { ASK, ASK_DECODER, INTEGER },                                                   // rcr
    { CYCLES(87, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // rdmsr
    { CYCLES(87, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // _rdxmsr
    { CYCLES(50, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // rdpmc
    { CYCLES(12, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // rdtsc
    { 0x80000, 0x80, 0 },                                                            // rep
    { CYCLES(15, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // repe cmps
    { CYCLES(15, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // rep ins
    { CYCLES(15, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // rep lods
    { CYCLES(15, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // rep movs
    { CYCLES(15, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // rep outs
    { CYCLES(15, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // repne scas
    { CYCLES(15, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // rep stos
    { CYCLES(15, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // repnz
    { CYCLES(15, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // repz
    { CYCLES(5, 0) | 0x40000, DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },             // ret
    { CYCLES(5, 0) | 0x40000, DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },             // fatret
    { CYCLES(35, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // retf
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // rol
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // ror
    { 0x80000, 0x80, 0 },                                                            // _rpush
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // rsqrtps
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // rsqrtss
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // sar
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // sbb
    { CYCLES(4, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // scas
    { CYCLES(4, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // cmps
    { 0x80000, 0x80, 0 },                                                            // _seg
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // clgi
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // invlpga
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // skinit
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // stgi
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // vmload
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // vmrun
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // vmsave
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // vmxon
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // vmclear
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // vmptrld
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // vmptrst
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // vmxoff
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // vmlaunch
    { CYCLES(127, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // vmresume
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // vmread
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // vmwrite
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // invept
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // invvpid
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // phaddw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // phaddd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // phaddsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // phsubw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // phsubd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // phsubsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pmaddubsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pmulhrsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pshufb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psignb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psignw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // psignd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // palignr
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pabsb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pabsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pabsd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // blendpd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // blendps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // blendvpd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // blendvps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // dppd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // dpps
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // extractps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // insertps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                         // movntdqa
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // mpsadbw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // packusdw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pblendvb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pblendw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pcmpeqq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pcmpgtq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pextrb
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pextrd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pextrq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // phminposuw
    { CYCLES(2, 2), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL },                   // pinsrb
    { CYCLES(2, 2), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL },                   // pinsrd
    { CYCLES(2, 2), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL },                   // pinsrq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pmaxsb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pmaxsd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pmaxud
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pmaxuw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pminsb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pminsd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pminud
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pminuw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovsxbw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovsxbd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovsxbq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovsxwd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovsxwq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovsxdq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovzxbw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovzxbd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovzxbq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovzxwd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovzxwq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // pmovzxdq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pmuldq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pmulld
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // ptest
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // roundpd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // roundps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // roundsd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // roundss
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // pcmpistri
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // pcmpistrm
    { CYCLES(4, 1), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // pcmpestri
    { CYCLES(4, 1), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // pcmpestrm
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // seto
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setno
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setb
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setae
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // sete
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setne
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setbe
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // seta
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // sets
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setns
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setp
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setnp
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setl
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setge
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setle
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // setg
    { CYCLES(2, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // sfence
    { CYCLES(17, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // sgdt
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // shl
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // shld
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // shr
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // shrd
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), FMUL },                          // shufpd
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), FMUL },                          // shufps
    { CYCLES(18, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // sidt
    { CYCLES(5, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // sldt
    { 0x80000, 0x80, 0 },                                                            // lods
    { 0x80000, 0x80, 0 },                                                            // movs
    { CYCLES(4, -1), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // smsw
    { 0x80000, 0x80, 0 },                                                            // outs
    { CYCLES(51, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                         // sqrtpd
    { CYCLES(39, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                         // sqrtps
    { CYCLES(29, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                         // sqrtsd
    { CYCLES(19, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                         // sqrtss
    { CYCLES(1, 0), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // stc
    { CYCLES(2, 0), DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },                       // std
    { CYCLES(4, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // sti
    { CYCLES(11, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // stmxcsr
    { CYCLES(4, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // stos
    { CYCLES(5, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // str
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // sub
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // subpd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // subps
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // subsd
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // subss
    { 0x80000, 0x80, 0 },                                                            // xlat
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // test
    { CYCLES(4, 1), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // ucomisd
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // ucomiss
    { 0x80000, 0x80, 0 },                                                            // ud2
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // unpckhpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // unpckhps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // unpcklpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // unpcklps
    { CYCLES(11, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // verr
    { CYCLES(11, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // verw
    { 0, DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                                  // wait
    { CYCLES(127, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                     // wbinvd
    { CYCLES(127, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                     // wrmsr
    { CYCLES(127, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                     // _wrxmsr
    { CYCLES(2, 3), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // xadd
    { CYCLES(2, 14), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // xchg
    { CYCLES(5, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // xlat
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xor
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // xorpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // xorps
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmppd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpps
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpsd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // cmpss
    { 0x80000, 0x80, 0 },                                                            // check
    { CYCLES(2, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL },         // extrq
    { CYCLES(2, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL },         // extrq
    { CYCLES(5, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },         // insertq
    { CYCLES(5, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },         // insertq
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // lzcnt
    { CYCLES(2, 0) | 0x20000, DECODE(DIRECT, DIRECT, DIRECT), FMISC },               // movntsd
    { CYCLES(2, 0) | 0x20000, DECODE(DIRECT, DIRECT, DIRECT), FMISC },               // movntss
    { CYCLES(-71, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },           // rdtscp
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xrstor
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xsave
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xsaveopt
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xrstor64
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xsave64
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xsaveopt64
    { CYCLES(33, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // xgetbv
    { CYCLES(33, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // xsetbv
    { CYCLES(2, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // popcnt
    { CYCLES(1, 3), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // crc32
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // aesenc
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // aesenclast
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // aesdec
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // aesdeclast
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // aesimc
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // aeskeygenassist
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // pclmulqdq
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vaddpd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vaddps
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vaddsd
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vaddss
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },                       // vaddsubpd
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), INTEGER },                       // vaddsubps
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vaesdec
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vaesdeclast
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vaesenc
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vaesenclast
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vaesimc
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vaeskeygenassist
    { CYCLES(3, 5), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vandnpd
    { CYCLES(3, 5), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vandnps
    { CYCLES(3, 5), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vandpd
    { CYCLES(3, 5), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vandps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vblendpd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vblendps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vblendvpd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vblendvps
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // vbroadcastf128
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // vbroadcastsd
    { CYCLES(1, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // vbroadcastss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmppd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpss
    { CYCLES(4, 1), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // vcomisd
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // vcomiss
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // vcvtdq2pd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // vcvtdq2ps
    { CYCLES(8, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // vcvtpd2dq
    { CYCLES(8, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // vcvtpd2pi
    { CYCLES(8, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // vcvtpd2ps
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // vcvtpi2pd
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL | FMISC },           // vcvtpi2ps
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // vcvtps2dq
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // vcvtps2pd
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL | FMISC },           // vcvtps2pi
    { CYCLES(9, 1), DECODE(DOUBLE, VECTOR, VECTOR), FADD | FMUL | FMISC },           // vcvtsd2si
    { CYCLES(12, -3), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },         // vcvtsd2ss
    { CYCLES(11, -5), DECODE(DIRECT, DOUBLE, DOUBLE), FADD | FMUL | FMISC },         // vcvtsi2sd
    { CYCLES(14, -5), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },         // vcvtsi2ss
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL | FMISC },           // vcvtss2sd
    { CYCLES(9, 1), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // vcvtss2si
    { CYCLES(8, 2), DECODE(DOUBLE, VECTOR, VECTOR), FADD | FMUL | FMISC },           // vcvttpd2dq
    { CYCLES(8, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // vcvttpd2pi
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // vcvttps2dq
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL | FMISC },           // vcvttps2pi
    { CYCLES(9, 1), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // vcvttsd2si
    { CYCLES(9, 1), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // vcvttss2si
    { CYCLES(37, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                         // vdivpd
    { CYCLES(33, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                         // vdivps
    { CYCLES(20, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                         // vdivsd
    { CYCLES(16, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                         // vdivss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vdppd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vdpps
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vextractf128
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vextractps
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vhaddpd
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vhaddps
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vhsubpd
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vhsubps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vinsertf128
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vinsertps
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                         // vlddqu
    { CYCLES(13, 0) | 0x20000, DECODE(VECTOR, VECTOR, VECTOR), INTEGER },            // vldmxcsr
    { CYCLES(24, 0), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },          // vmaskmovdqu
    { CYCLES(24, 0), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },          // vmaskmovpd
    { CYCLES(24, 0), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },          // _vmovpdmem
    { CYCLES(24, 0), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },          // vmaskmovps
    { CYCLES(24, 0), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },          // _vmovpsmem
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vmaxpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vmaxps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vmaxsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vmaxss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vminpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vminps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vminsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vminss
    { ASK, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                                  // vmovapd
    { ASK, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                                  // vmovaps
    { CYCLES(4, 4), DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                         // vmovd
    { CYCLES(4, 4), DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                         // vmovddup
    { ASK, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                                  // vmovdqa
    { ASK, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                                  // vmovdqu
    { CYCLES(2, 0) | 0x40000, DECODE(DIRECT, DIRECT, DIRECT), FMISC },               // vmovhlps
    { ASK, DECODE(DIRECT, DIRECT, DIRECT), FMISC },                                  // vmovhpd
    { ASK, DECODE(DIRECT, DIRECT, DIRECT), FMISC },                                  // vmovhpd
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), FMISC },                         // vmovhps
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), FMISC },                         // vmovhps
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), FMISC },                         // vmovlhps
    { ASK, DECODE(DIRECT, DIRECT, DIRECT), FMISC },                                  // vmovlpd
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), FMISC },                         // vmovlpd
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), FMISC },                         // vmovlps
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), FMISC },                         // vmovlps
    { CYCLES(3, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), FMISC },               // vmovmskpd
    { CYCLES(3, 0) | 0x40000, DECODE(VECTOR, VECTOR, VECTOR), FMISC },               // vmovmskps
    { CYCLES(3, 0) | 0x20000, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },               // vmovntdq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                         // vmovntdqa
    { CYCLES(3, 0) | 0x20000, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },               // vmovntpd
    { CYCLES(3, 0) | 0x20000, DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },               // vmovntps
    { CYCLES(3, 2), ASK_DECODER, FADD | FMUL | FMISC },                              // vmovq
    { CYCLES(3, 2), ASK_DECODER, FADD | FMUL | FMISC },                              // vmovq
    { ASK, DECODE(DIRECT, DOUBLE, DIRECT), FADD | FMUL | FMISC },                    // vmovsd
    { ASK, DECODE(DIRECT, DOUBLE, DIRECT), FADD | FMUL | FMISC },                    // vmovsd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                         // vmovshdup
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMISC },                         // vmovsldup
    { ASK, DECODE(DIRECT, DOUBLE, DIRECT), FADD | FMUL | FMISC },                    // vmovss
    { ASK, DECODE(DIRECT, DOUBLE, DIRECT), FADD | FMUL | FMISC },                    // vmovss
    { ASK, DECODE(DOUBLE, VECTOR, VECTOR), FADD | FMUL | FMISC },                    // vmovupd
    { ASK, DECODE(DOUBLE, VECTOR, VECTOR), FADD | FMUL | FMISC },                    // vmovups
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vmpsadbw
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vmulpd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vmulps
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // vmulsd
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // vmulss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vorpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vorps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpabsb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpabsd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpabsw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpackssdw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpacksswb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpackusdw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpackuswb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpaddb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpaddd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpaddq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpaddsb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpaddsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpaddusb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpaddusw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpaddw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpalignr
    { CYCLES(3, 5), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vpand
    { CYCLES(3, 5), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vpandn
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpavgb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpavgw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpblendvb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpblendw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpclmulqdq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpeqb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpeqd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpeqq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpeqw
    { CYCLES(4, 1), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // vpcmpestri
    { CYCLES(4, 1), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // vpcmpestrm
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpgtb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpgtd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpgtq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpgtw
    { CYCLES(4, 1), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // vpcmpistri
    { CYCLES(4, 1), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // vpcmpistrm
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // vperm2f128
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // vpermilpd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // vpermilpd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // vpermilps
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD },                          // vpermilps
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpextrb
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpextrd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpextrq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpextrw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpextrw
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vphaddd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vphaddsw
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vphaddw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphminposuw
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vphsubd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vphsubsw
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vphsubw
    { CYCLES(2, 2), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL },                   // vpinsrb
    { CYCLES(2, 2), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL },                   // vpinsrd
    { CYCLES(2, 2), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL },                   // vpinsrq
    { CYCLES(2, 2), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL },                   // vpinsrw
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vpmaddubsw
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vpmaddwd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmaxsb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmaxsd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmaxsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmaxub
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmaxud
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmaxuw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpminsb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpminsd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpminsw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpminub
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpminud
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpminuw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovmskb
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovsxbd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovsxbq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovsxbw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovsxdq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovsxwd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovsxwq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovzxbd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovzxbq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovzxbw
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovzxdq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovzxwd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmovzxwq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmuldq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmulhrsw
    { 0x80000, 0x80, 0 },                                                            // vpmulhrw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmulhuw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmulhw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmulld
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vpmullw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmuludq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpor
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsadbw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpshufb
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpshufd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpshufhw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpshuflw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsignb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsignd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsignw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpslld
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpslldq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsllq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsllw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsrad
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsraw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsrld
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsrldq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsrlq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsrlw
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vpsubb
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vpsubd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vpsubq
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vpsubsb
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vpsubsw
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vpsubusb
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vpsubusw
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vpsubw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vptest
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpunpckhbw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpunpckhdq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpunpckhqdq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpunpckhwd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpunpcklbw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpunpckldq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpunpcklqdq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpunpcklwd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vpxor
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vrcpps
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // vrcpss
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vroundpd
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vroundps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vroundsd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vroundss
    { CYCLES(4, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vrsqrtps
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // vrsqrtss
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), FMUL },                          // vshufpd
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), FMUL },                          // vshufps
    { CYCLES(51, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                         // vsqrtpd
    { CYCLES(39, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                         // vsqrtps
    { CYCLES(29, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                         // vsqrtsd
    { CYCLES(19, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                         // vsqrtss
    { CYCLES(11, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                      // vstmxcsr
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vsubpd
    { CYCLES(5, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vsubps
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vsubsd
    { CYCLES(4, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vsubss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vtestpd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vtestps
    { CYCLES(4, 1), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // vucomisd
    { CYCLES(4, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL | FMISC },           // vucomiss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vunpckhpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vunpckhps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // vunpcklpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vunpcklps
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vxorpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FMUL },                          // vxorps
    { CYCLES(2, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // vzeroall
    { CYCLES(2, 0), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // vzeroupper
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpeqpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpeqps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpeqsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpeqss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmplepd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpleps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmplesd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpless
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpltpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpltps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpltsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpltss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpneqpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpneqps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpneqsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpneqss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpnlepd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpnleps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpnlesd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpnless
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpnltpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpnltps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpnltsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpnltss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpordpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpordps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpordsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpordss
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpunordpd
    { CYCLES(3, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD },                          // vcmpunordps
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpunordsd
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD },                          // vcmpunordss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpeqb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpeqd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpeqw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpeqq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpgtb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpgtd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpgtw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpcmpgtq
    { CYCLES(12, -3), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },         // _vcvtsd2ss2
    { CYCLES(11, -5), DECODE(DIRECT, DOUBLE, DOUBLE), FADD | FMUL | FMISC },         // _vcvtsi2sd2
    { CYCLES(14, -5), DECODE(VECTOR, DOUBLE, DOUBLE), FADD | FMUL | FMISC },         // _vcvtsi2ss2
    { CYCLES(2, 2), DECODE(DIRECT, DIRECT, DIRECT), FADD | FMUL | FMISC },           // _vcvtss2sd2
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // _vrcpss2
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                          // _vrsqrtss2
    { CYCLES(29, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                         // _vsqrtsd
    { CYCLES(19, 2), DECODE(DIRECT, DIRECT, DIRECT), FMUL },                         // _vsqrtss
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpermil2pd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpermil2ps
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmaddps
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmaddpd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmaddss
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmaddsd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmaddsubps
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmaddsubpd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmsubaddps
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmsubaddpd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmsubps
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmsubpd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmsubss
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfmsubsd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfnmaddps
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfnmaddpd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfnmaddss
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfnmaddsd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfnmsubps
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfnmsubpd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfnmsubss
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfnmsubsd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpcomb
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpcomw
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpcomd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpcomq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpcomub
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpcomuw
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpcomud
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpcomuq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpcmov
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpperm
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmacssww
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmacsww
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmacsswd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmacswd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmacssdd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmacsdd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmacssdql
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmacsdql
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmacssdqh
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmacsdqh
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmadcsswd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpmadcswd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vprotb
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vprotw
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vprotd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vprotq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vprotb
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vprotw
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vprotd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vprotq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpshlb
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpshlw
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpshld
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpshlq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpshab
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpshaw
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpshad
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vpshaq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfrczps
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfrczpd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfrczss
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vfrczsd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphaddbw
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphaddbd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphaddbq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphaddwd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphaddwq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphadddq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphaddubw
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphaddubd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphaddubq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphadduwd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphadduwq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphaddudq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphsubbw
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphsubwd
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vphsubdq
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // llwpcb
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // slwpcb
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // lwpval
    { CYCLES(6, 5), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // lwpins
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // rdfsbase
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // rdgsbase
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // rdrand
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // wrfsbase
    { CYCLES(2, 0), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // wrgsbase
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // vcvtph2ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL | FMISC },           // vcvtps2ph
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // bextr
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // andn
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // tzcnt
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // blsr
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // blsmsk
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // blsi
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // bextr
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // blcfill
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // blsfill
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // blcs
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // tzmsk
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // blcic
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // blsic
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // t1mskc
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // blcmsk
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // blci
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd132pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd213pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd231pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmaddsub132pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmaddsub213pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmaddsub231pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub132pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub213pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub231pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsubadd132pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsubadd213pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsubadd231pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd132pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd213pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd231pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub132pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub213pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub231pd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd132ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd213ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd231ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmaddsub132ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmaddsub213ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmaddsub231ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub132ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub213ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub231ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsubadd132ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsubadd213ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsubadd231ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd132ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd213ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd231ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub132ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub213ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub231ps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd132sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd213sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd231sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub132sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub213sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub231sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd132sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd213sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd231sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub132sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub213sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub231sd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd132ss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd213ss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmadd231ss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub132ss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub213ss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfmsub231ss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd132ss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd213ss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmadd231ss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub132ss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub213ss
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vfnmsub231ss
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vextracti128
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vinserti128
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpblendd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpbroadcastb
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpbroadcastw
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpbroadcastd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpbroadcastq
    { CYCLES(2, 2), DECODE(VECTOR, VECTOR, VECTOR), FADD | FMUL },                   // vbroadcasti128
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpermd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpermq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpermpd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpermps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vperm2i128
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmaskmovd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmaskmovq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmaskmovd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpmaskmovq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsllvd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsllvq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsravd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsrlvd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpsrlvq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vgatherdpd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vgatherdps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vgatherqpd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vgatherqps
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpgatherdd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpgatherdq
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpgatherqd
    { CYCLES(2, 2), DECODE(DOUBLE, DOUBLE, DOUBLE), FADD | FMUL },                   // vpgatherqq
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // bzhi
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // mulx
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // pdep
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // pext
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // rorx
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // sarx
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // shlx
    { CYCLES(2, 4), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // shrx
    { CYCLES(2, 4), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // invpcid
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // xacquire lock add
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // xacquire lock cmpxchg
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // xacquire lock xadd
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // xrelease lock add
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // xrelease lock cmpxchg
    { CYCLES(3, 2), DECODE(VECTOR, VECTOR, VECTOR), INTEGER },                       // xrelease lock xadd
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xrelease mov
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xbegin $+6
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xbegin
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xabort
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xend
    { CYCLES(3, 2), DECODE(DIRECT, DIRECT, DIRECT), INTEGER },                       // xtest
    { 0x80000, 0x80, 0 },                                                            // _last
};
