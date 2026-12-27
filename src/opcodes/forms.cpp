// Opcode_form: the ways to encode each machine instruction, in the order in which `decode` (code.obj) tries them. The opcode
// bytes that go with them are in Opcode_opbyte.
#include "opcodes.h"

struct FORM_TEMPLATE { unsigned char form[6]; };
enum {
    FORM_RM = 0x1,             // a register and a register or memory
    FORM_RM_IMM = 0x2,         // register or memory, constant
    FORM_ACC_MOFFS = 0x3,      // accumulator and a 64-bit address
    FORM_IMM = 0x4,            // a constant
    FORM_REG_IMM = 0x5,        // constant; the register is in the opcode
    FORM_REG = 0x6,            // the register is in the opcode
    FORM_BARE = 0x7,           // no operand is written
    FORM_SHORT = 0x8,          // a jump with one byte of distance
    FORM_NEAR = 0x9,           // a jump or call with four
    FORM_FAR = 0xa,            // a far jump or call
    FORM_SEGMENT_MOV = 0xb,    // mov with a segment register
    FORM_SEGMENT_STACK = 0xc,  // push or pop of a segment register
    FORM_SPECIAL = 0xd,        // like no other: by opcode, in decode
    FORM_X87 = 0xe,            // x87 with memory or a register
    FORM_X87_INT = 0xf,        // x87 with an integer in memory
    FORM_X87_MEM = 0x10,       // register or memory, opcode extension
    FORM_REP = 0x11,           // two opcode bytes; rex goes between them
    FORM_SHIFT = 0x12,         // shifts and rotates
    FORM_EXTENSION = 0x13,     // register or memory, opcode extension
    FORM_ACC_IMM = 0x14,       // accumulator, constant
    FORM_X87_ARITH = 0x15,     // x87 arithmetic
    FORM_SSE_SHIFT = 0x16,     // sse shifts
    FORM_SSE_COMPARE = 0x17,   // sse compares: byte 2 is the predicate
    FORM_SIGNED = 0x20,             // the constant may be a sign-extended byte
    FORM_DIRECTION = 0x40,          // bit 1 of the opcode says which operand is the register
    FORM_WIDTH = 0x80               // bit 0 of the opcode is off for byte operands
};
extern const FORM_TEMPLATE Opcode_form[OPCODE_COUNT];

