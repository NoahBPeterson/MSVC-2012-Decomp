// build: /Zc:wchar_t-
// globlopt functions reconstructed from 17.00.61030: LoptCalcBinary, LoptFinishLoopCount,
// LoptGenAddressModeExpression, LoptCanonInductionVariables.
//
// The layouts are the offsets read off the disassembly; each class declares only what the
// functions of this file touch.

#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

enum tagMEMPOOL { MP_HEAP = 0 };

enum TyBaseType { TB_2 = 2, TB_6 = 6 };
enum TyFEAlign { ALIGN_FFF = 0xfff };

struct tagSYM;
struct tagBLOCK;
struct tagLOOP;
struct tagBV;
struct LoptSymUse;

class TupleType {
public:
    unsigned bits;                                              // 0x00
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align)
    {
        Init(base, size, align);
    }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    int IsCompatibleWith(TupleType other) const;
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple;

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    unsigned char field_e;              // 0x0e
    unsigned char condition;            // 0x0f
    TupleType type;                     // 0x10
    int field_14;                       // 0x14
    union { Tuple *prev; void *field_18; };  // 0x18
    union { void *field_1c; unsigned operandFlags; }; // 0x1c
    unsigned short line;                // 0x20
    unsigned short field_22;            // 0x22
    union { tagSYM *sym; int field_24; };    // 0x24
    union {
        struct { unsigned field_28; unsigned field_2c; };
        __int64 val64;         // 0x28
    };
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34

    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                          InsertFn insert, Tuple *where);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
    static tagBLOCK *__fastcall FindBlock(Tuple *t);
    static void __fastcall SwapSrcs(Tuple *t);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *__fastcall MakeHshBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                          InsertFn insert, Tuple *where);
    static Tuple *__fastcall MakeHshUnary(unsigned long opcode, TupleType type, Tuple *a,
                                         InsertFn insert, Tuple *where);
    static int __fastcall HasVolatile(Tuple *t);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *__fastcall Volatilize(Tuple *t, int a);
};

struct LoptSymUse {
    int field_0;                        // 0x00
    Tuple *add;                         // 0x04
};

struct tagSYM {
    unsigned bits;                      // 0x00
    void *field_4;                      // 0x04
    unsigned short field_8;             // 0x08
    unsigned char field_a;              // 0x0a
    unsigned char field_b;              // 0x0b
    union { tagSYM *field_c; void *ptr_c; }; // 0x0c
    union { int field_10; tagSYM *link_10; }; // 0x10
    void *field_14;                     // 0x14
    union { int field_18; void *ptr_18; };   // 0x18
    char field_1c[4];                   // 0x1c
    unsigned field_20;                  // 0x20
    union { tagSYM *field_24; unsigned u24; }; // 0x24
    int field_28;                       // 0x28
    char field_2c[0x30];                // 0x2c..0x5b
    union { LoptSymUse *uses; void *field_5c; }; // 0x5c
};

struct tagBVNode {
    unsigned key;                       // 0x00
    unsigned __int64 words;             // 0x04
    tagBVNode *next;                    // 0x0c
};

struct tagBV {
    tagBVNode *root;                    // 0x00
};

struct tagBLOCK {
    tagBLOCK *next;                     // 0x00
    void *field_4;                      // 0x04
    void *field_8;                      // 0x08
    void *field_c;                      // 0x0c
    void *field_10;                     // 0x10
    void *field_14;                     // 0x14
    void *field_18;                     // 0x18
    Tuple *first;                       // 0x1c
    Tuple *last;                        // 0x20
    char field_24[0x78];                 // 0x24..0x9b
    tagBV *field_9c;                    // 0x9c
    char field_a0[0xc];                 // 0xa0..0xab
    tagLOOP *owner;                     // 0xac
    char field_b0[8];                   // 0xb0..0xb7
    unsigned long field_b8;             // 0xb8
};

struct tagLOOP {
    char pad_0[0x14];                   // 0x00
    union { tagBLOCK *firstBlock; void *field_14; }; // 0x14
    union { tagBLOCK *lastBlock; tagBLOCK **endBlock; }; // 0x18
};

