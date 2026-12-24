// mdmisc.obj, finlower.obj and lower.obj: operand replacement and call-return lowering.
#include "tuple.h"

struct tagSYM {
    char pad_0[8];
    unsigned char field_8;          // 8
    char pad_9;
    unsigned char field_a;          // a
    char pad_b;
    tagSYM *field_c;                // c
    char pad_10[8];
    void *field_18;                 // 18
    char pad_1c[4];
    unsigned long field_20;         // 20
    char pad_24[4];
    tagSYM *field_28;               // 28
};

enum { KIND_SYM = 0xc };

extern const __int64 Opcode_dope[];
extern __declspec(thread) tagSYM *tls_113f4;
extern __declspec(thread) int tls_dd08;

int __fastcall LoMdCanReplaceRegWithReg(Tuple *a, Tuple *b);

// @ 0x10075230 open 82%
int __fastcall MdmCanReplaceOperandWithReg(Tuple *t, Tuple *op, tagSYM *sym)
{
    unsigned opcode = t->opcode;
    if (opcode >= 0x529 && (opcode <= 0x52a || opcode == 0x577))
        return 0;
    if (t->kind == 0xe)
        return 0;
    if (t->kind == 0xc && (Opcode_dope[opcode] & 0x40)) {
        Tuple *dst = t->dst;
        if (dst && dst->kind == KIND_REG && dst->reg->field_c == op->reg->field_c)
            return 0;
    }
    switch (opcode) {
    // ret0
    case 0x16: case 0x17: case 0x19: case 0x1a: case 0x1b: case 0x1d: case 0x1e: case 0x1f: 
    case 0x4f: case 0x56: case 0x59: case 0x70: case 0x71: case 0x76: case 0x7e: case 0x80: 
    case 0x81: case 0xf3: case 0xf4: case 0xf8: case 0xf9: case 0xfa: case 0x101: case 0x102: 
    case 0x11f: case 0x120: case 0x121: case 0x122: case 0x123: case 0x125: case 0x126: 
    case 0x127: case 0x128: case 0x13a: case 0x141: case 0x153: case 0x158: case 0x163: 
    case 0x168: case 0x170: case 0x171: case 0x1d4: case 0x1d5: case 0x1fe: case 0x204: 
    case 0x205: case 0x206: case 0x207: case 0x208: case 0x209: case 0x20a: case 0x20b: 
    case 0x20c: case 0x20d: case 0x20e: case 0x20f: case 0x210: case 0x211: case 0x212: 
    case 0x21c: case 0x220: case 0x221: case 0x223: case 0x224: case 0x225: case 0x29c: 
    case 0x2af: case 0x2b0: case 0x2b1: case 0x2b2: case 0x2b3: case 0x2c4: case 0x2c5: 
    case 0x2c6: case 0x2c7: case 0x2c8: case 0x2c9: case 0x2ca: case 0x2cb: case 0x2cc: 
    case 0x46f: case 0x470: case 0x4e9: case 0x4ea: case 0x4eb: case 0x4ec: case 0x4ed: 
    case 0x4ee: 
        return 0;
    // X
    case 0x13b: 
        {
            Tuple *dst = t->dst;
            if (dst->kind == 6 && dst->opcode == 0x504)
                return 0;
            if (t->src->kind == 6 && t->src->opcode == 0x504)
                return 0;
        }
        break;
    // t64
    case 0x2: case 0x3: case 0xa: case 0x32: case 0x16d: case 0x21b: case 0x29e: case 0x2a4: 
    case 0x2b5: 
        {
            if (op->reg->field_c != (tagSYM *)((char *)tls_113f4 + 0x64))
                return 1;
            Tuple *s = t->src->next;
            if (s->kind == 7)
                return 0;
            return tls_dd08 != 0;
        }
    // tc8
    case 0x200: case 0x203: case 0x215: case 0x216: case 0x21a: case 0x288: case 0x289: 
    case 0x28a: case 0x28b: 
        return op->reg->field_c != (tagSYM *)((char *)tls_113f4 + 0xc8);
    // P244
    case 0x243: case 0x244: case 0x24c: 
        return t->src->next->next != op;
    // P4e1
    case 0x4e1: 
        return op != t->src->next;
    // S
    case 0x472: case 0x473: 
        return op == t->src;
    default:
        break;    }
    return LoMdCanReplaceRegWithReg(t, t);
}

