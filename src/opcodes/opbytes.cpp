// Opcode_opbyte: the opcode byte for each way to encode a machine instruction (Opcode_form).
#include "opcodes.h"

struct OPBYTE_TEMPLATE { unsigned char byte[6]; };
extern const OPBYTE_TEMPLATE Opcode_opbyte[OPCODE_COUNT];

// @ 0x10010810 data
const OPBYTE_TEMPLATE Opcode_opbyte[OPCODE_COUNT] = {
    { 0 },                            // _first
    { 0 },                            // _emit
    { 0x14, 0x80, 0x10 },             // adc
    { 0x04, 0x80 },                   // add
    { 0x58 },                         // addpd
    { 0x58 },                         // addps
    { 0x58 },                         // addsd
    { 0x58 },                         // addss
    { 0xd0 },                         // addsubpd
    { 0xd0 },                         // addsubps
    { 0x24, 0x80, 0x20 },             // and
    { 0x55 },                         // andnpd
    { 0x55 },                         // andnps
    { 0x54 },                         // andpd
    { 0x54 },                         // andps
    { 0xbc },                         // bsf
    { 0xbd },                         // bsr
    { 0xc8 },                         // bswap
    { 0xba, 0xa3 },                   // bt
    { 0xba, 0xbb },                   // btc
    { 0xba, 0xb3 },                   // btr
    { 0xba, 0xab },                   // bts
    { 0xba, 0xb3 },                   // lock_btr
    { 0xba, 0xab },                   // lock_bts
    { 0xe8, 0x9a, 0xff },             // call
    { 0x66 },                         // cbw
    { 0x99 },                         // cdq
    { 0x98 },                         // cdqe
    { 0xf8 },                         // clc
    { 0xfc },                         // cld
    { 0xae },                         // clflush
    { 0xfa },                         // cli
    { 0x06 },                         // clts
    { 0xf5 },                         // cmc
    { 0x40 },                         // cmovo
    { 0x41 },                         // cmovno
    { 0x42 },                         // cmovb
    { 0x43 },                         // cmovae
    { 0x44 },                         // cmove
    { 0x45 },                         // cmovne
    { 0x46 },                         // cmovbe
    { 0x47 },                         // cmova
    { 0x48 },                         // cmovs
    { 0x49 },                         // cmovns
    { 0x4a },                         // cmovp
    { 0x4b },                         // cmovnp
    { 0x4c },                         // cmovl
    { 0x4d },                         // cmovge
    { 0x4e },                         // cmovle
    { 0x4f },                         // cmovg
    { 0x3c, 0x80, 0x38 },             // cmp
    { 0xc2 },                         // cmpeqpd
    { 0xc2 },                         // cmpeqps
    { 0xc2 },                         // cmpeqsd
    { 0xc2 },                         // cmpeqss
    { 0xc2 },                         // cmplepd
    { 0xc2, 0x02 },                   // cmpleps
    { 0xc2 },                         // cmplesd
    { 0xc2, 0x02 },                   // cmpless
    { 0xc2 },                         // cmpltpd
    { 0xc2, 0x01 },                   // cmpltps
    { 0xc2 },                         // cmpltsd
    { 0xc2, 0x01 },                   // cmpltss
    { 0xc2 },                         // cmpneqpd
    { 0xc2, 0x04 },                   // cmpneqps
    { 0xc2 },                         // cmpneqsd
    { 0xc2, 0x04 },                   // cmpneqss
    { 0xc2 },                         // cmpnlepd
    { 0xc2, 0x06 },                   // cmpnleps
    { 0xc2 },                         // cmpnlesd
    { 0xc2, 0x06 },                   // cmpnless
    { 0xc2 },                         // cmpnltpd
    { 0xc2, 0x05 },                   // cmpnltps
    { 0xc2 },                         // cmpnltsd
    { 0xc2, 0x05 },                   // cmpnltss
    { 0xc2 },                         // cmpordpd
    { 0xc2, 0x07 },                   // cmpordps
    { 0xc2 },                         // cmpordsd
    { 0xc2, 0x07 },                   // cmpordss
    { 0xa6 },                         // cmps
    { 0xc2 },                         // cmpunordpd
    { 0xc2, 0x03 },                   // cmpunordps
    { 0xc2 },                         // cmpunordsd
    { 0xc2, 0x03 },                   // cmpunordss
    { 0xb0 },                         // cmpxchg
    { 0xc7 },                         // cmpxchg8b
    { 0xc7 },                         // cmpxchg16b
    { 0x2f },                         // comisd
    { 0x2f },                         // comiss
    { 0xa2 },                         // cpuid
    { 0xe6 },                         // cvtdq2pd
    { 0x5b },                         // cvtdq2ps
    { 0xe6 },                         // cvtpd2dq
    { 0x2d },                         // cvtpd2pi
    { 0x5a },                         // cvtpd2ps
    { 0x2a },                         // cvtpi2pd
    { 0x2a },                         // cvtpi2ps
    { 0x5b },                         // cvtps2dq
    { 0x5a },                         // cvtps2pd
    { 0x2d },                         // cvtps2pi
    { 0x2d },                         // cvtsd2si
    { 0x5a },                         // cvtsd2ss
    { 0x2a },                         // cvtsi2sd
    { 0x2a },                         // cvtsi2ss
    { 0x5a },                         // cvtss2sd
    { 0x2d },                         // cvtss2si
    { 0xe6 },                         // cvttpd2dq
    { 0x2c },                         // cvttpd2pi
    { 0x5b },                         // cvttps2dq
    { 0x2c },                         // cvttps2pi
    { 0x2c },                         // cvttsd2si
    { 0x2c },                         // cvttss2si
    { 0x66 },                         // cwd
    { 0x98 },                         // cwde
    { 0x27 },                         // daa
    { 0x2f },                         // das
    { 0 },                            // _data
    { 0xfe },                         // dec
    { 0xf6 },                         // div
    { 0x5e },                         // divpd
    { 0x5e },                         // divps
    { 0x5e },                         // divsd
    { 0x5e },                         // divss
    { 0 },                            // _eaddGCref
    { 0x9b },                         // _efwait
    { 0x77 },                         // emms
    { 0x8c, 0xa0, 0xb0, 0xc6, 0x88 }, // _emov
    { 0xc8 },                         // enter
    { 0x07, 0, 0x58, 0x8f },          // _epop
    { 0x06, 0x68, 0x50, 0xff },       // _epush
    { 0 },                            // _eret
    { 0 },                            // esc
    { 0xd9 },                         // f2xm1
    { 0xd9 },                         // fabs
    { 0xd8 },                         // fadd
    { 0xda },                         // faddp
    { 0xdf },                         // fbld
    { 0xdf },                         // fbstp
    { 0xd9 },                         // fchs
    { 0xdb },                         // fclex
    { 0xda },                         // fcmovb
    { 0xda, 0x02 },                   // fcmovbe
    { 0xda, 0x01 },                   // fcmove
    { 0xdb },                         // fcmovb
    { 0xdb, 0x02 },                   // fcmovnbe
    { 0xdb, 0x01 },                   // fcmovne
    { 0xdb, 0x03 },                   // fcmovnu
    { 0xda, 0x03 },                   // fcmovu
    { 0xd8, 0x02 },                   // fcom
    { 0xdb, 0x06 },                   // fcomi
    { 0xdf, 0x06 },                   // fcomip
    { 0xd8, 0x03 },                   // fcomp
    { 0xde },                         // fcompp
    { 0xd9 },                         // fcos
    { 0xd9 },                         // fdecstp
    { 0xdb },                         // fdisi
    { 0xd8, 0x07 },                   // fdiv
    { 0xde, 0x07 },                   // fdivp
    { 0xd8, 0x06 },                   // fdivr
    { 0xde, 0x06 },                   // fdivrp
    { 0x0e },                         // femms
    { 0xdb },                         // feni
    { 0xdd },                         // ffree
    { 0xdf },                         // ffreep
    { 0xda },                         // fiadd
    { 0xda },                         // ficom
    { 0xda },                         // ficomp
    { 0xda },                         // fidiv
    { 0xda },                         // fidivr
    { 0xdf, 0xdb },                   // fild
    { 0xda },                         // fimul
    { 0xd9 },                         // fincstp
    { 0xdb },                         // finit
    { 0xdb },                         // fist
    { 0xdf, 0xdb },                   // fistp
    { 0xdf, 0xdb, 0xdd },             // fisttp
    { 0xda },                         // fisub
    { 0xda },                         // fisubr
    { 0xd9, 0xd9 },                   // fld
    { 0xd9 },                         // fld1
    { 0xd9 },                         // fldcw
    { 0xd9 },                         // fldenv
    { 0xd9 },                         // fldl2e
    { 0xd9 },                         // fldl2t
    { 0xd9 },                         // fldlg2
    { 0xd9 },                         // fldln2
    { 0xd9 },                         // fldpi
    { 0 },                            // _fldt
    { 0xd9 },                         // fldz
    { 0xd8, 0x01 },                   // fmul
    { 0xda, 0x01 },                   // fmulp
    { 0xdb },                         // fnclex
    { 0xdb },                         // fndisi
    { 0xdb },                         // fneni
    { 0xdb },                         // fninit
    { 0xd9 },                         // fnop
    { 0xdd },                         // fnsave
    { 0xd9 },                         // fnstcw
    { 0xd9 },                         // fnstenv
    { 0xdf, 0xdd },                   // fnstsw
    { 0xd9 },                         // fpatan
    { 0xd9 },                         // fprem
    { 0xd9 },                         // fprem1
    { 0xd9 },                         // fptan
    { 0xd9 },                         // frndint
    { 0xdd },                         // frstor
    { 0xdd },                         // fsave
    { 0xd9 },                         // fscale
    { 0 },                            // fsetpm
    { 0xd9 },                         // fsin
    { 0xd9 },                         // fsincos
    { 0xd9 },                         // fsqrt
    { 0xd9, 0xd9 },                   // fst
    { 0xd9 },                         // fstcw
    { 0xd9 },                         // fstenv
    { 0xd9, 0xd9 },                   // fstp
    { 0xdf, 0xdd },                   // fstsw
    { 0 },                            // _fsttp
    { 0xd8, 0x05 },                   // fsub
    { 0xde, 0x05 },                   // fsubp
    { 0xd8, 0x04 },                   // fsubr
    { 0xde, 0x04 },                   // fsubrp
    { 0xd9 },                         // ftst
    { 0xdd },                         // fucom
    { 0xdb, 0x04 },                   // fucomi
    { 0xdf, 0x06 },                   // fucomip
    { 0xdd },                         // fucomp
    { 0xda },                         // fucompp
    { 0x9b },                         // fwait
    { 0xd9 },                         // fxam
    { 0xd9 },                         // fxch
    { 0xae },                         // fxrstor
    { 0xae },                         // fxrstor64
    { 0xae },                         // fxsave
    { 0xae },                         // fxsave64
    { 0xd9 },                         // fxtract
    { 0xd9 },                         // fyl2x
    { 0xd9 },                         // fyl2xp1
    { 0x7c },                         // haddpd
    { 0x7c },                         // haddps
    { 0x7d },                         // hsubpd
    { 0x7d },                         // hsubps
    { 0xf4 },                         // hlt
    { 0xf6 },                         // idiv
    { 0xf6 },                         // imul
    { 0x69, 0xaf },                   // _imul2
    { 0x69 },                         // _imul3
    { 0xfe },                         // inc
    { 0xec, 0xe4 },                   // in
    { 0x6c },                         // ins
    { 0xcc },                         // int
    { 0xcc },                         // rgn_int
    { 0x08 },                         // invd
    { 0x01 },                         // invlpg
    { 0xcf },                         // iret
    { 0x70, 0x80 },                   // _jcc
    { 0x70, 0x80 },                   // _jcc
    { 0xe3 },                         // jcxz
    { 0xe3 },                         // jecxz
    { 0xeb, 0xe9, 0xea, 0xff },       // jmp
    { 0xeb, 0xe9, 0xea, 0xff },       // rex_jmp
    { 0 },                            // _jmp1632
    { 0 },                            // _jmp3216
    { 0xeb, 0xe9, 0xea, 0xff },       // jmp
    { 0x02 },                         // lar
    { 0 },                            // _lastp1
    { 0 },                            // LDCARRY
    { 0 },                            // LDCARRY1
    { 0 },                            // LDCARRYI64
    { 0xf0 },                         // lddqu
    { 0xae },                         // ldmxcsr
    { 0 },                            // LDONESMM
    { 0 },                            // LDZERO
    { 0 },                            // LDZEROMM
    { 0 },                            // LDZEROPD
    { 0 },                            // LDZEROPS
    { 0x8d },                         // lea
    { 0xc9 },                         // leave
    { 0xae },                         // lfence
    { 0xb4 },                         // lfs
    { 0x01 },                         // lgdt
    { 0xb5 },                         // lgs
    { 0x01 },                         // lidt
    { 0 },                            // _ljcc
    { 0 },                            // lldt
    { 0x01 },                         // lmsw
    { 0xf0 },                         // lock
    { 0x04, 0x80 },                   // lock add
    { 0x24, 0x80, 0x20 },             // lock and
    { 0xb0 },                         // lock cmpxchg
    { 0xc7 },                         // lock cmpxchg16b
    { 0xfe },                         // lock inc
    { 0xfe },                         // lock dec
    { 0x0c, 0x80, 0x08 },             // lock or
    { 0xc0 },                         // lock xadd
    { 0x34, 0x80, 0x30 },             // lock xor
    { 0xac },                         // lods
    { 0xe2 },                         // loop
    { 0xe0 },                         // loopnz
    { 0xe1 },                         // loopz
    { 0x03 },                         // lsl
    { 0xb2 },                         // lss
    { 0 },                            // ltr
    { 0xf7 },                         // maskmovdqu
    { 0xf7 },                         // maskmovq
    { 0x5f },                         // maxpd
    { 0x5f },                         // maxps
    { 0x5f },                         // maxsd
    { 0x5f },                         // maxss
    { 0xae },                         // mfence
    { 0x5d },                         // minpd
    { 0x5d },                         // minps
    { 0x5d },                         // minsd
    { 0x5d },                         // minss
    { 0xc8 },                         // monitor
    { 0x8c, 0xa0, 0xb0, 0xc6, 0x88 }, // mov
    { 0x28 },                         // movapd
    { 0x28 },                         // movaps
    { 0x6e },                         // movd
    { 0x12 },                         // movddup
    { 0xd6 },                         // movdq2q
    { 0x28 },                         // _emovdqa
    { 0x6f },                         // movdqa
    { 0x6f },                         // movdqu
    { 0x12 },                         // movhlps
    { 0x16 },                         // movhpd
    { 0x16 },                         // movhps
    { 0x16 },                         // movlhps
    { 0x12 },                         // movlpd
    { 0x12 },                         // movlps
    { 0x50 },                         // movmskpd
    { 0x50 },                         // movmskps
    { 0xe7 },                         // movntdq
    { 0xc3 },                         // movnti
    { 0x2b },                         // movntpd
    { 0x2b },                         // movntps
    { 0xe7 },                         // movntq
    { 0x6f },                         // movq
    { 0xd6 },                         // movq2dq
    { 0xa4 },                         // movs
    { 0x10 },                         // movsdx
    { 0x10 },                         // _movsd
    { 0x16 },                         // movshdup
    { 0x12 },                         // movsldup
    { 0x20 },                         // _movsr
    { 0x10 },                         // movss
    { 0x10 },                         // _movss
    { 0xbe },                         // movsx
    { 0x63 },                         // movsxd
    { 0xbf },                         // _movsxw
    { 0x10 },                         // movupd
    { 0x10 },                         // movups
    { 0xb6 },                         // movzx
    { 0x8c, 0xa0, 0xb0, 0xc6, 0x88 }, // movzxd
    { 0xb7 },                         // _movzxw
    { 0xf6 },                         // mul
    { 0x59 },                         // mulpd
    { 0x59 },                         // mulps
    { 0x59 },                         // mulsd
    { 0x59 },                         // mulss
    { 0xc9 },                         // mwait
    { 0xf6 },                         // neg
    { 0x90 },                         // nop
    { 0x90 },                         // rgn_nop
    { 0xf6 },                         // not
    { 0x0c, 0x80, 0x08 },             // or
    { 0x56 },                         // orpd
    { 0x56 },                         // orps
    { 0xee, 0xe6 },                   // out
    { 0x6e },                         // outs
    { 0 },                            // _addxd
    { 0 },                            // _addxs
    { 0 },                            // cmov
    { 0 },                            // cmov16
    { 0 },                            // _cmppd
    { 0 },                            // _cmpps
    { 0 },                            // _cmpsd
    { 0 },                            // _cmpss
    { 0 },                            // _divxd
    { 0 },                            // _divxs
    { 0 },                            // fcmov
    { 0 },                            // _maxxd
    { 0 },                            // _maxxs
    { 0 },                            // _minxd
    { 0 },                            // _minxs
    { 0 },                            // _movmm
    { 0 },                            // _movq168
    { 0 },                            // _movq816
    { 0 },                            // _mulxd
    { 0 },                            // _mulxs
    { 0 },                            // _packss
    { 0 },                            // _padd
    { 0 },                            // _padds
    { 0 },                            // _paddus
    { 0 },                            // _pcmpeq
    { 0 },                            // _pcmpgt
    { 0 },                            // _psll
    { 0 },                            // _psra
    { 0 },                            // _psrl
    { 0 },                            // _psub
    { 0 },                            // _psubs
    { 0 },                            // _psubus
    { 0 },                            // _punpckh
    { 0 },                            // _punpckl
    { 0 },                            // _rcpxs
    { 0 },                            // _rsqrtxs
    { 0x90 },                         // _scc
    { 0 },                            // _sqrtxd
    { 0 },                            // _sqrtxs
    { 0 },                            // _subxd
    { 0 },                            // _subxs
    { 0x6b },                         // packssdw
    { 0x63 },                         // packsswb
    { 0x67 },                         // packuswb
    { 0xfc },                         // paddb
    { 0xfe },                         // paddd
    { 0xd4 },                         // paddq
    { 0xec },                         // paddsb
    { 0xed },                         // paddsw
    { 0xdc },                         // paddusb
    { 0xdd },                         // paddusw
    { 0xfd },                         // paddw
    { 0xdb },                         // pand
    { 0xdf },                         // pandn
    { 0xf3 },                         // pause
    { 0xe0 },                         // pavgb
    { 0xbf },                         // pavgusb
    { 0xe3 },                         // pavgw
    { 0x74 },                         // pcmpeqb
    { 0x76 },                         // pcmpeqd
    { 0x75 },                         // pcmpeqw
    { 0x64 },                         // pcmpgtb
    { 0x66 },                         // pcmpgtd
    { 0x65 },                         // pcmpgtw
    { 0xc5 },                         // pextrw
    { 0x1d },                         // pf2id
    { 0x1c },                         // pf2iw
    { 0xae },                         // pfacc
    { 0x9e },                         // pfadd
    { 0xb0 },                         // pfcmpeq
    { 0x90 },                         // pfcmpge
    { 0xa0 },                         // pfcmpgt
    { 0xa4 },                         // pfmax
    { 0x94 },                         // pfmin
    { 0xb4 },                         // pfmul
    { 0x8a },                         // pfnacc
    { 0x8e },                         // pfpnacc
    { 0x96 },                         // pfrcp
    { 0xa6 },                         // pfrcpit1
    { 0xb6 },                         // pfrcpit2
    { 0xa7 },                         // pfrsqit1
    { 0x97 },                         // pfrsqrt
    { 0x9a },                         // pfsub
    { 0xaa },                         // pfsubr
    { 0x0d },                         // pi2fd
    { 0x0c },                         // pi2fw
    { 0xc4 },                         // pinsrw
    { 0xf5 },                         // pmaddwd
    { 0xee },                         // pmaxsw
    { 0xde },                         // pmaxub
    { 0xea },                         // pminsw
    { 0xda },                         // pminub
    { 0xd7 },                         // pmovmskb
    { 0xb7 },                         // pmulhrw
    { 0xe4 },                         // pmulhuw
    { 0xe5 },                         // pmulhw
    { 0xd5 },                         // pmullw
    { 0xf4 },                         // pmuludq
    { 0x07, 0, 0x58, 0x8f },          // pop
    { 0x9d },                         // popf
    { 0xeb },                         // por
    { 0x0d },                         // prefetch
    { 0x18 },                         // prefetchnta
    { 0x18 },                         // prefetcht0
    { 0x18 },                         // prefetcht1
    { 0x18 },                         // prefetcht2
    { 0x0d },                         // prefetchw
    { 0xf6 },                         // psadbw
    { 0x70 },                         // pshufd
    { 0x70 },                         // pshufhw
    { 0x70 },                         // pshuflw
    { 0x70 },                         // pshufw
    { 0x72, 0xf2 },                   // pslld
    { 0x73 },                         // pslldq
    { 0x73, 0xf3 },                   // psllq
    { 0x71, 0xf1 },                   // psllw
    { 0x72, 0xe2 },                   // psrad
    { 0x71, 0xe1 },                   // psraw
    { 0x72, 0xd2 },                   // psrld
    { 0x73 },                         // psrldq
    { 0x73, 0xd3 },                   // psrlq
    { 0x71, 0xd1 },                   // psrlw
    { 0xf8 },                         // psubb
    { 0xfa },                         // psubd
    { 0xfb },                         // psubq
    { 0xe8 },                         // psubsb
    { 0xe9 },                         // psubsw
    { 0xd8 },                         // psubusb
    { 0xd9 },                         // psubusw
    { 0xf9 },                         // psubw
    { 0xbb },                         // pswapd
    { 0x68 },                         // punpckhbw
    { 0x6a },                         // punpckhdq
    { 0x6d },                         // punpckhqdq
    { 0x69 },                         // punpckhwd
    { 0x60 },                         // punpcklbw
    { 0x62 },                         // punpckldq
    { 0x6c },                         // punpcklqdq
    { 0x61 },                         // punpcklwd
    { 0x06, 0x68, 0x50, 0xff },       // push
    { 0x9c },                         // pushf
    { 0xef },                         // pxor
    { 0xc0, 0xd2 },                   // rcl
    { 0x53 },                         // rcpps
    { 0x53 },                         // rcpss
    { 0xc0, 0xd2 },                   // rcr
    { 0x32 },                         // rdmsr
    { 0x32 },                         // _rdxmsr
    { 0x33 },                         // rdpmc
    { 0x31 },                         // rdtsc
    { 0xf3 },                         // rep
    { 0xf3 },                         // repe cmps
    { 0xf3 },                         // rep ins
    { 0xf3 },                         // rep lods
    { 0xf3 },                         // rep movs
    { 0xf3 },                         // rep outs
    { 0xf2 },                         // repne scas
    { 0xf3 },                         // rep stos
    { 0xf2 },                         // repnz
    { 0xf3 },                         // repz
    { 0xc2 },                         // ret
    { 0xc2 },                         // fatret
    { 0xc2 },                         // retf
    { 0xc0, 0xd2 },                   // rol
    { 0xc0, 0xd2 },                   // ror
    { 0 },                            // _rpush
    { 0x52 },                         // rsqrtps
    { 0x52 },                         // rsqrtss
    { 0xc0, 0xd2 },                   // sar
    { 0x1c, 0x80, 0x18 },             // sbb
    { 0xae },                         // scas
    { 0xa6 },                         // cmps
    { 0 },                            // _seg
    { 0xdd },                         // clgi
    { 0xdf },                         // invlpga
    { 0xde },                         // skinit
    { 0xdc },                         // stgi
    { 0xda },                         // vmload
    { 0xd8 },                         // vmrun
    { 0xdb },                         // vmsave
    { 0xc7 },                         // vmxon
    { 0xc7 },                         // vmclear
    { 0xc7 },                         // vmptrld
    { 0xc7 },                         // vmptrst
    { 0xc4 },                         // vmxoff
    { 0xc2 },                         // vmlaunch
    { 0xc3 },                         // vmresume
    { 0x78 },                         // vmread
    { 0x79 },                         // vmwrite
    { 0x38 },                         // invept
    { 0x38 },                         // invvpid
    { 0x01 },                         // phaddw
    { 0x02 },                         // phaddd
    { 0x03 },                         // phaddsw
    { 0x05 },                         // phsubw
    { 0x06 },                         // phsubd
    { 0x07 },                         // phsubsw
    { 0x04 },                         // pmaddubsw
    { 0x0b },                         // pmulhrsw
    { 0 },                            // pshufb
    { 0x08 },                         // psignb
    { 0x09 },                         // psignw
    { 0x0a },                         // psignd
    { 0x0f },                         // palignr
    { 0x1c },                         // pabsb
    { 0x1d },                         // pabsw
    { 0x1e },                         // pabsd
    { 0x0d },                         // blendpd
    { 0x0c },                         // blendps
    { 0x15 },                         // blendvpd
    { 0x14 },                         // blendvps
    { 0x41 },                         // dppd
    { 0x40 },                         // dpps
    { 0x17 },                         // extractps
    { 0x21 },                         // insertps
    { 0x2a },                         // movntdqa
    { 0x42 },                         // mpsadbw
    { 0x2b },                         // packusdw
    { 0x10 },                         // pblendvb
    { 0x0e },                         // pblendw
    { 0x29 },                         // pcmpeqq
    { 0x37 },                         // pcmpgtq
    { 0x14 },                         // pextrb
    { 0x16 },                         // pextrd
    { 0x16 },                         // pextrq
    { 0x41 },                         // phminposuw
    { 0x20 },                         // pinsrb
    { 0x22 },                         // pinsrd
    { 0x22 },                         // pinsrq
    { 0x3c },                         // pmaxsb
    { 0x3d },                         // pmaxsd
    { 0x3f },                         // pmaxud
    { 0x3e },                         // pmaxuw
    { 0x38 },                         // pminsb
    { 0x39 },                         // pminsd
    { 0x3b },                         // pminud
    { 0x3a },                         // pminuw
    { 0x20 },                         // pmovsxbw
    { 0x21 },                         // pmovsxbd
    { 0x22 },                         // pmovsxbq
    { 0x23 },                         // pmovsxwd
    { 0x24 },                         // pmovsxwq
    { 0x25 },                         // pmovsxdq
    { 0x30 },                         // pmovzxbw
    { 0x31 },                         // pmovzxbd
    { 0x32 },                         // pmovzxbq
    { 0x33 },                         // pmovzxwd
    { 0x34 },                         // pmovzxwq
    { 0x35 },                         // pmovzxdq
    { 0x28 },                         // pmuldq
    { 0x40 },                         // pmulld
    { 0x17 },                         // ptest
    { 0x09 },                         // roundpd
    { 0x08 },                         // roundps
    { 0x0b },                         // roundsd
    { 0x0a },                         // roundss
    { 0x63 },                         // pcmpistri
    { 0x62 },                         // pcmpistrm
    { 0x61 },                         // pcmpestri
    { 0x60 },                         // pcmpestrm
    { 0x90 },                         // seto
    { 0x90 },                         // setno
    { 0x90 },                         // setb
    { 0x90 },                         // setae
    { 0x90 },                         // sete
    { 0x90 },                         // setne
    { 0x90 },                         // setbe
    { 0x90 },                         // seta
    { 0x90 },                         // sets
    { 0x90 },                         // setns
    { 0x90 },                         // setp
    { 0x90 },                         // setnp
    { 0x90 },                         // setl
    { 0x90 },                         // setge
    { 0x90 },                         // setle
    { 0x90 },                         // setg
    { 0xae },                         // sfence
    { 0x01 },                         // sgdt
    { 0xc0, 0xd2 },                   // shl
    { 0xa4 },                         // shld
    { 0xc0, 0xd2 },                   // shr
    { 0xac },                         // shrd
    { 0xc6 },                         // shufpd
    { 0xc6 },                         // shufps
    { 0x01 },                         // sidt
    { 0 },                            // sldt
    { 0xac },                         // lods
    { 0xa4 },                         // movs
    { 0x01 },                         // smsw
    { 0x6e },                         // outs
    { 0x51 },                         // sqrtpd
    { 0x51 },                         // sqrtps
    { 0x51 },                         // sqrtsd
    { 0x51 },                         // sqrtss
    { 0xf9 },                         // stc
    { 0xfd },                         // std
    { 0xfb },                         // sti
    { 0xae },                         // stmxcsr
    { 0xaa },                         // stos
    { 0 },                            // str
    { 0x2c, 0x80, 0x28 },             // sub
    { 0x5c },                         // subpd
    { 0x5c },                         // subps
    { 0x5c },                         // subsd
    { 0x5c },                         // subss
    { 0xd7 },                         // xlat
    { 0xa8, 0xf6, 0x84 },             // test
    { 0x2e },                         // ucomisd
    { 0x2e },                         // ucomiss
    { 0x0b },                         // ud2
    { 0x15 },                         // unpckhpd
    { 0x15 },                         // unpckhps
    { 0x14 },                         // unpcklpd
    { 0x14 },                         // unpcklps
    { 0 },                            // verr
    { 0 },                            // verw
    { 0x9b },                         // wait
    { 0x09 },                         // wbinvd
    { 0x30 },                         // wrmsr
    { 0x30 },                         // _wrxmsr
    { 0xc0 },                         // xadd
    { 0x90, 0x86 },                   // xchg
    { 0xd7 },                         // xlat
    { 0x34, 0x80, 0x30 },             // xor
    { 0x57 },                         // xorpd
    { 0x57 },                         // xorps
    { 0xc2 },                         // cmppd
    { 0xc2 },                         // cmpps
    { 0xc2 },                         // cmpsd
    { 0xc2 },                         // cmpss
    { 0x8c, 0xa0, 0xb0, 0xc6, 0x88 }, // check
    { 0x79 },                         // extrq
    { 0x78 },                         // extrq
    { 0x79 },                         // insertq
    { 0x78 },                         // insertq
    { 0xbd },                         // lzcnt
    { 0x2b },                         // movntsd
    { 0x2b },                         // movntss
    { 0xf9 },                         // rdtscp
    { 0xae },                         // xrstor
    { 0xae },                         // xsave
    { 0xae },                         // xsaveopt
    { 0xae },                         // xrstor64
    { 0xae },                         // xsave64
    { 0xae },                         // xsaveopt64
    { 0xd0 },                         // xgetbv
    { 0xd1 },                         // xsetbv
    { 0xb8 },                         // popcnt
    { 0x38 },                         // crc32
    { 0xdc },                         // aesenc
    { 0xdd },                         // aesenclast
    { 0xde },                         // aesdec
    { 0xdf },                         // aesdeclast
    { 0xdb },                         // aesimc
    { 0xdf },                         // aeskeygenassist
    { 0x44 },                         // pclmulqdq
    { 0x58 },                         // vaddpd
    { 0x58 },                         // vaddps
    { 0x58 },                         // vaddsd
    { 0x58 },                         // vaddss
    { 0xd0 },                         // vaddsubpd
    { 0xd0 },                         // vaddsubps
    { 0xde },                         // vaesdec
    { 0xdf },                         // vaesdeclast
    { 0xdc },                         // vaesenc
    { 0xdd },                         // vaesenclast
    { 0xdb },                         // vaesimc
    { 0xdf },                         // vaeskeygenassist
    { 0x55 },                         // vandnpd
    { 0x55 },                         // vandnps
    { 0x54 },                         // vandpd
    { 0x54 },                         // vandps
    { 0x0d },                         // vblendpd
    { 0x0c },                         // vblendps
    { 0x4b },                         // vblendvpd
    { 0x4a },                         // vblendvps
    { 0x1a },                         // vbroadcastf128
    { 0x19 },                         // vbroadcastsd
    { 0x18 },                         // vbroadcastss
    { 0xc2 },                         // vcmppd
    { 0xc2 },                         // vcmpps
    { 0xc2 },                         // vcmpsd
    { 0xc2 },                         // vcmpss
    { 0x2f },                         // vcomisd
    { 0x2f },                         // vcomiss
    { 0xe6 },                         // vcvtdq2pd
    { 0x5b },                         // vcvtdq2ps
    { 0xe6 },                         // vcvtpd2dq
    { 0x2d },                         // vcvtpd2pi
    { 0x5a },                         // vcvtpd2ps
    { 0x2a },                         // vcvtpi2pd
    { 0x2a },                         // vcvtpi2ps
    { 0x5b },                         // vcvtps2dq
    { 0x5a },                         // vcvtps2pd
    { 0x2d },                         // vcvtps2pi
    { 0x2d },                         // vcvtsd2si
    { 0x5a },                         // vcvtsd2ss
    { 0x2a },                         // vcvtsi2sd
    { 0x2a },                         // vcvtsi2ss
    { 0x5a },                         // vcvtss2sd
    { 0x2d },                         // vcvtss2si
    { 0xe6 },                         // vcvttpd2dq
    { 0x2c },                         // vcvttpd2pi
    { 0x5b },                         // vcvttps2dq
    { 0x2c },                         // vcvttps2pi
    { 0x2c },                         // vcvttsd2si
    { 0x2c },                         // vcvttss2si
    { 0x5e },                         // vdivpd
    { 0x5e },                         // vdivps
    { 0x5e },                         // vdivsd
    { 0x5e },                         // vdivss
    { 0x41 },                         // vdppd
    { 0x40 },                         // vdpps
    { 0x19 },                         // vextractf128
    { 0x17 },                         // vextractps
    { 0x7c },                         // vhaddpd
    { 0x7c },                         // vhaddps
    { 0x7d },                         // vhsubpd
    { 0x7d },                         // vhsubps
    { 0x18 },                         // vinsertf128
    { 0x21 },                         // vinsertps
    { 0xf0 },                         // vlddqu
    { 0xae },                         // vldmxcsr
    { 0xf7 },                         // vmaskmovdqu
    { 0x2d },                         // vmaskmovpd
    { 0x2f },                         // _vmovpdmem
    { 0x2c },                         // vmaskmovps
    { 0x2e },                         // _vmovpsmem
    { 0x5f },                         // vmaxpd
    { 0x5f },                         // vmaxps
    { 0x5f },                         // vmaxsd
    { 0x5f },                         // vmaxss
    { 0x5d },                         // vminpd
    { 0x5d },                         // vminps
    { 0x5d },                         // vminsd
    { 0x5d },                         // vminss
    { 0x28 },                         // vmovapd
    { 0x28 },                         // vmovaps
    { 0x6e },                         // vmovd
    { 0x12 },                         // vmovddup
    { 0x6f },                         // vmovdqa
    { 0x6f },                         // vmovdqu
    { 0x12 },                         // vmovhlps
    { 0x16 },                         // vmovhpd
    { 0x16 },                         // vmovhpd
    { 0x16 },                         // vmovhps
    { 0x16 },                         // vmovhps
    { 0x16 },                         // vmovlhps
    { 0x12 },                         // vmovlpd
    { 0x12 },                         // vmovlpd
    { 0x12 },                         // vmovlps
    { 0x12 },                         // vmovlps
    { 0x50 },                         // vmovmskpd
    { 0x50 },                         // vmovmskps
    { 0xe7 },                         // vmovntdq
    { 0x2a },                         // vmovntdqa
    { 0x2b },                         // vmovntpd
    { 0x2b },                         // vmovntps
    { 0x7e },                         // vmovq
    { 0xd6 },                         // vmovq
    { 0x10 },                         // vmovsd
    { 0x10 },                         // vmovsd
    { 0x16 },                         // vmovshdup
    { 0x12 },                         // vmovsldup
    { 0x10 },                         // vmovss
    { 0x10 },                         // vmovss
    { 0x10 },                         // vmovupd
    { 0x10 },                         // vmovups
    { 0x42 },                         // vmpsadbw
    { 0x59 },                         // vmulpd
    { 0x59 },                         // vmulps
    { 0x59 },                         // vmulsd
    { 0x59 },                         // vmulss
    { 0x56 },                         // vorpd
    { 0x56 },                         // vorps
    { 0x1c },                         // vpabsb
    { 0x1e },                         // vpabsd
    { 0x1d },                         // vpabsw
    { 0x6b },                         // vpackssdw
    { 0x63 },                         // vpacksswb
    { 0x2b },                         // vpackusdw
    { 0x67 },                         // vpackuswb
    { 0xfc },                         // vpaddb
    { 0xfe },                         // vpaddd
    { 0xd4 },                         // vpaddq
    { 0xec },                         // vpaddsb
    { 0xed },                         // vpaddsw
    { 0xdc },                         // vpaddusb
    { 0xdd },                         // vpaddusw
    { 0xfd },                         // vpaddw
    { 0x0f },                         // vpalignr
    { 0xdb },                         // vpand
    { 0xdf },                         // vpandn
    { 0xe0 },                         // vpavgb
    { 0xe3 },                         // vpavgw
    { 0x4c },                         // vpblendvb
    { 0x0e },                         // vpblendw
    { 0x44 },                         // vpclmulqdq
    { 0x74 },                         // vpcmpeqb
    { 0x76 },                         // vpcmpeqd
    { 0x29 },                         // vpcmpeqq
    { 0x75 },                         // vpcmpeqw
    { 0x61 },                         // vpcmpestri
    { 0x60 },                         // vpcmpestrm
    { 0x64 },                         // vpcmpgtb
    { 0x66 },                         // vpcmpgtd
    { 0x37 },                         // vpcmpgtq
    { 0x65 },                         // vpcmpgtw
    { 0x63 },                         // vpcmpistri
    { 0x62 },                         // vpcmpistrm
    { 0x06 },                         // vperm2f128
    { 0x05 },                         // vpermilpd
    { 0x0d },                         // vpermilpd
    { 0x04 },                         // vpermilps
    { 0x0c },                         // vpermilps
    { 0x14 },                         // vpextrb
    { 0x16 },                         // vpextrd
    { 0x16 },                         // vpextrq
    { 0xc5 },                         // vpextrw
    { 0x15 },                         // vpextrw
    { 0x02 },                         // vphaddd
    { 0x03 },                         // vphaddsw
    { 0x01 },                         // vphaddw
    { 0x41 },                         // vphminposuw
    { 0x06 },                         // vphsubd
    { 0x07 },                         // vphsubsw
    { 0x05 },                         // vphsubw
    { 0x20 },                         // vpinsrb
    { 0x22 },                         // vpinsrd
    { 0x22 },                         // vpinsrq
    { 0xc4 },                         // vpinsrw
    { 0x04 },                         // vpmaddubsw
    { 0xf5 },                         // vpmaddwd
    { 0x3c },                         // vpmaxsb
    { 0x3d },                         // vpmaxsd
    { 0xee },                         // vpmaxsw
    { 0xde },                         // vpmaxub
    { 0x3f },                         // vpmaxud
    { 0x3e },                         // vpmaxuw
    { 0x38 },                         // vpminsb
    { 0x39 },                         // vpminsd
    { 0xea },                         // vpminsw
    { 0xda },                         // vpminub
    { 0x3b },                         // vpminud
    { 0x3a },                         // vpminuw
    { 0xd7 },                         // vpmovmskb
    { 0x21 },                         // vpmovsxbd
    { 0x22 },                         // vpmovsxbq
    { 0x20 },                         // vpmovsxbw
    { 0x25 },                         // vpmovsxdq
    { 0x23 },                         // vpmovsxwd
    { 0x24 },                         // vpmovsxwq
    { 0x31 },                         // vpmovzxbd
    { 0x32 },                         // vpmovzxbq
    { 0x30 },                         // vpmovzxbw
    { 0x35 },                         // vpmovzxdq
    { 0x33 },                         // vpmovzxwd
    { 0x34 },                         // vpmovzxwq
    { 0x28 },                         // vpmuldq
    { 0x0b },                         // vpmulhrsw
    { 0xb7 },                         // vpmulhrw
    { 0xe4 },                         // vpmulhuw
    { 0xe5 },                         // vpmulhw
    { 0x40 },                         // vpmulld
    { 0xd5 },                         // vpmullw
    { 0xf4 },                         // vpmuludq
    { 0xeb },                         // vpor
    { 0xf6 },                         // vpsadbw
    { 0 },                            // vpshufb
    { 0x70 },                         // vpshufd
    { 0x70 },                         // vpshufhw
    { 0x70 },                         // vpshuflw
    { 0x08 },                         // vpsignb
    { 0x0a },                         // vpsignd
    { 0x09 },                         // vpsignw
    { 0x72, 0xf2 },                   // vpslld
    { 0x73 },                         // vpslldq
    { 0x73, 0xf3 },                   // vpsllq
    { 0x71, 0xf1 },                   // vpsllw
    { 0x72, 0xe2 },                   // vpsrad
    { 0x71, 0xe1 },                   // vpsraw
    { 0x72, 0xd2 },                   // vpsrld
    { 0x73 },                         // vpsrldq
    { 0x73, 0xd3 },                   // vpsrlq
    { 0x71, 0xd1 },                   // vpsrlw
    { 0xf8 },                         // vpsubb
    { 0xfa },                         // vpsubd
    { 0xfb },                         // vpsubq
    { 0xe8 },                         // vpsubsb
    { 0xe9 },                         // vpsubsw
    { 0xd8 },                         // vpsubusb
    { 0xd9 },                         // vpsubusw
    { 0xf9 },                         // vpsubw
    { 0x17 },                         // vptest
    { 0x68 },                         // vpunpckhbw
    { 0x6a },                         // vpunpckhdq
    { 0x6d },                         // vpunpckhqdq
    { 0x69 },                         // vpunpckhwd
    { 0x60 },                         // vpunpcklbw
    { 0x62 },                         // vpunpckldq
    { 0x6c },                         // vpunpcklqdq
    { 0x61 },                         // vpunpcklwd
    { 0xef },                         // vpxor
    { 0x53 },                         // vrcpps
    { 0x53 },                         // vrcpss
    { 0x09 },                         // vroundpd
    { 0x08 },                         // vroundps
    { 0x0b },                         // vroundsd
    { 0x0a },                         // vroundss
    { 0x52 },                         // vrsqrtps
    { 0x52 },                         // vrsqrtss
    { 0xc6 },                         // vshufpd
    { 0xc6 },                         // vshufps
    { 0x51 },                         // vsqrtpd
    { 0x51 },                         // vsqrtps
    { 0x51 },                         // vsqrtsd
    { 0x51 },                         // vsqrtss
    { 0xae },                         // vstmxcsr
    { 0x5c },                         // vsubpd
    { 0x5c },                         // vsubps
    { 0x5c },                         // vsubsd
    { 0x5c },                         // vsubss
    { 0x0f },                         // vtestpd
    { 0x0e },                         // vtestps
    { 0x2e },                         // vucomisd
    { 0x2e },                         // vucomiss
    { 0x15 },                         // vunpckhpd
    { 0x15 },                         // vunpckhps
    { 0x14 },                         // vunpcklpd
    { 0x14 },                         // vunpcklps
    { 0x57 },                         // vxorpd
    { 0x57 },                         // vxorps
    { 0x77 },                         // vzeroall
    { 0x77 },                         // vzeroupper
    { 0xc2 },                         // vcmpeqpd
    { 0xc2 },                         // vcmpeqps
    { 0xc2 },                         // vcmpeqsd
    { 0xc2 },                         // vcmpeqss
    { 0xc2 },                         // vcmplepd
    { 0xc2, 0x02 },                   // vcmpleps
    { 0xc2 },                         // vcmplesd
    { 0xc2, 0x02 },                   // vcmpless
    { 0xc2 },                         // vcmpltpd
    { 0xc2, 0x01 },                   // vcmpltps
    { 0xc2 },                         // vcmpltsd
    { 0xc2, 0x01 },                   // vcmpltss
    { 0xc2 },                         // vcmpneqpd
    { 0xc2, 0x04 },                   // vcmpneqps
    { 0xc2 },                         // vcmpneqsd
    { 0xc2, 0x04 },                   // vcmpneqss
    { 0xc2 },                         // vcmpnlepd
    { 0xc2, 0x06 },                   // vcmpnleps
    { 0xc2 },                         // vcmpnlesd
    { 0xc2, 0x06 },                   // vcmpnless
    { 0xc2 },                         // vcmpnltpd
    { 0xc2, 0x05 },                   // vcmpnltps
    { 0xc2 },                         // vcmpnltsd
    { 0xc2, 0x05 },                   // vcmpnltss
    { 0xc2 },                         // vcmpordpd
    { 0xc2, 0x07 },                   // vcmpordps
    { 0xc2 },                         // vcmpordsd
    { 0xc2, 0x07 },                   // vcmpordss
    { 0xc2 },                         // vcmpunordpd
    { 0xc2, 0x03 },                   // vcmpunordps
    { 0xc2 },                         // vcmpunordsd
    { 0xc2, 0x03 },                   // vcmpunordss
    { 0x74 },                         // vpcmpeqb
    { 0x76 },                         // vpcmpeqd
    { 0x75 },                         // vpcmpeqw
    { 0x29 },                         // vpcmpeqq
    { 0x64 },                         // vpcmpgtb
    { 0x66 },                         // vpcmpgtd
    { 0x65 },                         // vpcmpgtw
    { 0x37 },                         // vpcmpgtq
    { 0x5a },                         // _vcvtsd2ss2
    { 0x2a },                         // _vcvtsi2sd2
    { 0x2a },                         // _vcvtsi2ss2
    { 0x5a },                         // _vcvtss2sd2
    { 0x53 },                         // _vrcpss2
    { 0x52 },                         // _vrsqrtss2
    { 0x51 },                         // _vsqrtsd
    { 0x51 },                         // _vsqrtss
    { 0x49 },                         // vpermil2pd
    { 0x48 },                         // vpermil2ps
    { 0x68 },                         // vfmaddps
    { 0x69 },                         // vfmaddpd
    { 0x6a },                         // vfmaddss
    { 0x6b },                         // vfmaddsd
    { 0x5c },                         // vfmaddsubps
    { 0x5d },                         // vfmaddsubpd
    { 0x5e },                         // vfmsubaddps
    { 0x5f },                         // vfmsubaddpd
    { 0x6c },                         // vfmsubps
    { 0x6d },                         // vfmsubpd
    { 0x6e },                         // vfmsubss
    { 0x6f },                         // vfmsubsd
    { 0x78 },                         // vfnmaddps
    { 0x79 },                         // vfnmaddpd
    { 0x7a },                         // vfnmaddss
    { 0x7b },                         // vfnmaddsd
    { 0x7c },                         // vfnmsubps
    { 0x7d },                         // vfnmsubpd
    { 0x7e },                         // vfnmsubss
    { 0x7f },                         // vfnmsubsd
    { 0xcc },                         // vpcomb
    { 0xcd },                         // vpcomw
    { 0xce },                         // vpcomd
    { 0xcf },                         // vpcomq
    { 0xec },                         // vpcomub
    { 0xed },                         // vpcomuw
    { 0xee },                         // vpcomud
    { 0xef },                         // vpcomuq
    { 0xa2 },                         // vpcmov
    { 0xa3 },                         // vpperm
    { 0x85 },                         // vpmacssww
    { 0x95 },                         // vpmacsww
    { 0x86 },                         // vpmacsswd
    { 0x96 },                         // vpmacswd
    { 0x8e },                         // vpmacssdd
    { 0x9e },                         // vpmacsdd
    { 0x87 },                         // vpmacssdql
    { 0x97 },                         // vpmacsdql
    { 0x8f },                         // vpmacssdqh
    { 0x9f },                         // vpmacsdqh
    { 0xa6 },                         // vpmadcsswd
    { 0xb6 },                         // vpmadcswd
    { 0xc0 },                         // vprotb
    { 0xc1 },                         // vprotw
    { 0xc2 },                         // vprotd
    { 0xc3 },                         // vprotq
    { 0x90 },                         // vprotb
    { 0x91 },                         // vprotw
    { 0x92 },                         // vprotd
    { 0x93 },                         // vprotq
    { 0x94 },                         // vpshlb
    { 0x95 },                         // vpshlw
    { 0x96 },                         // vpshld
    { 0x97 },                         // vpshlq
    { 0x98 },                         // vpshab
    { 0x99 },                         // vpshaw
    { 0x9a },                         // vpshad
    { 0x9b },                         // vpshaq
    { 0x80 },                         // vfrczps
    { 0x81 },                         // vfrczpd
    { 0x82 },                         // vfrczss
    { 0x83 },                         // vfrczsd
    { 0xc1 },                         // vphaddbw
    { 0xc2 },                         // vphaddbd
    { 0xc3 },                         // vphaddbq
    { 0xc6 },                         // vphaddwd
    { 0xc7 },                         // vphaddwq
    { 0xcb },                         // vphadddq
    { 0xd1 },                         // vphaddubw
    { 0xd2 },                         // vphaddubd
    { 0xd3 },                         // vphaddubq
    { 0xd6 },                         // vphadduwd
    { 0xd7 },                         // vphadduwq
    { 0xdb },                         // vphaddudq
    { 0xe1 },                         // vphsubbw
    { 0xe2 },                         // vphsubwd
    { 0xe3 },                         // vphsubdq
    { 0x12 },                         // llwpcb
    { 0x12 },                         // slwpcb
    { 0x12 },                         // lwpval
    { 0x12 },                         // lwpins
    { 0xae },                         // rdfsbase
    { 0xae },                         // rdgsbase
    { 0xc7 },                         // rdrand
    { 0xae },                         // wrfsbase
    { 0xae },                         // wrgsbase
    { 0x13 },                         // vcvtph2ps
    { 0x1d },                         // vcvtps2ph
    { 0xf7 },                         // bextr
    { 0xf2 },                         // andn
    { 0xbc },                         // tzcnt
    { 0xf3 },                         // blsr
    { 0xf3 },                         // blsmsk
    { 0xf3 },                         // blsi
    { 0x10 },                         // bextr
    { 0x01 },                         // blcfill
    { 0x01 },                         // blsfill
    { 0x01 },                         // blcs
    { 0x01 },                         // tzmsk
    { 0x01 },                         // blcic
    { 0x01 },                         // blsic
    { 0x01 },                         // t1mskc
    { 0x02 },                         // blcmsk
    { 0x02 },                         // blci
    { 0x98 },                         // vfmadd132pd
    { 0xa8 },                         // vfmadd213pd
    { 0xb8 },                         // vfmadd231pd
    { 0x96 },                         // vfmaddsub132pd
    { 0xa6 },                         // vfmaddsub213pd
    { 0xb6 },                         // vfmaddsub231pd
    { 0x9a },                         // vfmsub132pd
    { 0xaa },                         // vfmsub213pd
    { 0xba },                         // vfmsub231pd
    { 0x97 },                         // vfmsubadd132pd
    { 0xa7 },                         // vfmsubadd213pd
    { 0xb7 },                         // vfmsubadd231pd
    { 0x9c },                         // vfnmadd132pd
    { 0xac },                         // vfnmadd213pd
    { 0xbc },                         // vfnmadd231pd
    { 0x9e },                         // vfnmsub132pd
    { 0xae },                         // vfnmsub213pd
    { 0xbe },                         // vfnmsub231pd
    { 0x98 },                         // vfmadd132ps
    { 0xa8 },                         // vfmadd213ps
    { 0xb8 },                         // vfmadd231ps
    { 0x96 },                         // vfmaddsub132ps
    { 0xa6 },                         // vfmaddsub213ps
    { 0xb6 },                         // vfmaddsub231ps
    { 0x9a },                         // vfmsub132ps
    { 0xaa },                         // vfmsub213ps
    { 0xba },                         // vfmsub231ps
    { 0x97 },                         // vfmsubadd132ps
    { 0xa7 },                         // vfmsubadd213ps
    { 0xb7 },                         // vfmsubadd231ps
    { 0x9c },                         // vfnmadd132ps
    { 0xac },                         // vfnmadd213ps
    { 0xbc },                         // vfnmadd231ps
    { 0x9e },                         // vfnmsub132ps
    { 0xae },                         // vfnmsub213ps
    { 0xbe },                         // vfnmsub231ps
    { 0x99 },                         // vfmadd132sd
    { 0xa9 },                         // vfmadd213sd
    { 0xb9 },                         // vfmadd231sd
    { 0x9b },                         // vfmsub132sd
    { 0xab },                         // vfmsub213sd
    { 0xbb },                         // vfmsub231sd
    { 0x9d },                         // vfnmadd132sd
    { 0xad },                         // vfnmadd213sd
    { 0xbd },                         // vfnmadd231sd
    { 0x9f },                         // vfnmsub132sd
    { 0xaf },                         // vfnmsub213sd
    { 0xbf },                         // vfnmsub231sd
    { 0x99 },                         // vfmadd132ss
    { 0xa9 },                         // vfmadd213ss
    { 0xb9 },                         // vfmadd231ss
    { 0x9b },                         // vfmsub132ss
    { 0xab },                         // vfmsub213ss
    { 0xbb },                         // vfmsub231ss
    { 0x9d },                         // vfnmadd132ss
    { 0xad },                         // vfnmadd213ss
    { 0xbd },                         // vfnmadd231ss
    { 0x9f },                         // vfnmsub132ss
    { 0xaf },                         // vfnmsub213ss
    { 0xbf },                         // vfnmsub231ss
    { 0x39 },                         // vextracti128
    { 0x38 },                         // vinserti128
    { 0x02 },                         // vpblendd
    { 0x78 },                         // vpbroadcastb
    { 0x79 },                         // vpbroadcastw
    { 0x58 },                         // vpbroadcastd
    { 0x59 },                         // vpbroadcastq
    { 0x5a },                         // vbroadcasti128
    { 0x36 },                         // vpermd
    { 0 },                            // vpermq
    { 0x01 },                         // vpermpd
    { 0x16 },                         // vpermps
    { 0x46 },                         // vperm2i128
    { 0x8c },                         // vpmaskmovd
    { 0x8c },                         // vpmaskmovq
    { 0x8e },                         // vpmaskmovd
    { 0x8e },                         // vpmaskmovq
    { 0x47 },                         // vpsllvd
    { 0x47 },                         // vpsllvq
    { 0x46 },                         // vpsravd
    { 0x45 },                         // vpsrlvd
    { 0x45 },                         // vpsrlvq
    { 0x92 },                         // vgatherdpd
    { 0x92 },                         // vgatherdps
    { 0x93 },                         // vgatherqpd
    { 0x93 },                         // vgatherqps
    { 0x90 },                         // vpgatherdd
    { 0x90 },                         // vpgatherdq
    { 0x91 },                         // vpgatherqd
    { 0x91 },                         // vpgatherqq
    { 0xf5 },                         // bzhi
    { 0xf6 },                         // mulx
    { 0xf5 },                         // pdep
    { 0xf5 },                         // pext
    { 0xf0 },                         // rorx
    { 0xf7 },                         // sarx
    { 0xf7 },                         // shlx
    { 0xf7 },                         // shrx
    { 0x38 },                         // invpcid
    { 0x04, 0x80 },                   // xacquire lock add
    { 0xb0 },                         // xacquire lock cmpxchg
    { 0xc0 },                         // xacquire lock xadd
    { 0x04, 0x80 },                   // xrelease lock add
    { 0xb0 },                         // xrelease lock cmpxchg
    { 0xc0 },                         // xrelease lock xadd
    { 0xa0, 0xc6, 0x88 },             // xrelease mov
    { 0xc7 },                         // xbegin $+6
    { 0xc7 },                         // xbegin
    { 0xc6 },                         // xabort
    { 0x01 },                         // xend
    { 0x01 },                         // xtest
    { 0 },                            // _last
};