// The thread block, seen from offset 8 (the `add eax, 8` in the original).
struct LoptTls {
    char pad_0[0xdd84];                 // 0x00..0xdd83
    tagBV *bv_dd84;                     // 0xdd84 (tls 0xdd8c)
    char pad_dd88[0xdde0 - 0xdd88];     // 0xdd88..0xdddf
    Tuple *calcList;                    // 0xdde0 (tls 0xdde8)
};
extern __declspec(thread) LoptTls tls_8;

extern const unsigned __int64 BIT_masks[];  // ?BIT_masks@@3QB_KB

void __fastcall LoptCalcClear();
void __fastcall LoptChangeLeafType(Tuple *t, TupleType type);
Tuple *__fastcall SduReplicatePureTree(tagSYM *sym, Tuple **a, Tuple **b);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *t);
Tuple *__fastcall OptInstrExpr(Tuple *t);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
unsigned long __fastcall MapOpcode(unsigned long opcode);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
unsigned char __fastcall GoptInstrDominates(Tuple *a, Tuple *b);
Tuple *__fastcall LoptGetInitValue(Tuple *t, tagLOOP *loop);
void __fastcall LoptCalcDirectionAndStep(unsigned char *dir, unsigned char *step,
                                         Tuple **out, Tuple *a, Tuple *b, tagLOOP *loop);
int __fastcall LoptOverflowIV(Tuple *a, Tuple *b, Tuple *c, tagLOOP *loop,
                             unsigned char dir, unsigned char step, Tuple *out);
Tuple *__fastcall LoptCalcLoopLength(tagLOOP *loop, Tuple *a, Tuple *b, Tuple *c,
                                     unsigned char d, Tuple *e);
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);
Tuple *__fastcall LoptGenAddressModeExpressionCommon(Tuple *a, Tuple *b, TupleType type);
void __fastcall LoptUpdateUseInAddressMode(Tuple *a, Tuple *b, Tuple *c);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b,
                                        unsigned char c, unsigned char d);

CHECKED_READ(sym)
CHECKED_READ(next)
CHECKED_READ(dst)

static __forceinline tagSYM *Read_c(tagSYM *s)
{
    __assume(s != 0);
    return s->field_c;
}

static __forceinline tagSYM *SymOf(Tuple *t)
{
    tagSYM *sym = t->sym;
    __assume(t != 0);
    return sym;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    _ReadWriteBarrier();
    return kind;
}

// @ 0x10160c60 forced 0,1,2,7,8,9,10,11,12,13,15,16,25,17,18,19,20,21,22,23,24,3,4,5/6,14; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad; reg _type$2 ecx
Tuple *__fastcall LoptCalcBinary(Tuple *a, Tuple *b, unsigned long op)
{
    LoptCalcClear();
    LoptTls *tls = &tls_8;
    __assume(tls != 0);
    Tuple *calc = tls->calcList;
    Tuple *ca = Tuple::Copy(a, MP_HEAP);
    Tuple *cb = Tuple::Copy(b, MP_HEAP);
    TupleType type = ca->type;
    if (type.BaseType() == 6 || type.BaseType() == 7) {
        type = cb->type;
        if (type.BaseType() == 6 || type.BaseType() == 7) {
            type = TupleType((TyBaseType)2, (unsigned short)(ca->type.bits & 0xfff), (TyFEAlign)0xfff);
            LoptChangeLeafType(ca, type);
            LoptChangeLeafType(cb, type);
        } else {
            LoptChangeLeafType(ca, type);
        }
    } else {
        LoptChangeLeafType(cb, type);
    }
    TupleType leafType = ca->type;
    Tuple *t = Tuple::MakeTmpBinary(op, leafType, ca, cb, Tuple::InsertBefore, calc);
    {
    Tuple *list;
    Tuple *last;
    SduReplicatePureTree(Read_sym(Read_dst(t)), &list, &last);
    LoptCalcClear();
    Tuple *next;
    for (Tuple *p = list; p; p = next) {
        next = p->next;
        Tuple::InsertBefore(calc, p);
    }
    }
    Tuple *instr = calc->prev;
    for (Tuple *leaf = instr->src; leaf; leaf = leaf->next)
        LoptChangeLeafType(leaf, leafType);
    Tuple *dst = instr->dst;
    if (SymOf(dst)->field_c->field_10) {
        _ReadWriteBarrier();
        SymSetSyDef(dst->sym, 0);
    } else {
        _ReadWriteBarrier();
        dst->sym->field_18 = 0;
    }
    OptInstrExpr(instr);
    Tuple *result = calc->prev;
    if (result->opcode == 0x52d) {
        Tuple *src = result->src;
        if (src->kind == 7 && KindOf(Read_next(src)) == 3) {
            __int64 v = Read_next(src)->sym->field_28;
            if (v >= src->val64) {
                __int64 delta = v - src->val64;
                if (delta == (__int64)(int)delta) {
                    TupleType tt((TyBaseType)6, 0, (TyFEAlign)0xfff);
                    tagSYM *base = Read_next(src)->sym->field_c;
                    tagSYM *equiv = SymMakeEquiv(base, tt, 0, (long)delta);
                    Tuple::RemoveSrc(result, result->src);
                    result->opcode = MapOpcode(0x516);
                    result->src->sym = equiv;
                }
            }
        }
    }
    return result;
}