// ---- lower.obj ----

// The thread-local state lower.obj reads, and the register tables in it.
struct TlsLower {
    char pad_0[0x850];
    void *opts;                    // 850
    char pad_854[0xdcf4 - 0x854];
    int field_dcf4;                // dcf4
    char pad_dcf8[0x113f4 - 0xdcf8];
    char *regs;                    // 113f4
};
extern __declspec(thread) TlsLower tls_0;
extern int FWvmSafe;
extern TupleType g_103fa6fc;
extern TupleType g_103fa7d0;
extern TupleType g_103fa7a8;

__int64 __fastcall our_abs64(__int64 v);
Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
tagSYM *__fastcall RegGetSubReg(tagSYM *base, int a, int b);
__int64 __fastcall allshl(__int64 v, unsigned shift);
__int64 __fastcall log2_64(__int64 v);
tagSYMBOL *__fastcall newlabel();
tagSYM *__fastcall SymMakeEquiv(tagSYM *s, TupleType type, unsigned long a, long b);

// @ 0x1014d5f0 open 80% other: the abs-value dispatch, the sub-register construction and the power-of-two mask are
// reconstructed, but the profile's block order and several of the rare rewrite branches are not.
Tuple *__fastcall LoDivOrRemByPow2(Tuple *t)
{
    int flag = 0;
    if (tls_0.field_dcf4 && !FWvmSafe)
        flag = 1;

    Tuple *src = t->src;
    Tuple *value = src->next;
    TupleType type = t->type;
    int isInt = type.BaseType() == 1;
    __int64 abs = our_abs64(*(__int64 *)((char *)value + 0x28));
    int lo = (int)abs;
    int hi = (int)(abs >> 32);

    if (lo == 2 && hi == 0) {
        if (t->opcode == 0x536)
            return 0;
    } else if (lo == 1 && hi == 0) {
        if (t->opcode == 0x536) {
            Tuple::MakeUnary(0x13b, type, t->dst, src, Tuple::InsertBefore, t);
            Tuple *c = Tuple::MakeIntConst(type, 0);
            return Tuple::MakeUnary(0x13b, type, t->dst->next, c, Tuple::InsertBefore, t);
        }
        if (t->opcode == 0x534)
            return Tuple::MakeUnary(0x13b, type, t->dst, src, Tuple::InsertBefore, t);
    }
    if (!isInt)
        return 0;

    unsigned size = type.bits & 0xfff;
    if (flag && t->opcode == 0x535 && size <= 4) {
        // The signed-division-by-power-of-two mask, built from |divisor| - 1.
        Tuple *tmp = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(0x13b, type, tmp, src, Tuple::InsertBefore, t);
        --abs;
        int shift = (int)size * 8 - 1;
        Tuple *mask = Tuple::MakeIntConst(type, (1i64 << shift) | (unsigned)abs);
        Tuple *bin = Tuple::MakeBinary(0xa, type, tmp, tmp, mask, Tuple::InsertBefore, t);
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple *reg = Tuple::MakeTmpReg(g_103fa6fc);
        reg->reg = (tagSYM *)(tls_0.regs + 0x89e4);
        reg->sym->field_18 = bin;
        Tuple::AppendDst(bin, reg);
        Tuple::MakeBranch(0xff, 6, (Tuple *)reg->sym->field_18, reg, label, Tuple::InsertBefore, t);
        Tuple *one = Tuple::MakeIntConst(type, 1);
        Tuple::MakeBinary(0x29e, type, tmp, tmp, one, Tuple::InsertBefore, t);
        unsigned notLo = ~(unsigned)abs;
        unsigned notHi = ~(unsigned)hi;
        Tuple *c2 = Tuple::MakeIntConst(type, ((__int64)notHi << 32) | notLo);
        Tuple::MakeBinary(0x16d, type, tmp, tmp, c2, Tuple::InsertBefore, t);
        Tuple *one2 = Tuple::MakeIntConst(type, 1);
        Tuple::MakeBinary(3, type, tmp, tmp, one2, Tuple::InsertBefore, t);
        Tuple::InsertBefore(t, label);
        return Tuple::MakeUnary(0x13b, type, t->dst, tmp, Tuple::InsertBefore, t);
    }

    Tuple *tmp2 = 0;
    if (size <= 2) {
        // A narrow type: build the divisor from the physical sub-register tables.
        Tuple *tmp = LoMakeTmpVarReg(g_103fa7d0);
        tagSYM *r = (tagSYM *)(tls_0.regs + 0xce4);
        tmp->reg = r;
        Tuple::MakeUnary(0x19, g_103fa7d0, tmp, src, Tuple::InsertBefore, t);
        tagSYM *sym = tmp->sym;
        tagSYM *eq = SymMakeEquiv(sym, g_103fa7a8, 0, 1);
        Tuple *reg = Tuple::MakeReg(0x4fb, g_103fa7a8, eq, eq);
        tmp2 = reg;
        tagSYM *eq2 = SymMakeEquiv(sym, g_103fa7a8, 1, 1);
        Tuple::MakeReg(0x4fb, g_103fa7a8, eq2, eq2);
        src = (Tuple *)eq2;
    } else {
        // The wide path: two temp registers, the high one holding the shifted-in sign bits.
        Tuple *tmp = LoMakeTmpVarReg(type);
        tmp->reg = RegGetSubReg((tagSYM *)(tls_0.regs + 0x64), (int)size * 8, 0);
        Tuple *u = Tuple::MakeUnary(size == 2 ? 0x70 : 0x11a, type, tmp, src, Tuple::InsertBefore, t);
        tmp2 = LoMakeTmpVarReg(type);
        tmp2->reg = RegGetSubReg((tagSYM *)(tls_0.regs + 0x12c), (int)size * 8, 0);
        Tuple::AppendDst(u, tmp2);

        Tuple *x = tmp;
        int ten = 1;
        if (lo == 2 && hi == 0) {
            if (t->opcode == 0x535) {
                Tuple *one = Tuple::MakeIntConst(type, 1);
                Tuple::MakeBinary(0xa, type, x, x, one, Tuple::InsertBefore, t);
                Tuple::MakeBinary(0x2b5, type, x, x, tmp2, Tuple::InsertBefore, t);
            } else {
                Tuple::MakeBinary(0x29e, type, x, x, tmp2, Tuple::InsertBefore, t);
            }
        } else {
            Tuple *sub = Tuple::MakeIntConst(type, abs - 1);
            Tuple::MakeBinary(0xa, type, tmp2, tmp2, sub, Tuple::InsertBefore, t);
            Tuple::MakeBinary(3, type, x, x, tmp2, Tuple::InsertBefore, t);
            ten = (int)(log2_64(abs) >> 32);
        }
        Tuple *pad18;
        for (;;) {
            if (t->opcode == 0x536) {
                Tuple *tmp3 = LoMakeTmpVarReg(type);
                Tuple::MakeUnary(0x13b, type, tmp3, x, Tuple::InsertBefore, t);
            }
            pad18 = x;
            if (t->opcode != 0x534) {
                if (hi == 0 && (unsigned)lo <= 2) {
                    Tuple::MakeBinary(0x29e, type, x, x, tmp2, Tuple::InsertBefore, t);
                } else {
                    Tuple *sub = Tuple::MakeIntConst(type, abs - 1);
                    Tuple::MakeBinary(0xa, type, tmp2, tmp2, sub, Tuple::InsertBefore, t);
                    Tuple::MakeBinary(3, type, x, x, tmp2, Tuple::InsertBefore, t);
                    ten = (int)(log2_64(abs) >> 32);
                    continue;
                }
            }
            if (t->opcode != 0x535) {
                Tuple *c = Tuple::MakeIntConst(type, ten);
                Tuple::MakeBinary(0x21a, type, pad18, pad18, c, Tuple::InsertBefore, t);
            }
            if (hi < 0 || lo < 0)
                Tuple::MakeUnary(0x169, type, pad18, pad18, Tuple::InsertBefore, t);
            break;
        }
        if (t->opcode == 0x536)
            Tuple::MakeUnary(0x13b, type, t->dst->next, pad18, Tuple::InsertBefore, t);
        return Tuple::MakeUnary(0x13b, type, t->dst, pad18, Tuple::InsertBefore, t);
    }
    (void)tmp2;
    (void)&allshl;
    return 0;
}
