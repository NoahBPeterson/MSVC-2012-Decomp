// The names of the registers, as the listing prints them, and what the register allocator may do with each.
#include "registers.h"

// @ 0x10001ff0 data
const char *const RegName[REG_COUNT] = {
    "noreg", "rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi", "r8", "r9", "r10", "r11", "r12", "r13", "r14",
    "r15", "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi", "r8d", "r9d", "r10d", "r11d", "r12d", "r13d",
    "r14d", "r15d", "ax", "cx", "dx", "bx", "sp", "bp", "si", "di", "r8w", "r9w", "r10w", "r11w", "r12w", "r13w",
    "r14w", "r15w", "al", "cl", "dl", "bl", "spl", "bpl", "sil", "dil", "r8b", "r9b", "r10b", "r11b", "r12b",
    "r13b", "r14b", "r15b", "ah", "ch", "dh", "bh", "es", "cs", "ss", "ds", "fs", "gs", "ST(0)", "ST(1)", "ST(2)",
    "ST(3)", "ST(4)", "ST(5)", "ST(6)", "ST(7)", "cr0", "cr2", "cr3", "cr4", "cr8", "dr0", "dr1", "dr2", "dr3",
    "dr4", "dr5", "dr6", "dr7", "tr0", "tr1", "tr2", "tr3", "tr4", "tr5", "tr6", "tr7", "mm0", "mm1", "mm2", "mm3",
    "mm4", "mm5", "mm6", "mm7", "ymm0", "ymm1", "ymm2", "ymm3", "ymm4", "ymm5", "ymm6", "ymm7", "ymm8", "ymm9",
    "ymm10", "ymm11", "ymm12", "ymm13", "ymm14", "ymm15", "ymm0h", "ymm1h", "ymm2h", "ymm3h", "ymm4h", "ymm5h",
    "ymm6h", "ymm7h", "ymm8h", "ymm9h", "ymm10h", "ymm11h", "ymm12h", "ymm13h", "ymm14h", "ymm15h", "xmm0", "xmm1",
    "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8", "xmm9", "xmm10", "xmm11", "xmm12", "xmm13", "xmm14",
    "xmm15", "dxmm0", "dxmm1", "dxmm2", "dxmm3", "dxmm4", "dxmm5", "dxmm6", "dxmm7", "dxmm8", "dxmm9", "dxmm10",
    "dxmm11", "dxmm12", "dxmm13", "dxmm14", "dxmm15", "ixmm0", "ixmm1", "ixmm2", "ixmm3", "ixmm4", "ixmm5",
    "ixmm6", "ixmm7", "ixmm8", "ixmm9", "ixmm10", "ixmm11", "ixmm12", "ixmm13", "ixmm14", "ixmm15", "xmm0h",
    "xmm1h", "xmm2h", "xmm3h", "xmm4h", "xmm5h", "xmm6h", "xmm7h", "xmm8h", "xmm9h", "xmm10h", "xmm11h", "xmm12h",
    "xmm13h", "xmm14h", "xmm15h", "dxmm0h", "dxmm1h", "dxmm2h", "dxmm3h", "dxmm4h", "dxmm5h", "dxmm6h", "dxmm7h",
    "dxmm8h", "dxmm9h", "dxmm10h", "dxmm11h", "dxmm12h", "dxmm13h", "dxmm14h", "dxmm15h", "ixmm0h", "ixmm1h",
    "ixmm2h", "ixmm3h", "ixmm4h", "ixmm5h", "ixmm6h", "ixmm7h", "ixmm8h", "ixmm9h", "ixmm10h", "ixmm11h",
    "ixmm12h", "ixmm13h", "ixmm14h", "ixmm15h", "xmm0l", "xmm1l", "xmm2l", "xmm3l", "xmm4l", "xmm5l", "xmm6l",
    "xmm7l", "xmm8l", "xmm9l", "xmm10l", "xmm11l", "xmm12l", "xmm13l", "xmm14l", "xmm15l", "dxmm0l", "dxmm1l",
    "dxmm2l", "dxmm3l", "dxmm4l", "dxmm5l", "dxmm6l", "dxmm7l", "dxmm8l", "dxmm9l", "dxmm10l", "dxmm11l",
    "dxmm12l", "dxmm13l", "dxmm14l", "dxmm15l", "ixmm0l", "ixmm1l", "ixmm2l", "ixmm3l", "ixmm4l", "ixmm5l",
    "ixmm6l", "ixmm7l", "ixmm8l", "ixmm9l", "ixmm10l", "ixmm11l", "ixmm12l", "ixmm13l", "ixmm14l", "ixmm15l",
    "xmm0s", "xmm1s", "xmm2s", "xmm3s", "xmm4s", "xmm5s", "xmm6s", "xmm7s", "xmm8s", "xmm9s", "xmm10s", "xmm11s",
    "xmm12s", "xmm13s", "xmm14s", "xmm15s", "ixmm0s", "ixmm1s", "ixmm2s", "ixmm3s", "ixmm4s", "ixmm5s", "ixmm6s",
    "ixmm7s", "ixmm8s", "ixmm9s", "ixmm10s", "ixmm11s", "ixmm12s", "ixmm13s", "ixmm14s", "ixmm15s", "fxmm0l",
    "fxmm1l", "fxmm2l", "fxmm3l", "fxmm4l", "fxmm5l", "fxmm6l", "fxmm7l", "fxmm8l", "fxmm9l", "fxmm10l", "fxmm11l",
    "fxmm12l", "fxmm13l", "fxmm14l", "fxmm15l", "fxmm0s", "fxmm1s", "fxmm2s", "fxmm3s", "fxmm4s", "fxmm5s",
    "fxmm6s", "fxmm7s", "fxmm8s", "fxmm9s", "fxmm10s", "fxmm11s", "fxmm12s", "fxmm13s", "fxmm14s", "fxmm15s",
    "mxcsr", "cc", "cc_sozp", "cc_soz", "cc_so", "cc_sf", "cc_of", "cc_pf", "cc_zc", "cc_zf", "cc_cf", "fcc",
};