Tuple *__fastcall LoptFinishLoopCount(tagLOOP *loop, Tuple *a, Tuple *b, Tuple *c, Tuple *d, unsigned char *e);

// @ 0x1019fbe0 forced 0,1,12,16,17,19,20,25,21,22,11,2,4,5,7,9,10,13,15,24,8,14/3,6,18,23
Tuple *__fastcall LoptGenAddressModeExpression(Tuple *a, Tuple *b)
{
    Tuple *src;
    switch (b->opcode) {
    case 0x4fe: {
        src = b->src;
        TupleType type = src->type;
        Tuple *t = LoptGenAddressModeExpressionCommon(a, b, type);
        if (t) {
            Tuple *r = Tuple::MakeHshBinary(0x52c, type, src, t, Tuple::InsertBefore, a);
            LoptUpdateUseInAddressMode(a, r, src);
            if (src->operandFlags & 0x100)
                Tuple::Volatilize(r, 0);
            src = r->dst;
        }
        break;
    }
    case 0x4ff: {
        Tuple *left = b->src;
        Tuple *right = b->dst;
        TupleType type = right->type;
        Tuple *t = LoptGenAddressModeExpressionCommon(a, b, type);
        if (t) {
            Tuple *r = Tuple::MakeHshBinary(0x52c, type, left, t, Tuple::InsertBefore, a);
            LoptUpdateUseInAddressMode(a, r, left);
            if (left->operandFlags & 0x100)
                Tuple::Volatilize(r, 0);
            left = r->dst;
        }
        unsigned n = b->operandFlags & 0xf;
        if (n > 0) {
            Tuple *r = Tuple::MakeHshBinary(0x52e, type, right,
                                            Tuple::MakeIntConst(type, (__int64)1 << n), Tuple::InsertBefore, a);
            LoptUpdateUseInAddressMode(a, r, right);
            if (Tuple::HasVolatile(right))
                Tuple::Volatilize(r, 0);
            right = r->dst;
        }
        Tuple *r = Tuple::MakeHshBinary(0x52c, type, right, left, Tuple::InsertBefore, a);
        LoptUpdateUseInAddressMode(a, r, right);
        LoptUpdateUseInAddressMode(a, r, left);
        src = r->dst;
        break;
    }
    case 0x501: {
        Tuple *dst = b->dst;
        TupleType type = dst->type;
        Tuple *t = LoptGenAddressModeExpressionCommon(a, b, type);
        Tuple *r = 0;
        unsigned n = b->operandFlags & 0xf;
        if (n > 0) {
            r = Tuple::MakeHshBinary(0x52e, type, dst,
                                     Tuple::MakeIntConst(type, (__int64)1 << n), Tuple::InsertBefore, a);
            LoptUpdateUseInAddressMode(a, r, dst);
            if (dst->operandFlags & 0x100)
                Tuple::Volatilize(r, 0);
            dst = r->dst;
        }
        if (t) {
            r = Tuple::MakeHshBinary(0x52c, type, dst, t, Tuple::InsertBefore, a);
            LoptUpdateUseInAddressMode(a, r, dst);
        }
        src = r->dst;
        break;
    }
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globlopt.c", 0x3121);
    }
    return Tuple::Copy(src, MP_HEAP);
}

unsigned char __fastcall LoptCanonInductionVariables(tagLOOP *loop);