// @ 0x1000ea48 data
const FORM_TEMPLATE Opcode_form[OPCODE_COUNT] = {
    { 0 },                                                                                                          // _first
    { 0 },                                                                                                          // _emit
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // adc
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // add
    { FORM_RM },                                                                                                    // addpd
    { FORM_RM },                                                                                                    // addps
    { FORM_RM },                                                                                                    // addsd
    { FORM_RM },                                                                                                    // addss
    { FORM_RM },                                                                                                    // addsubpd
    { FORM_RM },                                                                                                    // addsubps
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // and
    { FORM_RM },                                                                                                    // andnpd
    { FORM_RM },                                                                                                    // andnps
    { FORM_RM },                                                                                                    // andpd
    { FORM_RM },                                                                                                    // andps
    { FORM_RM },                                                                                                    // bsf
    { FORM_RM },                                                                                                    // bsr
    { FORM_REG },                                                                                                   // bswap
    { FORM_SPECIAL, FORM_RM },                                                                                      // bt
    { FORM_SPECIAL, FORM_RM },                                                                                      // btc
    { FORM_SPECIAL, FORM_RM },                                                                                      // btr
    { FORM_SPECIAL, FORM_RM },                                                                                      // bts
    { FORM_SPECIAL, FORM_RM },                                                                                      // lock_btr
    { FORM_SPECIAL, FORM_RM },                                                                                      // lock_bts
    { FORM_NEAR, FORM_FAR, FORM_RM },                                                                               // call
    { FORM_BARE },                                                                                                  // cbw
    { FORM_BARE },                                                                                                  // cdq
    { FORM_BARE },                                                                                                  // cdqe
    { FORM_BARE },                                                                                                  // clc
    { FORM_BARE },                                                                                                  // cld
    { FORM_RM },                                                                                                    // clflush
    { FORM_BARE },                                                                                                  // cli
    { FORM_BARE },                                                                                                  // clts
    { FORM_BARE },                                                                                                  // cmc
    { FORM_RM },                                                                                                    // cmovo
    { FORM_RM },                                                                                                    // cmovno
    { FORM_RM },                                                                                                    // cmovb
    { FORM_RM },                                                                                                    // cmovae
    { FORM_RM },                                                                                                    // cmove
    { FORM_RM },                                                                                                    // cmovne
    { FORM_RM },                                                                                                    // cmovbe
    { FORM_RM },                                                                                                    // cmova
    { FORM_RM },                                                                                                    // cmovs
    { FORM_RM },                                                                                                    // cmovns
    { FORM_RM },                                                                                                    // cmovp
    { FORM_RM },                                                                                                    // cmovnp
    { FORM_RM },                                                                                                    // cmovl
    { FORM_RM },                                                                                                    // cmovge
    { FORM_RM },                                                                                                    // cmovle
    { FORM_RM },                                                                                                    // cmovg
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // cmp
    { FORM_SSE_COMPARE },                                                                                           // cmpeqpd
    { FORM_SSE_COMPARE },                                                                                           // cmpeqps
    { FORM_SSE_COMPARE },                                                                                           // cmpeqsd
    { FORM_SSE_COMPARE },                                                                                           // cmpeqss
    { FORM_SSE_COMPARE },                                                                                           // cmplepd
    { FORM_SSE_COMPARE },                                                                                           // cmpleps
    { FORM_SSE_COMPARE },                                                                                           // cmplesd
    { FORM_SSE_COMPARE },                                                                                           // cmpless
    { FORM_SSE_COMPARE },                                                                                           // cmpltpd
    { FORM_SSE_COMPARE },                                                                                           // cmpltps
    { FORM_SSE_COMPARE },                                                                                           // cmpltsd
    { FORM_SSE_COMPARE },                                                                                           // cmpltss
    { FORM_SSE_COMPARE },                                                                                           // cmpneqpd
    { FORM_SSE_COMPARE },                                                                                           // cmpneqps
    { FORM_SSE_COMPARE },                                                                                           // cmpneqsd
    { FORM_SSE_COMPARE },                                                                                           // cmpneqss
    { FORM_SSE_COMPARE },                                                                                           // cmpnlepd
    { FORM_SSE_COMPARE },                                                                                           // cmpnleps
    { FORM_SSE_COMPARE },                                                                                           // cmpnlesd
    { FORM_SSE_COMPARE },                                                                                           // cmpnless
    { FORM_SSE_COMPARE },                                                                                           // cmpnltpd
    { FORM_SSE_COMPARE },                                                                                           // cmpnltps
    { FORM_SSE_COMPARE },                                                                                           // cmpnltsd
    { FORM_SSE_COMPARE },                                                                                           // cmpnltss
    { FORM_SSE_COMPARE },                                                                                           // cmpordpd
    { FORM_SSE_COMPARE },                                                                                           // cmpordps
    { FORM_SSE_COMPARE },                                                                                           // cmpordsd
    { FORM_SSE_COMPARE },                                                                                           // cmpordss
    { FORM_BARE | FORM_WIDTH },                                                                                     // cmps
    { FORM_SSE_COMPARE },                                                                                           // cmpunordpd
    { FORM_SSE_COMPARE },                                                                                           // cmpunordps
    { FORM_SSE_COMPARE },                                                                                           // cmpunordsd
    { FORM_SSE_COMPARE },                                                                                           // cmpunordss
    { FORM_SPECIAL },                                                                                               // cmpxchg
    { FORM_EXTENSION },                                                                                             // cmpxchg8b
    { FORM_EXTENSION },                                                                                             // cmpxchg16b
    { FORM_RM },                                                                                                    // comisd
    { FORM_RM },                                                                                                    // comiss
    { FORM_BARE },                                                                                                  // cpuid
    { FORM_RM },                                                                                                    // cvtdq2pd
    { FORM_RM },                                                                                                    // cvtdq2ps
    { FORM_RM },                                                                                                    // cvtpd2dq
    { FORM_RM },                                                                                                    // cvtpd2pi
    { FORM_RM },                                                                                                    // cvtpd2ps
    { FORM_RM },                                                                                                    // cvtpi2pd
    { FORM_RM },                                                                                                    // cvtpi2ps
    { FORM_RM },                                                                                                    // cvtps2dq
    { FORM_RM },                                                                                                    // cvtps2pd
    { FORM_RM },                                                                                                    // cvtps2pi
    { FORM_RM },                                                                                                    // cvtsd2si
    { FORM_RM },                                                                                                    // cvtsd2ss
    { FORM_RM },                                                                                                    // cvtsi2sd
    { FORM_RM },                                                                                                    // cvtsi2ss
    { FORM_RM },                                                                                                    // cvtss2sd
    { FORM_RM },                                                                                                    // cvtss2si
    { FORM_RM },                                                                                                    // cvttpd2dq
    { FORM_RM },                                                                                                    // cvttpd2pi
    { FORM_RM },                                                                                                    // cvttps2dq
    { FORM_RM },                                                                                                    // cvttps2pi
    { FORM_RM },                                                                                                    // cvttsd2si
    { FORM_RM },                                                                                                    // cvttss2si
    { FORM_BARE },                                                                                                  // cwd
    { FORM_BARE },                                                                                                  // cwde
    { FORM_BARE },                                                                                                  // daa
    { FORM_BARE },                                                                                                  // das
    { FORM_SPECIAL },                                                                                               // _data
    { FORM_RM | FORM_WIDTH },                                                                                       // dec
    { FORM_EXTENSION | FORM_WIDTH },                                                                                // div
    { FORM_RM },                                                                                                    // divpd
    { FORM_RM },                                                                                                    // divps
    { FORM_RM },                                                                                                    // divsd
    { FORM_RM },                                                                                                    // divss
    { 0 },                                                                                                          // _eaddGCref
    { FORM_BARE },                                                                                                  // _efwait
    { FORM_BARE },                                                                                                  // emms
    { FORM_SEGMENT_MOV | FORM_DIRECTION, FORM_ACC_MOFFS | FORM_WIDTH, FORM_REG_IMM, FORM_RM_IMM | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // _emov
    { FORM_SPECIAL },                                                                                               // enter
    { FORM_SEGMENT_STACK, FORM_IMM | FORM_SIGNED, FORM_REG, FORM_RM },                                              // _epop
    { FORM_SEGMENT_STACK, FORM_IMM | FORM_SIGNED, FORM_REG, FORM_RM },                                              // _epush
    { FORM_SPECIAL },                                                                                               // _eret
    { 0 },                                                                                                          // esc
    { FORM_BARE },                                                                                                  // f2xm1
    { FORM_BARE },                                                                                                  // fabs
    { FORM_X87_ARITH },                                                                                             // fadd
    { FORM_X87_ARITH | FORM_SIGNED },                                                                               // faddp
    { FORM_X87_MEM },                                                                                               // fbld
    { FORM_X87_MEM },                                                                                               // fbstp
    { FORM_BARE },                                                                                                  // fchs
    { FORM_BARE },                                                                                                  // fclex
    { FORM_X87 },                                                                                                   // fcmovb
    { FORM_X87 },                                                                                                   // fcmovbe
    { FORM_X87 },                                                                                                   // fcmove
    { FORM_X87 },                                                                                                   // fcmovb
    { FORM_X87 },                                                                                                   // fcmovnbe
    { FORM_X87 },                                                                                                   // fcmovne
    { FORM_X87 },                                                                                                   // fcmovnu
    { FORM_X87 },                                                                                                   // fcmovu
    { FORM_X87 },                                                                                                   // fcom
    { FORM_X87 },                                                                                                   // fcomi
    { FORM_X87 | FORM_SIGNED },                                                                                     // fcomip
    { FORM_X87 },                                                                                                   // fcomp
    { FORM_BARE },                                                                                                  // fcompp
    { FORM_BARE },                                                                                                  // fcos
    { FORM_BARE },                                                                                                  // fdecstp
    { FORM_BARE },                                                                                                  // fdisi
    { FORM_X87_ARITH },                                                                                             // fdiv
    { FORM_X87_ARITH | FORM_SIGNED },                                                                               // fdivp
    { FORM_X87_ARITH },                                                                                             // fdivr
    { FORM_X87_ARITH | FORM_SIGNED },                                                                               // fdivrp
    { FORM_BARE },                                                                                                  // femms
    { FORM_BARE },                                                                                                  // feni
    { FORM_X87 | FORM_SIGNED },                                                                                     // ffree
    { FORM_X87 | FORM_SIGNED },                                                                                     // ffreep
    { FORM_X87_INT | FORM_DIRECTION },                                                                              // fiadd
    { FORM_X87_INT | FORM_DIRECTION },                                                                              // ficom
    { FORM_X87_INT | FORM_DIRECTION },                                                                              // ficomp
    { FORM_X87_INT | FORM_DIRECTION },                                                                              // fidiv
    { FORM_X87_INT | FORM_DIRECTION },                                                                              // fidivr
    { FORM_SPECIAL, FORM_X87_INT | FORM_DIRECTION },                                                                // fild
    { FORM_X87_INT | FORM_DIRECTION },                                                                              // fimul
    { FORM_BARE },                                                                                                  // fincstp
    { FORM_BARE },                                                                                                  // finit
    { FORM_X87_INT | FORM_DIRECTION },                                                                              // fist
    { FORM_SPECIAL, FORM_X87_INT | FORM_DIRECTION },                                                                // fistp
    { FORM_SPECIAL, FORM_X87_INT | FORM_DIRECTION },                                                                // fisttp
    { FORM_X87_INT | FORM_DIRECTION },                                                                              // fisub
    { FORM_X87_INT | FORM_DIRECTION },                                                                              // fisubr
    { FORM_SPECIAL, FORM_X87_INT },                                                                                 // fld
    { FORM_BARE },                                                                                                  // fld1
    { FORM_X87_MEM },                                                                                               // fldcw
    { FORM_X87_MEM },                                                                                               // fldenv
    { FORM_BARE },                                                                                                  // fldl2e
    { FORM_BARE },                                                                                                  // fldl2t
    { FORM_BARE },                                                                                                  // fldlg2
    { FORM_BARE },                                                                                                  // fldln2
    { FORM_BARE },                                                                                                  // fldpi
    { 0 },                                                                                                          // _fldt
    { FORM_BARE },                                                                                                  // fldz
    { FORM_X87_ARITH },                                                                                             // fmul
    { FORM_X87_ARITH | FORM_SIGNED },                                                                               // fmulp
    { FORM_BARE },                                                                                                  // fnclex
    { FORM_BARE },                                                                                                  // fndisi
    { FORM_BARE },                                                                                                  // fneni
    { FORM_BARE },                                                                                                  // fninit
    { FORM_BARE },                                                                                                  // fnop
    { FORM_X87_MEM },                                                                                               // fnsave
    { FORM_X87_MEM },                                                                                               // fnstcw
    { FORM_X87_MEM },                                                                                               // fnstenv
    { FORM_SPECIAL, FORM_X87_MEM },                                                                                 // fnstsw
    { FORM_BARE },                                                                                                  // fpatan
    { FORM_BARE },                                                                                                  // fprem
    { FORM_BARE },                                                                                                  // fprem1
    { FORM_BARE },                                                                                                  // fptan
    { FORM_BARE },                                                                                                  // frndint
    { FORM_X87_MEM },                                                                                               // frstor
    { FORM_X87_MEM },                                                                                               // fsave
    { FORM_BARE },                                                                                                  // fscale
    { 0 },                                                                                                          // fsetpm
    { FORM_BARE },                                                                                                  // fsin
    { FORM_BARE },                                                                                                  // fsincos
    { FORM_BARE },                                                                                                  // fsqrt
    { FORM_SPECIAL, FORM_X87_INT },                                                                                 // fst
    { FORM_X87_MEM },                                                                                               // fstcw
    { FORM_X87_MEM },                                                                                               // fstenv
    { FORM_SPECIAL, FORM_X87_INT },                                                                                 // fstp
    { FORM_SPECIAL, FORM_X87_MEM },                                                                                 // fstsw
    { 0 },                                                                                                          // _fsttp
    { FORM_X87_ARITH },                                                                                             // fsub
    { FORM_X87_ARITH | FORM_SIGNED },                                                                               // fsubp
    { FORM_X87_ARITH },                                                                                             // fsubr
    { FORM_X87_ARITH | FORM_SIGNED },                                                                               // fsubrp
    { FORM_BARE },                                                                                                  // ftst
    { FORM_X87_ARITH },                                                                                             // fucom
    { FORM_X87 },                                                                                                   // fucomi
    { FORM_X87 | FORM_SIGNED },                                                                                     // fucomip
    { FORM_X87_ARITH },                                                                                             // fucomp
    { FORM_BARE },                                                                                                  // fucompp
    { FORM_BARE },                                                                                                  // fwait
    { FORM_BARE },                                                                                                  // fxam
    { FORM_X87 | FORM_SIGNED },                                                                                     // fxch
    { FORM_RM },                                                                                                    // fxrstor
    { FORM_RM },                                                                                                    // fxrstor64
    { FORM_RM },                                                                                                    // fxsave
    { FORM_RM },                                                                                                    // fxsave64
    { FORM_BARE },                                                                                                  // fxtract
    { FORM_BARE },                                                                                                  // fyl2x
    { FORM_BARE },                                                                                                  // fyl2xp1
    { FORM_RM },                                                                                                    // haddpd
    { FORM_RM },                                                                                                    // haddps
    { FORM_RM },                                                                                                    // hsubpd
    { FORM_RM },                                                                                                    // hsubps
    { FORM_BARE },                                                                                                  // hlt
    { FORM_EXTENSION | FORM_WIDTH },                                                                                // idiv
    { FORM_EXTENSION | FORM_WIDTH },                                                                                // imul
    { FORM_SPECIAL, FORM_RM },                                                                                      // _imul2
    { FORM_SPECIAL },                                                                                               // _imul3
    { FORM_RM | FORM_WIDTH },                                                                                       // inc
    { FORM_SPECIAL },                                                                                               // in
    { FORM_BARE | FORM_WIDTH },                                                                                     // ins
    { FORM_SPECIAL },                                                                                               // int
    { FORM_SPECIAL },                                                                                               // rgn_int
    { FORM_BARE },                                                                                                  // invd
    { FORM_RM },                                                                                                    // invlpg
    { FORM_BARE },                                                                                                  // iret
    { FORM_SPECIAL },                                                                                               // _jcc
    { FORM_SPECIAL },                                                                                               // _jcc
    { FORM_SHORT },                                                                                                 // jcxz
    { FORM_SHORT },                                                                                                 // jecxz
    { FORM_SHORT, FORM_NEAR, FORM_FAR, FORM_RM },                                                                   // jmp
    { FORM_SHORT, FORM_NEAR, FORM_FAR, FORM_RM },                                                                   // rex_jmp
    { 0 },                                                                                                          // _jmp1632
    { 0 },                                                                                                          // _jmp3216
    { FORM_SHORT, FORM_NEAR, FORM_FAR, FORM_RM },                                                                   // jmp
    { FORM_RM },                                                                                                    // lar
    { 0 },                                                                                                          // _lastp1
    { 0 },                                                                                                          // LDCARRY
    { 0 },                                                                                                          // LDCARRY1
    { 0 },                                                                                                          // LDCARRYI64
    { FORM_RM },                                                                                                    // lddqu
    { FORM_RM },                                                                                                    // ldmxcsr
    { 0 },                                                                                                          // LDONESMM
    { 0 },                                                                                                          // LDZERO
    { 0 },                                                                                                          // LDZEROMM
    { 0 },                                                                                                          // LDZEROPD
    { 0 },                                                                                                          // LDZEROPS
    { FORM_RM },                                                                                                    // lea
    { FORM_BARE },                                                                                                  // leave
    { FORM_BARE },                                                                                                  // lfence
    { FORM_RM },                                                                                                    // lfs
    { FORM_RM },                                                                                                    // lgdt
    { FORM_RM },                                                                                                    // lgs
    { FORM_RM },                                                                                                    // lidt
    { 0 },                                                                                                          // _ljcc
    { FORM_RM },                                                                                                    // lldt
    { FORM_RM },                                                                                                    // lmsw
    { FORM_BARE },                                                                                                  // lock
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // lock add
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // lock and
    { FORM_SPECIAL },                                                                                               // lock cmpxchg
    { FORM_EXTENSION },                                                                                             // lock cmpxchg16b
    { FORM_RM | FORM_WIDTH },                                                                                       // lock inc
    { FORM_RM | FORM_WIDTH },                                                                                       // lock dec
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // lock or
    { FORM_SPECIAL },                                                                                               // lock xadd
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // lock xor
    { FORM_BARE | FORM_WIDTH },                                                                                     // lods
    { FORM_SHORT },                                                                                                 // loop
    { FORM_SHORT },                                                                                                 // loopnz
    { FORM_SHORT },                                                                                                 // loopz
    { FORM_RM },                                                                                                    // lsl
    { FORM_RM },                                                                                                    // lss
    { FORM_RM },                                                                                                    // ltr
    { FORM_RM },                                                                                                    // maskmovdqu
    { FORM_RM },                                                                                                    // maskmovq
    { FORM_RM },                                                                                                    // maxpd
    { FORM_RM },                                                                                                    // maxps
    { FORM_RM },                                                                                                    // maxsd
    { FORM_RM },                                                                                                    // maxss
    { FORM_BARE },                                                                                                  // mfence
    { FORM_RM },                                                                                                    // minpd
    { FORM_RM },                                                                                                    // minps
    { FORM_RM },                                                                                                    // minsd
    { FORM_RM },                                                                                                    // minss
    { FORM_BARE },                                                                                                  // monitor
    { FORM_SEGMENT_MOV | FORM_DIRECTION, FORM_ACC_MOFFS | FORM_WIDTH, FORM_REG_IMM, FORM_RM_IMM | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // mov
    { FORM_SPECIAL },                                                                                               // movapd
    { FORM_SPECIAL },                                                                                               // movaps
    { FORM_SPECIAL },                                                                                               // movd
    { FORM_RM },                                                                                                    // movddup
    { FORM_RM },                                                                                                    // movdq2q
    { FORM_SPECIAL },                                                                                               // _emovdqa
    { FORM_SPECIAL },                                                                                               // movdqa
    { FORM_SPECIAL },                                                                                               // movdqu
    { FORM_RM },                                                                                                    // movhlps
    { FORM_SPECIAL },                                                                                               // movhpd
    { FORM_SPECIAL },                                                                                               // movhps
    { FORM_RM },                                                                                                    // movlhps
    { FORM_SPECIAL },                                                                                               // movlpd
    { FORM_SPECIAL },                                                                                               // movlps
    { FORM_RM },                                                                                                    // movmskpd
    { FORM_RM },                                                                                                    // movmskps
    { FORM_RM },                                                                                                    // movntdq
    { FORM_RM },                                                                                                    // movnti
    { FORM_RM },                                                                                                    // movntpd
    { FORM_RM },                                                                                                    // movntps
    { FORM_RM },                                                                                                    // movntq
    { FORM_SPECIAL },                                                                                               // movq
    { FORM_RM },                                                                                                    // movq2dq
    { FORM_BARE | FORM_WIDTH },                                                                                     // movs
    { FORM_SPECIAL },                                                                                               // movsdx
    { FORM_SPECIAL },                                                                                               // _movsd
    { FORM_RM },                                                                                                    // movshdup
    { FORM_RM },                                                                                                    // movsldup
    { FORM_SPECIAL },                                                                                               // _movsr
    { FORM_SPECIAL },                                                                                               // movss
    { FORM_SPECIAL },                                                                                               // _movss
    { FORM_RM },                                                                                                    // movsx
    { FORM_RM },                                                                                                    // movsxd
    { FORM_RM },                                                                                                    // _movsxw
    { FORM_SPECIAL },                                                                                               // movupd
    { FORM_SPECIAL },                                                                                               // movups
    { FORM_RM },                                                                                                    // movzx
    { FORM_SEGMENT_MOV | FORM_DIRECTION, FORM_ACC_MOFFS | FORM_WIDTH, FORM_REG_IMM, FORM_RM_IMM | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // movzxd
    { FORM_RM },                                                                                                    // _movzxw
    { FORM_EXTENSION | FORM_WIDTH },                                                                                // mul
    { FORM_RM },                                                                                                    // mulpd
    { FORM_RM },                                                                                                    // mulps
    { FORM_RM },                                                                                                    // mulsd
    { FORM_RM },                                                                                                    // mulss
    { FORM_BARE },                                                                                                  // mwait
    { FORM_RM | FORM_WIDTH },                                                                                       // neg
    { FORM_SPECIAL },                                                                                               // nop
    { FORM_SPECIAL },                                                                                               // rgn_nop
    { FORM_RM | FORM_WIDTH },                                                                                       // not
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // or
    { FORM_RM },                                                                                                    // orpd
    { FORM_RM },                                                                                                    // orps
    { FORM_SPECIAL },                                                                                               // out
    { FORM_BARE | FORM_WIDTH },                                                                                     // outs
    { 0 },                                                                                                          // _addxd
    { 0 },                                                                                                          // _addxs
    { 0 },                                                                                                          // cmov
    { 0 },                                                                                                          // cmov16
    { 0 },                                                                                                          // _cmppd
    { 0 },                                                                                                          // _cmpps
    { 0 },                                                                                                          // _cmpsd
    { 0 },                                                                                                          // _cmpss
    { 0 },                                                                                                          // _divxd
    { 0 },                                                                                                          // _divxs
    { 0 },                                                                                                          // fcmov
    { 0 },                                                                                                          // _maxxd
    { 0 },                                                                                                          // _maxxs
    { 0 },                                                                                                          // _minxd
    { 0 },                                                                                                          // _minxs
    { 0 },                                                                                                          // _movmm
    { 0 },                                                                                                          // _movq168
    { 0 },                                                                                                          // _movq816
    { 0 },                                                                                                          // _mulxd
    { 0 },                                                                                                          // _mulxs
    { 0 },                                                                                                          // _packss
    { 0 },                                                                                                          // _padd
    { 0 },                                                                                                          // _padds
    { 0 },                                                                                                          // _paddus
    { 0 },                                                                                                          // _pcmpeq
    { 0 },                                                                                                          // _pcmpgt
    { 0 },                                                                                                          // _psll
    { 0 },                                                                                                          // _psra
    { 0 },                                                                                                          // _psrl
    { 0 },                                                                                                          // _psub
    { 0 },                                                                                                          // _psubs
    { 0 },                                                                                                          // _psubus
    { 0 },                                                                                                          // _punpckh
    { 0 },                                                                                                          // _punpckl
    { 0 },                                                                                                          // _rcpxs
    { 0 },                                                                                                          // _rsqrtxs
    { FORM_SPECIAL },                                                                                               // _scc
    { 0 },                                                                                                          // _sqrtxd
    { 0 },                                                                                                          // _sqrtxs
    { 0 },                                                                                                          // _subxd
    { 0 },                                                                                                          // _subxs
    { FORM_RM },                                                                                                    // packssdw
    { FORM_RM },                                                                                                    // packsswb
    { FORM_RM },                                                                                                    // packuswb
    { FORM_RM },                                                                                                    // paddb
    { FORM_RM },                                                                                                    // paddd
    { FORM_RM },                                                                                                    // paddq
    { FORM_RM },                                                                                                    // paddsb
    { FORM_RM },                                                                                                    // paddsw
    { FORM_RM },                                                                                                    // paddusb
    { FORM_RM },                                                                                                    // paddusw
    { FORM_RM },                                                                                                    // paddw
    { FORM_RM },                                                                                                    // pand
    { FORM_RM },                                                                                                    // pandn
    { FORM_BARE },                                                                                                  // pause
    { FORM_RM },                                                                                                    // pavgb
    { FORM_RM },                                                                                                    // pavgusb
    { FORM_RM },                                                                                                    // pavgw
    { FORM_RM },                                                                                                    // pcmpeqb
    { FORM_RM },                                                                                                    // pcmpeqd
    { FORM_RM },                                                                                                    // pcmpeqw
    { FORM_RM },                                                                                                    // pcmpgtb
    { FORM_RM },                                                                                                    // pcmpgtd
    { FORM_RM },                                                                                                    // pcmpgtw
    { FORM_SPECIAL },                                                                                               // pextrw
    { FORM_RM },                                                                                                    // pf2id
    { FORM_RM },                                                                                                    // pf2iw
    { FORM_RM },                                                                                                    // pfacc
    { FORM_RM },                                                                                                    // pfadd
    { FORM_RM },                                                                                                    // pfcmpeq
    { FORM_RM },                                                                                                    // pfcmpge
    { FORM_RM },                                                                                                    // pfcmpgt
    { FORM_RM },                                                                                                    // pfmax
    { FORM_RM },                                                                                                    // pfmin
    { FORM_RM },                                                                                                    // pfmul
    { FORM_RM },                                                                                                    // pfnacc
    { FORM_RM },                                                                                                    // pfpnacc
    { FORM_RM },                                                                                                    // pfrcp
    { FORM_RM },                                                                                                    // pfrcpit1
    { FORM_RM },                                                                                                    // pfrcpit2
    { FORM_RM },                                                                                                    // pfrsqit1
    { FORM_RM },                                                                                                    // pfrsqrt
    { FORM_RM },                                                                                                    // pfsub
    { FORM_RM },                                                                                                    // pfsubr
    { FORM_RM },                                                                                                    // pi2fd
    { FORM_RM },                                                                                                    // pi2fw
    { FORM_SPECIAL },                                                                                               // pinsrw
    { FORM_RM },                                                                                                    // pmaddwd
    { FORM_RM },                                                                                                    // pmaxsw
    { FORM_RM },                                                                                                    // pmaxub
    { FORM_RM },                                                                                                    // pminsw
    { FORM_RM },                                                                                                    // pminub
    { FORM_RM },                                                                                                    // pmovmskb
    { FORM_RM },                                                                                                    // pmulhrw
    { FORM_RM },                                                                                                    // pmulhuw
    { FORM_RM },                                                                                                    // pmulhw
    { FORM_RM },                                                                                                    // pmullw
    { FORM_RM },                                                                                                    // pmuludq
    { FORM_SEGMENT_STACK, FORM_IMM | FORM_SIGNED, FORM_REG, FORM_RM },                                              // pop
    { FORM_BARE },                                                                                                  // popf
    { FORM_RM },                                                                                                    // por
    { FORM_RM },                                                                                                    // prefetch
    { FORM_RM },                                                                                                    // prefetchnta
    { FORM_RM },                                                                                                    // prefetcht0
    { FORM_RM },                                                                                                    // prefetcht1
    { FORM_RM },                                                                                                    // prefetcht2
    { FORM_RM },                                                                                                    // prefetchw
    { FORM_RM },                                                                                                    // psadbw
    { FORM_SPECIAL },                                                                                               // pshufd
    { FORM_SPECIAL },                                                                                               // pshufhw
    { FORM_SPECIAL },                                                                                               // pshuflw
    { FORM_SPECIAL },                                                                                               // pshufw
    { FORM_SSE_SHIFT },                                                                                             // pslld
    { FORM_SSE_SHIFT },                                                                                             // pslldq
    { FORM_SSE_SHIFT },                                                                                             // psllq
    { FORM_SSE_SHIFT },                                                                                             // psllw
    { FORM_SSE_SHIFT },                                                                                             // psrad
    { FORM_SSE_SHIFT },                                                                                             // psraw
    { FORM_SSE_SHIFT },                                                                                             // psrld
    { FORM_SSE_SHIFT },                                                                                             // psrldq
    { FORM_SSE_SHIFT },                                                                                             // psrlq
    { FORM_SSE_SHIFT },                                                                                             // psrlw
    { FORM_RM },                                                                                                    // psubb
    { FORM_RM },                                                                                                    // psubd
    { FORM_RM },                                                                                                    // psubq
    { FORM_RM },                                                                                                    // psubsb
    { FORM_RM },                                                                                                    // psubsw
    { FORM_RM },                                                                                                    // psubusb
    { FORM_RM },                                                                                                    // psubusw
    { FORM_RM },                                                                                                    // psubw
    { FORM_RM },                                                                                                    // pswapd
    { FORM_RM },                                                                                                    // punpckhbw
    { FORM_RM },                                                                                                    // punpckhdq
    { FORM_RM },                                                                                                    // punpckhqdq
    { FORM_RM },                                                                                                    // punpckhwd
    { FORM_RM },                                                                                                    // punpcklbw
    { FORM_RM },                                                                                                    // punpckldq
    { FORM_RM },                                                                                                    // punpcklqdq
    { FORM_RM },                                                                                                    // punpcklwd
    { FORM_SEGMENT_STACK, FORM_IMM | FORM_SIGNED, FORM_REG, FORM_RM },                                              // push
    { FORM_BARE },                                                                                                  // pushf
    { FORM_RM },                                                                                                    // pxor
    { FORM_SHIFT | FORM_WIDTH },                                                                                    // rcl
    { FORM_RM },                                                                                                    // rcpps
    { FORM_RM },                                                                                                    // rcpss
    { FORM_SHIFT | FORM_WIDTH },                                                                                    // rcr
    { FORM_BARE },                                                                                                  // rdmsr
    { FORM_BARE },                                                                                                  // _rdxmsr
    { FORM_BARE },                                                                                                  // rdpmc
    { FORM_BARE },                                                                                                  // rdtsc
    { FORM_BARE },                                                                                                  // rep
    { FORM_REP | FORM_WIDTH },                                                                                      // repe cmps
    { FORM_REP | FORM_WIDTH },                                                                                      // rep ins
    { FORM_REP | FORM_WIDTH },                                                                                      // rep lods
    { FORM_REP | FORM_WIDTH },                                                                                      // rep movs
    { FORM_REP | FORM_WIDTH },                                                                                      // rep outs
    { FORM_REP | FORM_WIDTH },                                                                                      // repne scas
    { FORM_REP | FORM_WIDTH },                                                                                      // rep stos
    { FORM_BARE },                                                                                                  // repnz
    { FORM_BARE },                                                                                                  // repz
    { FORM_SPECIAL },                                                                                               // ret
    { FORM_SPECIAL },                                                                                               // fatret
    { FORM_SPECIAL },                                                                                               // retf
    { FORM_SHIFT | FORM_WIDTH },                                                                                    // rol
    { FORM_SHIFT | FORM_WIDTH },                                                                                    // ror
    { 0 },                                                                                                          // _rpush
    { FORM_RM },                                                                                                    // rsqrtps
    { FORM_RM },                                                                                                    // rsqrtss
    { FORM_SHIFT | FORM_WIDTH },                                                                                    // sar
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // sbb
    { FORM_BARE | FORM_WIDTH },                                                                                     // scas
    { FORM_BARE | FORM_WIDTH },                                                                                     // cmps
    { 0 },                                                                                                          // _seg
    { FORM_BARE },                                                                                                  // clgi
    { FORM_BARE },                                                                                                  // invlpga
    { FORM_BARE },                                                                                                  // skinit
    { FORM_BARE },                                                                                                  // stgi
    { FORM_BARE },                                                                                                  // vmload
    { FORM_BARE },                                                                                                  // vmrun
    { FORM_BARE },                                                                                                  // vmsave
    { FORM_RM },                                                                                                    // vmxon
    { FORM_RM },                                                                                                    // vmclear
    { FORM_RM },                                                                                                    // vmptrld
    { FORM_RM },                                                                                                    // vmptrst
    { FORM_BARE },                                                                                                  // vmxoff
    { FORM_BARE },                                                                                                  // vmlaunch
    { FORM_BARE },                                                                                                  // vmresume
    { FORM_SPECIAL },                                                                                               // vmread
    { FORM_RM },                                                                                                    // vmwrite
    { FORM_RM },                                                                                                    // invept
    { FORM_RM },                                                                                                    // invvpid
    { FORM_RM },                                                                                                    // phaddw
    { FORM_RM },                                                                                                    // phaddd
    { FORM_RM },                                                                                                    // phaddsw
    { FORM_RM },                                                                                                    // phsubw
    { FORM_RM },                                                                                                    // phsubd
    { FORM_RM },                                                                                                    // phsubsw
    { FORM_RM },                                                                                                    // pmaddubsw
    { FORM_RM },                                                                                                    // pmulhrsw
    { FORM_RM },                                                                                                    // pshufb
    { FORM_RM },                                                                                                    // psignb
    { FORM_RM },                                                                                                    // psignw
    { FORM_RM },                                                                                                    // psignd
    { FORM_RM },                                                                                                    // palignr
    { FORM_RM },                                                                                                    // pabsb
    { FORM_RM },                                                                                                    // pabsw
    { FORM_RM },                                                                                                    // pabsd
    { FORM_RM },                                                                                                    // blendpd
    { FORM_RM },                                                                                                    // blendps
    { FORM_RM },                                                                                                    // blendvpd
    { FORM_RM },                                                                                                    // blendvps
    { FORM_RM },                                                                                                    // dppd
    { FORM_RM },                                                                                                    // dpps
    { FORM_SPECIAL },                                                                                               // extractps
    { FORM_RM },                                                                                                    // insertps
    { FORM_RM },                                                                                                    // movntdqa
    { FORM_RM },                                                                                                    // mpsadbw
    { FORM_RM },                                                                                                    // packusdw
    { FORM_RM },                                                                                                    // pblendvb
    { FORM_RM },                                                                                                    // pblendw
    { FORM_RM },                                                                                                    // pcmpeqq
    { FORM_RM },                                                                                                    // pcmpgtq
    { FORM_SPECIAL },                                                                                               // pextrb
    { FORM_SPECIAL },                                                                                               // pextrd
    { FORM_SPECIAL },                                                                                               // pextrq
    { FORM_RM },                                                                                                    // phminposuw
    { FORM_SPECIAL },                                                                                               // pinsrb
    { FORM_SPECIAL },                                                                                               // pinsrd
    { FORM_SPECIAL },                                                                                               // pinsrq
    { FORM_RM },                                                                                                    // pmaxsb
    { FORM_RM },                                                                                                    // pmaxsd
    { FORM_RM },                                                                                                    // pmaxud
    { FORM_RM },                                                                                                    // pmaxuw
    { FORM_RM },                                                                                                    // pminsb
    { FORM_RM },                                                                                                    // pminsd
    { FORM_RM },                                                                                                    // pminud
    { FORM_RM },                                                                                                    // pminuw
    { FORM_RM },                                                                                                    // pmovsxbw
    { FORM_RM },                                                                                                    // pmovsxbd
    { FORM_RM },                                                                                                    // pmovsxbq
    { FORM_RM },                                                                                                    // pmovsxwd
    { FORM_RM },                                                                                                    // pmovsxwq
    { FORM_RM },                                                                                                    // pmovsxdq
    { FORM_RM },                                                                                                    // pmovzxbw
    { FORM_RM },                                                                                                    // pmovzxbd
    { FORM_RM },                                                                                                    // pmovzxbq
    { FORM_RM },                                                                                                    // pmovzxwd
    { FORM_RM },                                                                                                    // pmovzxwq
    { FORM_RM },                                                                                                    // pmovzxdq
    { FORM_RM },                                                                                                    // pmuldq
    { FORM_RM },                                                                                                    // pmulld
    { FORM_RM },                                                                                                    // ptest
    { FORM_RM },                                                                                                    // roundpd
    { FORM_RM },                                                                                                    // roundps
    { FORM_RM },                                                                                                    // roundsd
    { FORM_RM },                                                                                                    // roundss
    { FORM_RM },                                                                                                    // pcmpistri
    { FORM_RM },                                                                                                    // pcmpistrm
    { FORM_RM },                                                                                                    // pcmpestri
    { FORM_RM },                                                                                                    // pcmpestrm
    { FORM_SPECIAL },                                                                                               // seto
    { FORM_SPECIAL },                                                                                               // setno
    { FORM_SPECIAL },                                                                                               // setb
    { FORM_SPECIAL },                                                                                               // setae
    { FORM_SPECIAL },                                                                                               // sete
    { FORM_SPECIAL },                                                                                               // setne
    { FORM_SPECIAL },                                                                                               // setbe
    { FORM_SPECIAL },                                                                                               // seta
    { FORM_SPECIAL },                                                                                               // sets
    { FORM_SPECIAL },                                                                                               // setns
    { FORM_SPECIAL },                                                                                               // setp
    { FORM_SPECIAL },                                                                                               // setnp
    { FORM_SPECIAL },                                                                                               // setl
    { FORM_SPECIAL },                                                                                               // setge
    { FORM_SPECIAL },                                                                                               // setle
    { FORM_SPECIAL },                                                                                               // setg
    { FORM_BARE },                                                                                                  // sfence
    { FORM_RM },                                                                                                    // sgdt
    { FORM_SHIFT | FORM_WIDTH },                                                                                    // shl
    { FORM_SPECIAL },                                                                                               // shld
    { FORM_SHIFT | FORM_WIDTH },                                                                                    // shr
    { FORM_SPECIAL },                                                                                               // shrd
    { FORM_SPECIAL },                                                                                               // shufpd
    { FORM_SPECIAL },                                                                                               // shufps
    { FORM_RM },                                                                                                    // sidt
    { FORM_RM },                                                                                                    // sldt
    { FORM_BARE | FORM_WIDTH },                                                                                     // lods
    { FORM_BARE | FORM_WIDTH },                                                                                     // movs
    { FORM_RM },                                                                                                    // smsw
    { FORM_BARE | FORM_WIDTH },                                                                                     // outs
    { FORM_RM },                                                                                                    // sqrtpd
    { FORM_RM },                                                                                                    // sqrtps
    { FORM_RM },                                                                                                    // sqrtsd
    { FORM_RM },                                                                                                    // sqrtss
    { FORM_BARE },                                                                                                  // stc
    { FORM_BARE },                                                                                                  // std
    { FORM_BARE },                                                                                                  // sti
    { FORM_RM },                                                                                                    // stmxcsr
    { FORM_BARE | FORM_WIDTH },                                                                                     // stos
    { FORM_RM },                                                                                                    // str
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // sub
    { FORM_RM },                                                                                                    // subpd
    { FORM_RM },                                                                                                    // subps
    { FORM_RM },                                                                                                    // subsd
    { FORM_RM },                                                                                                    // subss
    { FORM_BARE },                                                                                                  // xlat
    { FORM_ACC_IMM | FORM_WIDTH, FORM_RM_IMM | FORM_WIDTH, FORM_RM | FORM_WIDTH },                                  // test
    { FORM_RM },                                                                                                    // ucomisd
    { FORM_RM },                                                                                                    // ucomiss
    { FORM_BARE },                                                                                                  // ud2
    { FORM_RM },                                                                                                    // unpckhpd
    { FORM_RM },                                                                                                    // unpckhps
    { FORM_RM },                                                                                                    // unpcklpd
    { FORM_RM },                                                                                                    // unpcklps
    { FORM_RM },                                                                                                    // verr
    { FORM_RM },                                                                                                    // verw
    { FORM_BARE },                                                                                                  // wait
    { FORM_BARE },                                                                                                  // wbinvd
    { FORM_BARE },                                                                                                  // wrmsr
    { FORM_BARE },                                                                                                  // _wrxmsr
    { FORM_SPECIAL },                                                                                               // xadd
    { FORM_SPECIAL, FORM_RM | FORM_WIDTH },                                                                         // xchg
    { FORM_BARE },                                                                                                  // xlat
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // xor
    { FORM_RM },                                                                                                    // xorpd
    { FORM_RM },                                                                                                    // xorps
    { FORM_SPECIAL },                                                                                               // cmppd
    { FORM_SPECIAL },                                                                                               // cmpps
    { FORM_SPECIAL },                                                                                               // cmpsd
    { FORM_SPECIAL },                                                                                               // cmpss
    { FORM_SEGMENT_MOV | FORM_DIRECTION, FORM_ACC_MOFFS | FORM_WIDTH, FORM_REG_IMM, FORM_RM_IMM | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // check
    { FORM_RM },                                                                                                    // extrq
    { FORM_SPECIAL },                                                                                               // extrq
    { FORM_RM },                                                                                                    // insertq
    { FORM_SPECIAL },                                                                                               // insertq
    { FORM_RM },                                                                                                    // lzcnt
    { FORM_RM },                                                                                                    // movntsd
    { FORM_RM },                                                                                                    // movntss
    { FORM_BARE },                                                                                                  // rdtscp
    { FORM_RM },                                                                                                    // xrstor
    { FORM_RM },                                                                                                    // xsave
    { FORM_RM },                                                                                                    // xsaveopt
    { FORM_RM },                                                                                                    // xrstor64
    { FORM_RM },                                                                                                    // xsave64
    { FORM_RM },                                                                                                    // xsaveopt64
    { FORM_BARE },                                                                                                  // xgetbv
    { FORM_BARE },                                                                                                  // xsetbv
    { FORM_RM },                                                                                                    // popcnt
    { FORM_RM | FORM_WIDTH },                                                                                       // crc32
    { FORM_RM },                                                                                                    // aesenc
    { FORM_RM },                                                                                                    // aesenclast
    { FORM_RM },                                                                                                    // aesdec
    { FORM_RM },                                                                                                    // aesdeclast
    { FORM_RM },                                                                                                    // aesimc
    { FORM_RM },                                                                                                    // aeskeygenassist
    { FORM_RM },                                                                                                    // pclmulqdq
    { FORM_RM },                                                                                                    // vaddpd
    { FORM_RM },                                                                                                    // vaddps
    { FORM_RM },                                                                                                    // vaddsd
    { FORM_RM },                                                                                                    // vaddss
    { FORM_RM },                                                                                                    // vaddsubpd
    { FORM_RM },                                                                                                    // vaddsubps
    { FORM_RM },                                                                                                    // vaesdec
    { FORM_RM },                                                                                                    // vaesdeclast
    { FORM_RM },                                                                                                    // vaesenc
    { FORM_RM },                                                                                                    // vaesenclast
    { FORM_RM },                                                                                                    // vaesimc
    { FORM_RM },                                                                                                    // vaeskeygenassist
    { FORM_RM },                                                                                                    // vandnpd
    { FORM_RM },                                                                                                    // vandnps
    { FORM_RM },                                                                                                    // vandpd
    { FORM_RM },                                                                                                    // vandps
    { FORM_RM },                                                                                                    // vblendpd
    { FORM_RM },                                                                                                    // vblendps
    { FORM_RM },                                                                                                    // vblendvpd
    { FORM_RM },                                                                                                    // vblendvps
    { FORM_RM },                                                                                                    // vbroadcastf128
    { FORM_RM },                                                                                                    // vbroadcastsd
    { FORM_RM },                                                                                                    // vbroadcastss
    { FORM_RM },                                                                                                    // vcmppd
    { FORM_RM },                                                                                                    // vcmpps
    { FORM_RM },                                                                                                    // vcmpsd
    { FORM_RM },                                                                                                    // vcmpss
    { FORM_RM },                                                                                                    // vcomisd
    { FORM_RM },                                                                                                    // vcomiss
    { FORM_RM },                                                                                                    // vcvtdq2pd
    { FORM_RM },                                                                                                    // vcvtdq2ps
    { FORM_RM },                                                                                                    // vcvtpd2dq
    { FORM_RM },                                                                                                    // vcvtpd2pi
    { FORM_RM },                                                                                                    // vcvtpd2ps
    { FORM_RM },                                                                                                    // vcvtpi2pd
    { FORM_RM },                                                                                                    // vcvtpi2ps
    { FORM_RM },                                                                                                    // vcvtps2dq
    { FORM_RM },                                                                                                    // vcvtps2pd
    { FORM_RM },                                                                                                    // vcvtps2pi
    { FORM_RM },                                                                                                    // vcvtsd2si
    { FORM_RM },                                                                                                    // vcvtsd2ss
    { FORM_RM },                                                                                                    // vcvtsi2sd
    { FORM_RM },                                                                                                    // vcvtsi2ss
    { FORM_RM },                                                                                                    // vcvtss2sd
    { FORM_RM },                                                                                                    // vcvtss2si
    { FORM_RM },                                                                                                    // vcvttpd2dq
    { FORM_RM },                                                                                                    // vcvttpd2pi
    { FORM_RM },                                                                                                    // vcvttps2dq
    { FORM_RM },                                                                                                    // vcvttps2pi
    { FORM_RM },                                                                                                    // vcvttsd2si
    { FORM_RM },                                                                                                    // vcvttss2si
    { FORM_RM },                                                                                                    // vdivpd
    { FORM_RM },                                                                                                    // vdivps
    { FORM_RM },                                                                                                    // vdivsd
    { FORM_RM },                                                                                                    // vdivss
    { FORM_RM },                                                                                                    // vdppd
    { FORM_RM },                                                                                                    // vdpps
    { FORM_SPECIAL },                                                                                               // vextractf128
    { FORM_SPECIAL },                                                                                               // vextractps
    { FORM_RM },                                                                                                    // vhaddpd
    { FORM_RM },                                                                                                    // vhaddps
    { FORM_RM },                                                                                                    // vhsubpd
    { FORM_RM },                                                                                                    // vhsubps
    { FORM_RM },                                                                                                    // vinsertf128
    { FORM_RM },                                                                                                    // vinsertps
    { FORM_RM },                                                                                                    // vlddqu
    { FORM_RM },                                                                                                    // vldmxcsr
    { FORM_RM },                                                                                                    // vmaskmovdqu
    { FORM_SPECIAL },                                                                                               // vmaskmovpd
    { FORM_RM },                                                                                                    // _vmovpdmem
    { FORM_SPECIAL },                                                                                               // vmaskmovps
    { FORM_RM },                                                                                                    // _vmovpsmem
    { FORM_RM },                                                                                                    // vmaxpd
    { FORM_RM },                                                                                                    // vmaxps
    { FORM_RM },                                                                                                    // vmaxsd
    { FORM_RM },                                                                                                    // vmaxss
    { FORM_RM },                                                                                                    // vminpd
    { FORM_RM },                                                                                                    // vminps
    { FORM_RM },                                                                                                    // vminsd
    { FORM_RM },                                                                                                    // vminss
    { FORM_SPECIAL },                                                                                               // vmovapd
    { FORM_SPECIAL },                                                                                               // vmovaps
    { FORM_SPECIAL },                                                                                               // vmovd
    { FORM_RM },                                                                                                    // vmovddup
    { FORM_SPECIAL },                                                                                               // vmovdqa
    { FORM_SPECIAL },                                                                                               // vmovdqu
    { FORM_RM },                                                                                                    // vmovhlps
    { FORM_SPECIAL },                                                                                               // vmovhpd
    { FORM_RM },                                                                                                    // vmovhpd
    { FORM_SPECIAL },                                                                                               // vmovhps
    { FORM_RM },                                                                                                    // vmovhps
    { FORM_RM },                                                                                                    // vmovlhps
    { FORM_SPECIAL },                                                                                               // vmovlpd
    { FORM_RM },                                                                                                    // vmovlpd
    { FORM_SPECIAL },                                                                                               // vmovlps
    { FORM_RM },                                                                                                    // vmovlps
    { FORM_RM },                                                                                                    // vmovmskpd
    { FORM_RM },                                                                                                    // vmovmskps
    { FORM_RM },                                                                                                    // vmovntdq
    { FORM_RM },                                                                                                    // vmovntdqa
    { FORM_RM },                                                                                                    // vmovntpd
    { FORM_RM },                                                                                                    // vmovntps
    { FORM_SPECIAL },                                                                                               // vmovq
    { FORM_RM },                                                                                                    // vmovq
    { FORM_SPECIAL },                                                                                               // vmovsd
    { FORM_RM },                                                                                                    // vmovsd
    { FORM_RM },                                                                                                    // vmovshdup
    { FORM_RM },                                                                                                    // vmovsldup
    { FORM_SPECIAL },                                                                                               // vmovss
    { FORM_RM },                                                                                                    // vmovss
    { FORM_SPECIAL },                                                                                               // vmovupd
    { FORM_SPECIAL },                                                                                               // vmovups
    { FORM_RM },                                                                                                    // vmpsadbw
    { FORM_RM },                                                                                                    // vmulpd
    { FORM_RM },                                                                                                    // vmulps
    { FORM_RM },                                                                                                    // vmulsd
    { FORM_RM },                                                                                                    // vmulss
    { FORM_RM },                                                                                                    // vorpd
    { FORM_RM },                                                                                                    // vorps
    { FORM_RM },                                                                                                    // vpabsb
    { FORM_RM },                                                                                                    // vpabsd
    { FORM_RM },                                                                                                    // vpabsw
    { FORM_RM },                                                                                                    // vpackssdw
    { FORM_RM },                                                                                                    // vpacksswb
    { FORM_RM },                                                                                                    // vpackusdw
    { FORM_RM },                                                                                                    // vpackuswb
    { FORM_RM },                                                                                                    // vpaddb
    { FORM_RM },                                                                                                    // vpaddd
    { FORM_RM },                                                                                                    // vpaddq
    { FORM_RM },                                                                                                    // vpaddsb
    { FORM_RM },                                                                                                    // vpaddsw
    { FORM_RM },                                                                                                    // vpaddusb
    { FORM_RM },                                                                                                    // vpaddusw
    { FORM_RM },                                                                                                    // vpaddw
    { FORM_RM },                                                                                                    // vpalignr
    { FORM_RM },                                                                                                    // vpand
    { FORM_RM },                                                                                                    // vpandn
    { FORM_RM },                                                                                                    // vpavgb
    { FORM_RM },                                                                                                    // vpavgw
    { FORM_RM },                                                                                                    // vpblendvb
    { FORM_RM },                                                                                                    // vpblendw
    { FORM_RM },                                                                                                    // vpclmulqdq
    { FORM_RM },                                                                                                    // vpcmpeqb
    { FORM_RM },                                                                                                    // vpcmpeqd
    { FORM_RM },                                                                                                    // vpcmpeqq
    { FORM_RM },                                                                                                    // vpcmpeqw
    { FORM_RM },                                                                                                    // vpcmpestri
    { FORM_RM },                                                                                                    // vpcmpestrm
    { FORM_RM },                                                                                                    // vpcmpgtb
    { FORM_RM },                                                                                                    // vpcmpgtd
    { FORM_RM },                                                                                                    // vpcmpgtq
    { FORM_RM },                                                                                                    // vpcmpgtw
    { FORM_RM },                                                                                                    // vpcmpistri
    { FORM_RM },                                                                                                    // vpcmpistrm
    { FORM_RM },                                                                                                    // vperm2f128
    { FORM_RM },                                                                                                    // vpermilpd
    { FORM_RM },                                                                                                    // vpermilpd
    { FORM_RM },                                                                                                    // vpermilps
    { FORM_RM },                                                                                                    // vpermilps
    { FORM_SPECIAL },                                                                                               // vpextrb
    { FORM_SPECIAL },                                                                                               // vpextrd
    { FORM_SPECIAL },                                                                                               // vpextrq
    { FORM_RM },                                                                                                    // vpextrw
    { FORM_SPECIAL },                                                                                               // vpextrw
    { FORM_RM },                                                                                                    // vphaddd
    { FORM_RM },                                                                                                    // vphaddsw
    { FORM_RM },                                                                                                    // vphaddw
    { FORM_RM },                                                                                                    // vphminposuw
    { FORM_RM },                                                                                                    // vphsubd
    { FORM_RM },                                                                                                    // vphsubsw
    { FORM_RM },                                                                                                    // vphsubw
    { FORM_SPECIAL },                                                                                               // vpinsrb
    { FORM_SPECIAL },                                                                                               // vpinsrd
    { FORM_SPECIAL },                                                                                               // vpinsrq
    { FORM_SPECIAL },                                                                                               // vpinsrw
    { FORM_RM },                                                                                                    // vpmaddubsw
    { FORM_RM },                                                                                                    // vpmaddwd
    { FORM_RM },                                                                                                    // vpmaxsb
    { FORM_RM },                                                                                                    // vpmaxsd
    { FORM_RM },                                                                                                    // vpmaxsw
    { FORM_RM },                                                                                                    // vpmaxub
    { FORM_RM },                                                                                                    // vpmaxud
    { FORM_RM },                                                                                                    // vpmaxuw
    { FORM_RM },                                                                                                    // vpminsb
    { FORM_RM },                                                                                                    // vpminsd
    { FORM_RM },                                                                                                    // vpminsw
    { FORM_RM },                                                                                                    // vpminub
    { FORM_RM },                                                                                                    // vpminud
    { FORM_RM },                                                                                                    // vpminuw
    { FORM_RM },                                                                                                    // vpmovmskb
    { FORM_RM },                                                                                                    // vpmovsxbd
    { FORM_RM },                                                                                                    // vpmovsxbq
    { FORM_RM },                                                                                                    // vpmovsxbw
    { FORM_RM },                                                                                                    // vpmovsxdq
    { FORM_RM },                                                                                                    // vpmovsxwd
    { FORM_RM },                                                                                                    // vpmovsxwq
    { FORM_RM },                                                                                                    // vpmovzxbd
    { FORM_RM },                                                                                                    // vpmovzxbq
    { FORM_RM },                                                                                                    // vpmovzxbw
    { FORM_RM },                                                                                                    // vpmovzxdq
    { FORM_RM },                                                                                                    // vpmovzxwd
    { FORM_RM },                                                                                                    // vpmovzxwq
    { FORM_RM },                                                                                                    // vpmuldq
    { FORM_RM },                                                                                                    // vpmulhrsw
    { FORM_RM },                                                                                                    // vpmulhrw
    { FORM_RM },                                                                                                    // vpmulhuw
    { FORM_RM },                                                                                                    // vpmulhw
    { FORM_RM },                                                                                                    // vpmulld
    { FORM_RM },                                                                                                    // vpmullw
    { FORM_RM },                                                                                                    // vpmuludq
    { FORM_RM },                                                                                                    // vpor
    { FORM_RM },                                                                                                    // vpsadbw
    { FORM_RM },                                                                                                    // vpshufb
    { FORM_RM },                                                                                                    // vpshufd
    { FORM_RM },                                                                                                    // vpshufhw
    { FORM_RM },                                                                                                    // vpshuflw
    { FORM_RM },                                                                                                    // vpsignb
    { FORM_RM },                                                                                                    // vpsignd
    { FORM_RM },                                                                                                    // vpsignw
    { FORM_SSE_SHIFT },                                                                                             // vpslld
    { FORM_SSE_SHIFT },                                                                                             // vpslldq
    { FORM_SSE_SHIFT },                                                                                             // vpsllq
    { FORM_SSE_SHIFT },                                                                                             // vpsllw
    { FORM_SSE_SHIFT },                                                                                             // vpsrad
    { FORM_SSE_SHIFT },                                                                                             // vpsraw
    { FORM_SSE_SHIFT },                                                                                             // vpsrld
    { FORM_SSE_SHIFT },                                                                                             // vpsrldq
    { FORM_SSE_SHIFT },                                                                                             // vpsrlq
    { FORM_SSE_SHIFT },                                                                                             // vpsrlw
    { FORM_RM },                                                                                                    // vpsubb
    { FORM_RM },                                                                                                    // vpsubd
    { FORM_RM },                                                                                                    // vpsubq
    { FORM_RM },                                                                                                    // vpsubsb
    { FORM_RM },                                                                                                    // vpsubsw
    { FORM_RM },                                                                                                    // vpsubusb
    { FORM_RM },                                                                                                    // vpsubusw
    { FORM_RM },                                                                                                    // vpsubw
    { FORM_RM },                                                                                                    // vptest
    { FORM_RM },                                                                                                    // vpunpckhbw
    { FORM_RM },                                                                                                    // vpunpckhdq
    { FORM_RM },                                                                                                    // vpunpckhqdq
    { FORM_RM },                                                                                                    // vpunpckhwd
    { FORM_RM },                                                                                                    // vpunpcklbw
    { FORM_RM },                                                                                                    // vpunpckldq
    { FORM_RM },                                                                                                    // vpunpcklqdq
    { FORM_RM },                                                                                                    // vpunpcklwd
    { FORM_RM },                                                                                                    // vpxor
    { FORM_RM },                                                                                                    // vrcpps
    { FORM_RM },                                                                                                    // vrcpss
    { FORM_RM },                                                                                                    // vroundpd
    { FORM_RM },                                                                                                    // vroundps
    { FORM_RM },                                                                                                    // vroundsd
    { FORM_RM },                                                                                                    // vroundss
    { FORM_RM },                                                                                                    // vrsqrtps
    { FORM_RM },                                                                                                    // vrsqrtss
    { FORM_SPECIAL },                                                                                               // vshufpd
    { FORM_SPECIAL },                                                                                               // vshufps
    { FORM_RM },                                                                                                    // vsqrtpd
    { FORM_RM },                                                                                                    // vsqrtps
    { FORM_RM },                                                                                                    // vsqrtsd
    { FORM_RM },                                                                                                    // vsqrtss
    { FORM_RM },                                                                                                    // vstmxcsr
    { FORM_RM },                                                                                                    // vsubpd
    { FORM_RM },                                                                                                    // vsubps
    { FORM_RM },                                                                                                    // vsubsd
    { FORM_RM },                                                                                                    // vsubss
    { FORM_RM },                                                                                                    // vtestpd
    { FORM_RM },                                                                                                    // vtestps
    { FORM_RM },                                                                                                    // vucomisd
    { FORM_RM },                                                                                                    // vucomiss
    { FORM_RM },                                                                                                    // vunpckhpd
    { FORM_RM },                                                                                                    // vunpckhps
    { FORM_RM },                                                                                                    // vunpcklpd
    { FORM_RM },                                                                                                    // vunpcklps
    { FORM_RM },                                                                                                    // vxorpd
    { FORM_RM },                                                                                                    // vxorps
    { FORM_BARE },                                                                                                  // vzeroall
    { FORM_BARE },                                                                                                  // vzeroupper
    { FORM_SSE_COMPARE },                                                                                           // vcmpeqpd
    { FORM_SSE_COMPARE },                                                                                           // vcmpeqps
    { FORM_SSE_COMPARE },                                                                                           // vcmpeqsd
    { FORM_SSE_COMPARE },                                                                                           // vcmpeqss
    { FORM_SSE_COMPARE },                                                                                           // vcmplepd
    { FORM_SSE_COMPARE },                                                                                           // vcmpleps
    { FORM_SSE_COMPARE },                                                                                           // vcmplesd
    { FORM_SSE_COMPARE },                                                                                           // vcmpless
    { FORM_SSE_COMPARE },                                                                                           // vcmpltpd
    { FORM_SSE_COMPARE },                                                                                           // vcmpltps
    { FORM_SSE_COMPARE },                                                                                           // vcmpltsd
    { FORM_SSE_COMPARE },                                                                                           // vcmpltss
    { FORM_SSE_COMPARE },                                                                                           // vcmpneqpd
    { FORM_SSE_COMPARE },                                                                                           // vcmpneqps
    { FORM_SSE_COMPARE },                                                                                           // vcmpneqsd
    { FORM_SSE_COMPARE },                                                                                           // vcmpneqss
    { FORM_SSE_COMPARE },                                                                                           // vcmpnlepd
    { FORM_SSE_COMPARE },                                                                                           // vcmpnleps
    { FORM_SSE_COMPARE },                                                                                           // vcmpnlesd
    { FORM_SSE_COMPARE },                                                                                           // vcmpnless
    { FORM_SSE_COMPARE },                                                                                           // vcmpnltpd
    { FORM_SSE_COMPARE },                                                                                           // vcmpnltps
    { FORM_SSE_COMPARE },                                                                                           // vcmpnltsd
    { FORM_SSE_COMPARE },                                                                                           // vcmpnltss
    { FORM_SSE_COMPARE },                                                                                           // vcmpordpd
    { FORM_SSE_COMPARE },                                                                                           // vcmpordps
    { FORM_SSE_COMPARE },                                                                                           // vcmpordsd
    { FORM_SSE_COMPARE },                                                                                           // vcmpordss
    { FORM_SSE_COMPARE },                                                                                           // vcmpunordpd
    { FORM_SSE_COMPARE },                                                                                           // vcmpunordps
    { FORM_SSE_COMPARE },                                                                                           // vcmpunordsd
    { FORM_SSE_COMPARE },                                                                                           // vcmpunordss
    { FORM_RM },                                                                                                    // vpcmpeqb
    { FORM_RM },                                                                                                    // vpcmpeqd
    { FORM_RM },                                                                                                    // vpcmpeqw
    { FORM_RM },                                                                                                    // vpcmpeqq
    { FORM_RM },                                                                                                    // vpcmpgtb
    { FORM_RM },                                                                                                    // vpcmpgtd
    { FORM_RM },                                                                                                    // vpcmpgtw
    { FORM_RM },                                                                                                    // vpcmpgtq
    { FORM_RM },                                                                                                    // _vcvtsd2ss2
    { FORM_RM },                                                                                                    // _vcvtsi2sd2
    { FORM_RM },                                                                                                    // _vcvtsi2ss2
    { FORM_RM },                                                                                                    // _vcvtss2sd2
    { FORM_RM },                                                                                                    // _vrcpss2
    { FORM_RM },                                                                                                    // _vrsqrtss2
    { FORM_RM },                                                                                                    // _vsqrtsd
    { FORM_RM },                                                                                                    // _vsqrtss
    { FORM_RM },                                                                                                    // vpermil2pd
    { FORM_RM },                                                                                                    // vpermil2ps
    { FORM_RM },                                                                                                    // vfmaddps
    { FORM_RM },                                                                                                    // vfmaddpd
    { FORM_RM },                                                                                                    // vfmaddss
    { FORM_RM },                                                                                                    // vfmaddsd
    { FORM_RM },                                                                                                    // vfmaddsubps
    { FORM_RM },                                                                                                    // vfmaddsubpd
    { FORM_RM },                                                                                                    // vfmsubaddps
    { FORM_RM },                                                                                                    // vfmsubaddpd
    { FORM_RM },                                                                                                    // vfmsubps
    { FORM_RM },                                                                                                    // vfmsubpd
    { FORM_RM },                                                                                                    // vfmsubss
    { FORM_RM },                                                                                                    // vfmsubsd
    { FORM_RM },                                                                                                    // vfnmaddps
    { FORM_RM },                                                                                                    // vfnmaddpd
    { FORM_RM },                                                                                                    // vfnmaddss
    { FORM_RM },                                                                                                    // vfnmaddsd
    { FORM_RM },                                                                                                    // vfnmsubps
    { FORM_RM },                                                                                                    // vfnmsubpd
    { FORM_RM },                                                                                                    // vfnmsubss
    { FORM_RM },                                                                                                    // vfnmsubsd
    { FORM_RM },                                                                                                    // vpcomb
    { FORM_RM },                                                                                                    // vpcomw
    { FORM_RM },                                                                                                    // vpcomd
    { FORM_RM },                                                                                                    // vpcomq
    { FORM_RM },                                                                                                    // vpcomub
    { FORM_RM },                                                                                                    // vpcomuw
    { FORM_RM },                                                                                                    // vpcomud
    { FORM_RM },                                                                                                    // vpcomuq
    { FORM_RM },                                                                                                    // vpcmov
    { FORM_RM },                                                                                                    // vpperm
    { FORM_RM },                                                                                                    // vpmacssww
    { FORM_RM },                                                                                                    // vpmacsww
    { FORM_RM },                                                                                                    // vpmacsswd
    { FORM_RM },                                                                                                    // vpmacswd
    { FORM_RM },                                                                                                    // vpmacssdd
    { FORM_RM },                                                                                                    // vpmacsdd
    { FORM_RM },                                                                                                    // vpmacssdql
    { FORM_RM },                                                                                                    // vpmacsdql
    { FORM_RM },                                                                                                    // vpmacssdqh
    { FORM_RM },                                                                                                    // vpmacsdqh
    { FORM_RM },                                                                                                    // vpmadcsswd
    { FORM_RM },                                                                                                    // vpmadcswd
    { FORM_RM },                                                                                                    // vprotb
    { FORM_RM },                                                                                                    // vprotw
    { FORM_RM },                                                                                                    // vprotd
    { FORM_RM },                                                                                                    // vprotq
    { FORM_RM },                                                                                                    // vprotb
    { FORM_RM },                                                                                                    // vprotw
    { FORM_RM },                                                                                                    // vprotd
    { FORM_RM },                                                                                                    // vprotq
    { FORM_RM },                                                                                                    // vpshlb
    { FORM_RM },                                                                                                    // vpshlw
    { FORM_RM },                                                                                                    // vpshld
    { FORM_RM },                                                                                                    // vpshlq
    { FORM_RM },                                                                                                    // vpshab
    { FORM_RM },                                                                                                    // vpshaw
    { FORM_RM },                                                                                                    // vpshad
    { FORM_RM },                                                                                                    // vpshaq
    { FORM_RM },                                                                                                    // vfrczps
    { FORM_RM },                                                                                                    // vfrczpd
    { FORM_RM },                                                                                                    // vfrczss
    { FORM_RM },                                                                                                    // vfrczsd
    { FORM_RM },                                                                                                    // vphaddbw
    { FORM_RM },                                                                                                    // vphaddbd
    { FORM_RM },                                                                                                    // vphaddbq
    { FORM_RM },                                                                                                    // vphaddwd
    { FORM_RM },                                                                                                    // vphaddwq
    { FORM_RM },                                                                                                    // vphadddq
    { FORM_RM },                                                                                                    // vphaddubw
    { FORM_RM },                                                                                                    // vphaddubd
    { FORM_RM },                                                                                                    // vphaddubq
    { FORM_RM },                                                                                                    // vphadduwd
    { FORM_RM },                                                                                                    // vphadduwq
    { FORM_RM },                                                                                                    // vphaddudq
    { FORM_RM },                                                                                                    // vphsubbw
    { FORM_RM },                                                                                                    // vphsubwd
    { FORM_RM },                                                                                                    // vphsubdq
    { FORM_RM },                                                                                                    // llwpcb
    { FORM_RM },                                                                                                    // slwpcb
    { FORM_SPECIAL },                                                                                               // lwpval
    { FORM_SPECIAL },                                                                                               // lwpins
    { FORM_RM },                                                                                                    // rdfsbase
    { FORM_RM },                                                                                                    // rdgsbase
    { FORM_RM },                                                                                                    // rdrand
    { FORM_RM },                                                                                                    // wrfsbase
    { FORM_RM },                                                                                                    // wrgsbase
    { FORM_RM },                                                                                                    // vcvtph2ps
    { FORM_SPECIAL },                                                                                               // vcvtps2ph
    { FORM_RM },                                                                                                    // bextr
    { FORM_RM },                                                                                                    // andn
    { FORM_RM },                                                                                                    // tzcnt
    { FORM_RM },                                                                                                    // blsr
    { FORM_RM },                                                                                                    // blsmsk
    { FORM_RM },                                                                                                    // blsi
    { FORM_RM },                                                                                                    // bextr
    { FORM_RM },                                                                                                    // blcfill
    { FORM_RM },                                                                                                    // blsfill
    { FORM_RM },                                                                                                    // blcs
    { FORM_RM },                                                                                                    // tzmsk
    { FORM_RM },                                                                                                    // blcic
    { FORM_RM },                                                                                                    // blsic
    { FORM_RM },                                                                                                    // t1mskc
    { FORM_RM },                                                                                                    // blcmsk
    { FORM_RM },                                                                                                    // blci
    { FORM_RM },                                                                                                    // vfmadd132pd
    { FORM_RM },                                                                                                    // vfmadd213pd
    { FORM_RM },                                                                                                    // vfmadd231pd
    { FORM_RM },                                                                                                    // vfmaddsub132pd
    { FORM_RM },                                                                                                    // vfmaddsub213pd
    { FORM_RM },                                                                                                    // vfmaddsub231pd
    { FORM_RM },                                                                                                    // vfmsub132pd
    { FORM_RM },                                                                                                    // vfmsub213pd
    { FORM_RM },                                                                                                    // vfmsub231pd
    { FORM_RM },                                                                                                    // vfmsubadd132pd
    { FORM_RM },                                                                                                    // vfmsubadd213pd
    { FORM_RM },                                                                                                    // vfmsubadd231pd
    { FORM_RM },                                                                                                    // vfnmadd132pd
    { FORM_RM },                                                                                                    // vfnmadd213pd
    { FORM_RM },                                                                                                    // vfnmadd231pd
    { FORM_RM },                                                                                                    // vfnmsub132pd
    { FORM_RM },                                                                                                    // vfnmsub213pd
    { FORM_RM },                                                                                                    // vfnmsub231pd
    { FORM_RM },                                                                                                    // vfmadd132ps
    { FORM_RM },                                                                                                    // vfmadd213ps
    { FORM_RM },                                                                                                    // vfmadd231ps
    { FORM_RM },                                                                                                    // vfmaddsub132ps
    { FORM_RM },                                                                                                    // vfmaddsub213ps
    { FORM_RM },                                                                                                    // vfmaddsub231ps
    { FORM_RM },                                                                                                    // vfmsub132ps
    { FORM_RM },                                                                                                    // vfmsub213ps
    { FORM_RM },                                                                                                    // vfmsub231ps
    { FORM_RM },                                                                                                    // vfmsubadd132ps
    { FORM_RM },                                                                                                    // vfmsubadd213ps
    { FORM_RM },                                                                                                    // vfmsubadd231ps
    { FORM_RM },                                                                                                    // vfnmadd132ps
    { FORM_RM },                                                                                                    // vfnmadd213ps
    { FORM_RM },                                                                                                    // vfnmadd231ps
    { FORM_RM },                                                                                                    // vfnmsub132ps
    { FORM_RM },                                                                                                    // vfnmsub213ps
    { FORM_RM },                                                                                                    // vfnmsub231ps
    { FORM_RM },                                                                                                    // vfmadd132sd
    { FORM_RM },                                                                                                    // vfmadd213sd
    { FORM_RM },                                                                                                    // vfmadd231sd
    { FORM_RM },                                                                                                    // vfmsub132sd
    { FORM_RM },                                                                                                    // vfmsub213sd
    { FORM_RM },                                                                                                    // vfmsub231sd
    { FORM_RM },                                                                                                    // vfnmadd132sd
    { FORM_RM },                                                                                                    // vfnmadd213sd
    { FORM_RM },                                                                                                    // vfnmadd231sd
    { FORM_RM },                                                                                                    // vfnmsub132sd
    { FORM_RM },                                                                                                    // vfnmsub213sd
    { FORM_RM },                                                                                                    // vfnmsub231sd
    { FORM_RM },                                                                                                    // vfmadd132ss
    { FORM_RM },                                                                                                    // vfmadd213ss
    { FORM_RM },                                                                                                    // vfmadd231ss
    { FORM_RM },                                                                                                    // vfmsub132ss
    { FORM_RM },                                                                                                    // vfmsub213ss
    { FORM_RM },                                                                                                    // vfmsub231ss
    { FORM_RM },                                                                                                    // vfnmadd132ss
    { FORM_RM },                                                                                                    // vfnmadd213ss
    { FORM_RM },                                                                                                    // vfnmadd231ss
    { FORM_RM },                                                                                                    // vfnmsub132ss
    { FORM_RM },                                                                                                    // vfnmsub213ss
    { FORM_RM },                                                                                                    // vfnmsub231ss
    { FORM_RM },                                                                                                    // vextracti128
    { FORM_RM },                                                                                                    // vinserti128
    { FORM_RM },                                                                                                    // vpblendd
    { FORM_RM },                                                                                                    // vpbroadcastb
    { FORM_RM },                                                                                                    // vpbroadcastw
    { FORM_RM },                                                                                                    // vpbroadcastd
    { FORM_RM },                                                                                                    // vpbroadcastq
    { FORM_RM },                                                                                                    // vbroadcasti128
    { FORM_RM },                                                                                                    // vpermd
    { FORM_RM },                                                                                                    // vpermq
    { FORM_RM },                                                                                                    // vpermpd
    { FORM_RM },                                                                                                    // vpermps
    { FORM_RM },                                                                                                    // vperm2i128
    { FORM_RM },                                                                                                    // vpmaskmovd
    { FORM_RM },                                                                                                    // vpmaskmovq
    { FORM_RM },                                                                                                    // vpmaskmovd
    { FORM_RM },                                                                                                    // vpmaskmovq
    { FORM_RM },                                                                                                    // vpsllvd
    { FORM_RM },                                                                                                    // vpsllvq
    { FORM_RM },                                                                                                    // vpsravd
    { FORM_RM },                                                                                                    // vpsrlvd
    { FORM_RM },                                                                                                    // vpsrlvq
    { FORM_RM },                                                                                                    // vgatherdpd
    { FORM_RM },                                                                                                    // vgatherdps
    { FORM_RM },                                                                                                    // vgatherqpd
    { FORM_RM },                                                                                                    // vgatherqps
    { FORM_RM },                                                                                                    // vpgatherdd
    { FORM_RM },                                                                                                    // vpgatherdq
    { FORM_RM },                                                                                                    // vpgatherqd
    { FORM_RM },                                                                                                    // vpgatherqq
    { FORM_RM },                                                                                                    // bzhi
    { FORM_RM },                                                                                                    // mulx
    { FORM_RM },                                                                                                    // pdep
    { FORM_RM },                                                                                                    // pext
    { FORM_RM },                                                                                                    // rorx
    { FORM_RM },                                                                                                    // sarx
    { FORM_RM },                                                                                                    // shlx
    { FORM_RM },                                                                                                    // shrx
    { FORM_RM },                                                                                                    // invpcid
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // xacquire lock add
    { FORM_SPECIAL },                                                                                               // xacquire lock cmpxchg
    { FORM_SPECIAL },                                                                                               // xacquire lock xadd
    { FORM_ACC_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM_IMM | FORM_SIGNED | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH }, // xrelease lock add
    { FORM_SPECIAL },                                                                                               // xrelease lock cmpxchg
    { FORM_SPECIAL },                                                                                               // xrelease lock xadd
    { FORM_ACC_MOFFS | FORM_WIDTH, FORM_RM_IMM | FORM_WIDTH, FORM_RM | FORM_DIRECTION | FORM_WIDTH },               // xrelease mov
    { FORM_SPECIAL },                                                                                               // xbegin $+6
    { FORM_SPECIAL },                                                                                               // xbegin
    { FORM_SPECIAL },                                                                                               // xabort
    { FORM_SPECIAL },                                                                                               // xend
    { FORM_SPECIAL },                                                                                               // xtest
    { 0 },                                                                                                          // _last
};