// @ 0x10001a40 data
const unsigned long RegAttrib[REG_COUNT] = {
    0,                         // noreg
    0,                         // rax
    0,                         // rcx
    0,                         // rdx
    REG_CALLEE_SAVES,          // rbx
    REG_NOT_ALLOCATED,         // rsp
    REG_CALLEE_SAVES,          // rbp
    REG_CALLEE_SAVES,          // rsi
    REG_CALLEE_SAVES,          // rdi
    0,                         // r8
    0,                         // r9
    0x8000,                    // r10
    0x8000,                    // r11
    REG_CALLEE_SAVES | 0x8000, // r12
    REG_CALLEE_SAVES,          // r13
    REG_CALLEE_SAVES,          // r14
    REG_CALLEE_SAVES,          // r15
    0,                         // eax
    0,                         // ecx
    0,                         // edx
    0,                         // ebx
    0,                         // esp
    0,                         // ebp
    0,                         // esi
    0,                         // edi
    0,                         // r8d
    0,                         // r9d
    0,                         // r10d
    0,                         // r11d
    0,                         // r12d
    0,                         // r13d
    0,                         // r14d
    0,                         // r15d
    0,                         // ax
    0,                         // cx
    0,                         // dx
    0,                         // bx
    0,                         // sp
    0,                         // bp
    0,                         // si
    0,                         // di
    0,                         // r8w
    0,                         // r9w
    0,                         // r10w
    0,                         // r11w
    0,                         // r12w
    0,                         // r13w
    0,                         // r14w
    0,                         // r15w
    0,                         // al
    0,                         // cl
    0,                         // dl
    0,                         // bl
    0,                         // spl
    0,                         // bpl
    0,                         // sil
    0,                         // dil
    0,                         // r8b
    0,                         // r9b
    0,                         // r10b
    0,                         // r11b
    0,                         // r12b
    0,                         // r13b
    0,                         // r14b
    0,                         // r15b
    0,                         // ah
    0,                         // ch
    0,                         // dh
    0,                         // bh
    REG_NOT_ALLOCATED,         // es
    REG_NOT_ALLOCATED,         // cs
    REG_NOT_ALLOCATED,         // ss
    REG_NOT_ALLOCATED,         // ds
    REG_NOT_ALLOCATED,         // fs
    REG_NOT_ALLOCATED,         // gs
    REG_NOT_ALLOCATED,         // ST(0)
    REG_NOT_ALLOCATED,         // ST(1)
    REG_NOT_ALLOCATED,         // ST(2)
    REG_NOT_ALLOCATED,         // ST(3)
    REG_NOT_ALLOCATED,         // ST(4)
    REG_NOT_ALLOCATED,         // ST(5)
    REG_NOT_ALLOCATED,         // ST(6)
    REG_NOT_ALLOCATED,         // ST(7)
    REG_NOT_ALLOCATED,         // cr0
    REG_NOT_ALLOCATED,         // cr2
    REG_NOT_ALLOCATED,         // cr3
    REG_NOT_ALLOCATED,         // cr4
    REG_NOT_ALLOCATED,         // cr8
    REG_NOT_ALLOCATED,         // dr0
    REG_NOT_ALLOCATED,         // dr1
    REG_NOT_ALLOCATED,         // dr2
    REG_NOT_ALLOCATED,         // dr3
    REG_NOT_ALLOCATED,         // dr4
    REG_NOT_ALLOCATED,         // dr5
    REG_NOT_ALLOCATED,         // dr6
    REG_NOT_ALLOCATED,         // dr7
    REG_NOT_ALLOCATED,         // tr0
    REG_NOT_ALLOCATED,         // tr1
    REG_NOT_ALLOCATED,         // tr2
    REG_NOT_ALLOCATED,         // tr3
    REG_NOT_ALLOCATED,         // tr4
    REG_NOT_ALLOCATED,         // tr5
    REG_NOT_ALLOCATED,         // tr6
    REG_NOT_ALLOCATED,         // tr7
    0,                         // mm0
    0,                         // mm1
    0,                         // mm2
    0,                         // mm3
    0,                         // mm4
    0,                         // mm5
    0,                         // mm6
    0,                         // mm7
    0,                         // ymm0
    0,                         // ymm1
    0,                         // ymm2
    0,                         // ymm3
    0,                         // ymm4
    0,                         // ymm5
    0,                         // ymm6
    0,                         // ymm7
    0,                         // ymm8
    0,                         // ymm9
    0,                         // ymm10
    0,                         // ymm11
    0,                         // ymm12
    0,                         // ymm13
    0,                         // ymm14
    0,                         // ymm15
    REG_YMM_HIGH,              // ymm0h
    REG_YMM_HIGH,              // ymm1h
    REG_YMM_HIGH,              // ymm2h
    REG_YMM_HIGH,              // ymm3h
    REG_YMM_HIGH,              // ymm4h
    REG_YMM_HIGH,              // ymm5h
    REG_YMM_HIGH,              // ymm6h
    REG_YMM_HIGH,              // ymm7h
    REG_YMM_HIGH,              // ymm8h
    REG_YMM_HIGH,              // ymm9h
    REG_YMM_HIGH,              // ymm10h
    REG_YMM_HIGH,              // ymm11h
    REG_YMM_HIGH,              // ymm12h
    REG_YMM_HIGH,              // ymm13h
    REG_YMM_HIGH,              // ymm14h
    REG_YMM_HIGH,              // ymm15h
    0,                         // xmm0
    0,                         // xmm1
    0,                         // xmm2
    0,                         // xmm3
    0,                         // xmm4
    0,                         // xmm5
    REG_CALLEE_SAVES,          // xmm6
    REG_CALLEE_SAVES,          // xmm7
    REG_CALLEE_SAVES,          // xmm8
    REG_CALLEE_SAVES,          // xmm9
    REG_CALLEE_SAVES,          // xmm10
    REG_CALLEE_SAVES,          // xmm11
    REG_CALLEE_SAVES,          // xmm12
    REG_CALLEE_SAVES,          // xmm13
    REG_CALLEE_SAVES,          // xmm14
    REG_CALLEE_SAVES,          // xmm15
    0,                         // dxmm0
    0,                         // dxmm1
    0,                         // dxmm2
    0,                         // dxmm3
    0,                         // dxmm4
    0,                         // dxmm5
    REG_CALLEE_SAVES,          // dxmm6
    REG_CALLEE_SAVES,          // dxmm7
    REG_CALLEE_SAVES,          // dxmm8
    REG_CALLEE_SAVES,          // dxmm9
    REG_CALLEE_SAVES,          // dxmm10
    REG_CALLEE_SAVES,          // dxmm11
    REG_CALLEE_SAVES,          // dxmm12
    REG_CALLEE_SAVES,          // dxmm13
    REG_CALLEE_SAVES,          // dxmm14
    REG_CALLEE_SAVES,          // dxmm15
    0,                         // ixmm0
    0,                         // ixmm1
    0,                         // ixmm2
    0,                         // ixmm3
    0,                         // ixmm4
    0,                         // ixmm5
    REG_CALLEE_SAVES,          // ixmm6
    REG_CALLEE_SAVES,          // ixmm7
    REG_CALLEE_SAVES,          // ixmm8
    REG_CALLEE_SAVES,          // ixmm9
    REG_CALLEE_SAVES,          // ixmm10
    REG_CALLEE_SAVES,          // ixmm11
    REG_CALLEE_SAVES,          // ixmm12
    REG_CALLEE_SAVES,          // ixmm13
    REG_CALLEE_SAVES,          // ixmm14
    REG_CALLEE_SAVES,          // ixmm15
    0,                         // xmm0h
    0,                         // xmm1h
    0,                         // xmm2h
    0,                         // xmm3h
    0,                         // xmm4h
    0,                         // xmm5h
    REG_CALLEE_SAVES,          // xmm6h
    REG_CALLEE_SAVES,          // xmm7h
    REG_CALLEE_SAVES,          // xmm8h
    REG_CALLEE_SAVES,          // xmm9h
    REG_CALLEE_SAVES,          // xmm10h
    REG_CALLEE_SAVES,          // xmm11h
    REG_CALLEE_SAVES,          // xmm12h
    REG_CALLEE_SAVES,          // xmm13h
    REG_CALLEE_SAVES,          // xmm14h
    REG_CALLEE_SAVES,          // xmm15h
    0,                         // dxmm0h
    0,                         // dxmm1h
    0,                         // dxmm2h
    0,                         // dxmm3h
    0,                         // dxmm4h
    0,                         // dxmm5h
    REG_CALLEE_SAVES,          // dxmm6h
    REG_CALLEE_SAVES,          // dxmm7h
    REG_CALLEE_SAVES,          // dxmm8h
    REG_CALLEE_SAVES,          // dxmm9h
    REG_CALLEE_SAVES,          // dxmm10h
    REG_CALLEE_SAVES,          // dxmm11h
    REG_CALLEE_SAVES,          // dxmm12h
    REG_CALLEE_SAVES,          // dxmm13h
    REG_CALLEE_SAVES,          // dxmm14h
    REG_CALLEE_SAVES,          // dxmm15h
    0,                         // ixmm0h
    0,                         // ixmm1h
    0,                         // ixmm2h
    0,                         // ixmm3h
    0,                         // ixmm4h
    0,                         // ixmm5h
    REG_CALLEE_SAVES,          // ixmm6h
    REG_CALLEE_SAVES,          // ixmm7h
    REG_CALLEE_SAVES,          // ixmm8h
    REG_CALLEE_SAVES,          // ixmm9h
    REG_CALLEE_SAVES,          // ixmm10h
    REG_CALLEE_SAVES,          // ixmm11h
    REG_CALLEE_SAVES,          // ixmm12h
    REG_CALLEE_SAVES,          // ixmm13h
    REG_CALLEE_SAVES,          // ixmm14h
    REG_CALLEE_SAVES,          // ixmm15h
    0,                         // xmm0l
    0,                         // xmm1l
    0,                         // xmm2l
    0,                         // xmm3l
    0,                         // xmm4l
    0,                         // xmm5l
    REG_CALLEE_SAVES,          // xmm6l
    REG_CALLEE_SAVES,          // xmm7l
    REG_CALLEE_SAVES,          // xmm8l
    REG_CALLEE_SAVES,          // xmm9l
    REG_CALLEE_SAVES,          // xmm10l
    REG_CALLEE_SAVES,          // xmm11l
    REG_CALLEE_SAVES,          // xmm12l
    REG_CALLEE_SAVES,          // xmm13l
    REG_CALLEE_SAVES,          // xmm14l
    REG_CALLEE_SAVES,          // xmm15l
    0,                         // dxmm0l
    0,                         // dxmm1l
    0,                         // dxmm2l
    0,                         // dxmm3l
    0,                         // dxmm4l
    0,                         // dxmm5l
    REG_CALLEE_SAVES,          // dxmm6l
    REG_CALLEE_SAVES,          // dxmm7l
    REG_CALLEE_SAVES,          // dxmm8l
    REG_CALLEE_SAVES,          // dxmm9l
    REG_CALLEE_SAVES,          // dxmm10l
    REG_CALLEE_SAVES,          // dxmm11l
    REG_CALLEE_SAVES,          // dxmm12l
    REG_CALLEE_SAVES,          // dxmm13l
    REG_CALLEE_SAVES,          // dxmm14l
    REG_CALLEE_SAVES,          // dxmm15l
    0,                         // ixmm0l
    0,                         // ixmm1l
    0,                         // ixmm2l
    0,                         // ixmm3l
    0,                         // ixmm4l
    0,                         // ixmm5l
    REG_CALLEE_SAVES,          // ixmm6l
    REG_CALLEE_SAVES,          // ixmm7l
    REG_CALLEE_SAVES,          // ixmm8l
    REG_CALLEE_SAVES,          // ixmm9l
    REG_CALLEE_SAVES,          // ixmm10l
    REG_CALLEE_SAVES,          // ixmm11l
    REG_CALLEE_SAVES,          // ixmm12l
    REG_CALLEE_SAVES,          // ixmm13l
    REG_CALLEE_SAVES,          // ixmm14l
    REG_CALLEE_SAVES,          // ixmm15l
    0,                         // xmm0s
    0,                         // xmm1s
    0,                         // xmm2s
    0,                         // xmm3s
    0,                         // xmm4s
    0,                         // xmm5s
    REG_CALLEE_SAVES,          // xmm6s
    REG_CALLEE_SAVES,          // xmm7s
    REG_CALLEE_SAVES,          // xmm8s
    REG_CALLEE_SAVES,          // xmm9s
    REG_CALLEE_SAVES,          // xmm10s
    REG_CALLEE_SAVES,          // xmm11s
    REG_CALLEE_SAVES,          // xmm12s
    REG_CALLEE_SAVES,          // xmm13s
    REG_CALLEE_SAVES,          // xmm14s
    REG_CALLEE_SAVES,          // xmm15s
    0,                         // ixmm0s
    0,                         // ixmm1s
    0,                         // ixmm2s
    0,                         // ixmm3s
    0,                         // ixmm4s
    0,                         // ixmm5s
    REG_CALLEE_SAVES,          // ixmm6s
    REG_CALLEE_SAVES,          // ixmm7s
    REG_CALLEE_SAVES,          // ixmm8s
    REG_CALLEE_SAVES,          // ixmm9s
    REG_CALLEE_SAVES,          // ixmm10s
    REG_CALLEE_SAVES,          // ixmm11s
    REG_CALLEE_SAVES,          // ixmm12s
    REG_CALLEE_SAVES,          // ixmm13s
    REG_CALLEE_SAVES,          // ixmm14s
    REG_CALLEE_SAVES,          // ixmm15s
    0,                         // fxmm0l
    0,                         // fxmm1l
    0,                         // fxmm2l
    0,                         // fxmm3l
    0,                         // fxmm4l
    0,                         // fxmm5l
    REG_CALLEE_SAVES,          // fxmm6l
    REG_CALLEE_SAVES,          // fxmm7l
    REG_CALLEE_SAVES,          // fxmm8l
    REG_CALLEE_SAVES,          // fxmm9l
    REG_CALLEE_SAVES,          // fxmm10l
    REG_CALLEE_SAVES,          // fxmm11l
    REG_CALLEE_SAVES,          // fxmm12l
    REG_CALLEE_SAVES,          // fxmm13l
    REG_CALLEE_SAVES,          // fxmm14l
    REG_CALLEE_SAVES,          // fxmm15l
    0,                         // fxmm0s
    0,                         // fxmm1s
    0,                         // fxmm2s
    0,                         // fxmm3s
    0,                         // fxmm4s
    0,                         // fxmm5s
    REG_CALLEE_SAVES,          // fxmm6s
    REG_CALLEE_SAVES,          // fxmm7s
    REG_CALLEE_SAVES,          // fxmm8s
    REG_CALLEE_SAVES,          // fxmm9s
    REG_CALLEE_SAVES,          // fxmm10s
    REG_CALLEE_SAVES,          // fxmm11s
    REG_CALLEE_SAVES,          // fxmm12s
    REG_CALLEE_SAVES,          // fxmm13s
    REG_CALLEE_SAVES,          // fxmm14s
    REG_CALLEE_SAVES,          // fxmm15s
    REG_NOT_ALLOCATED,         // mxcsr
    REG_NOT_ALLOCATED,         // cc
    REG_NOT_ALLOCATED,         // cc_sozp
    REG_NOT_ALLOCATED,         // cc_soz
    REG_NOT_ALLOCATED,         // cc_so
    REG_NOT_ALLOCATED,         // cc_sf
    REG_NOT_ALLOCATED,         // cc_of
    REG_NOT_ALLOCATED,         // cc_pf
    REG_NOT_ALLOCATED,         // cc_zc
    REG_NOT_ALLOCATED,         // cc_zf
    REG_NOT_ALLOCATED,         // cc_cf
    REG_NOT_ALLOCATED,         // fcc
};
