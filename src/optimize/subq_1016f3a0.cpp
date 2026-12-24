// @ 0x1016f3a0 forced 0,1,2,3,4,5,8,9,10,19,20,11,12,13,14,15,22,30,31,32,34,35,36,37,38,41,16,27,28,29,45,46,47,57,49,50,51,33,43,21/17,18,6,7,48,52,53,54,56,55,23,24,25,26,42,39,44,40; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; speed off; counts entry=1000000000 fill; frame align pad
// build: ltcg
// OptFoldShifts: folds a shift of a multiply/shift by a constant.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYM {
    char field_0[8];
    unsigned char storage;              // 0x08
};
struct tagBLOCK;

enum TyBaseType { TY_BASE_CHAR = 1, TY_BASE_INT = 2 };
enum TyFEAlign { TY_FE_ALIGN_UNKNOWN = 0 };

class TupleType {
public:
    unsigned bits;                      // size in bytes: 12 bits, then the base type: 5 bits
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    __forceinline TyBaseType BaseType() const { return (TyBaseType)((bits >> 12) & 0x1f); }
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    __forceinline int IsInteger() const 
    {
        int mask = (1 << BaseType()) & 0x1e;
        if (!mask)
            return 0;
        return mask;
    }
    static bool EquivType(const TupleType &, const TupleType &);
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple {
public:
    void *field_0;
    Tuple *next;                        // 0x04
    unsigned long opcode;               // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;                        // 0x18
    tagBLOCK *block;                    // 0x1c
    int line;                           // 0x20
    union { tagSYM *sym; unsigned char mark; };              // 0x24
    __int64 iconst;                     // 0x28
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    int field_38;
    unsigned char field_3c;             // 0x3c
    static __int64 FixIval(__int64, TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void DetachInstrMemRefRegs(Tuple *);
    static void Free(Tuple *);
};

Tuple *OptInsertConvert(Tuple *, Tuple *, TupleType);
__int64 OptLog2(unsigned __int64);

// The mask is kept in a local and returned by value: that keeps the `and` (docs/codegen.md).
static __forceinline int KindIn(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsLeaf(Tuple *t) { return KindIn(t, 0xffe); }

unsigned long MapOpcode(unsigned long);
Tuple *OptLiftSrc(Tuple *, Tuple *);
Tuple *OptIdentityCst(unsigned long, TupleType);
__int64 OptAndMask(Tuple *);
void OptModifyAddr(Tuple *, int size, long offset);

enum {
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPSHR = 0x537,
};
enum { TK_ICONST = 7 };

// As in optimize/isdataref.cpp. It stands here because the whole-program link knows that it leaves ecx alone.
__declspec(noinline) int OptIsDataRef(Tuple *t)
{
    if (t->kind == 6)
        return 1;
    if (t->kind == 2 && t->sym->storage != 4 && t->sym->storage != 3 && t->sym->storage != 5 && t->sym->storage != 6)
        return 1;
    return 0;
}
static __forceinline Tuple *SrcOf(Tuple *t) { Tuple *src = t->src; __assume(t != 0); return src; }

Tuple *OptFoldShifts(Tuple *c, Tuple *cp, Tuple *t, Tuple *parent)
{
    if (t->opcode != OPSHR && c->opcode == OPMUL) {
        for (Tuple *p = c->src; p; p = p->next) {
            Tuple *r = OptFoldShifts(p, c, t, parent);
            if (r)
                return r;
        }
        return 0;
    }
    if (c->opcode != (t->opcode == OPSHR ? OPSHL : OPSHR))
        return 0;
    Tuple *src = c->src;
    Tuple *sh = src->next;
    if (sh->kind != TK_ICONST)
        return 0;
    __int64 cv = sh->iconst;
    Tuple *k = t->src;
    while (k && k->kind != TK_ICONST)
        k = k->next;
    __int64 tv = k->iconst;
    if (tv < 0)
        return 0;
    if (t->opcode == OPSHR) {
        TupleType type = t->type;
        if (type.BaseType() == TY_BASE_CHAR) {
            __int64 bytes = tv / 8;
            if (tv % 8)
                return 0;
            int size = type.Size() - (int)bytes;
            if (size <= 0)
                return 0;
            if (size & (size - 1))
                return 0;
            int bits = (int)tv - (int)cv;
            if (bits > 0) {
                _ReadWriteBarrier();        // keeps the two bounds from becoming one unsigned compare
                if (bits < 64) {
                int offset = bits / 8;
                if (bits % 8 == 0 && OptIsDataRef(src) && (size == 1 || bits == 2)) {    // bits, not size, in the original
                    cv = tv;
                    OptModifyAddr(src, size, offset);
                }
                }
            }
            if (tv != cv)
                return 0;
            Tuple::RemoveSrc(t, t->src->next);
            t = OptLiftSrc(t, parent);
            Tuple::RemoveSrc(t, t->src->next);
            t = OptLiftSrc(t, parent);
            t = OptInsertConvert(t, parent, TupleType(t->type.BaseType(), size, TY_FE_ALIGN_UNKNOWN));
            return OptInsertConvert(t, parent, type);
        }
    }
    __int64 mask = OptAndMask(c);
    if (t->opcode == OPMUL) {
        if (OptLog2(tv & -tv) < cv)
            return 0;
        k->iconst = Tuple::FixIval(tv >> cv, k->type);
    } else {
        __int64 diff = cv - tv >= 0 ? cv - tv : tv - cv;
        if (cv > tv)
            t->opcode = MapOpcode(c->opcode);
        k->iconst = Tuple::FixIval(diff, k->type);
    }
    sh->iconst = Tuple::FixIval(mask, c->type);
    sh->type = c->type;
    c->opcode = MapOpcode(OPAND);
    if (cp) {
        Tuple::UnlinkSrc(cp, c);
        Tuple *n = Tuple::MakeTmpUnary(t->opcode, t->type, c, 0, 0);
        if (!IsLeaf(n)) {
            Tuple::DetachInstrMemRefRegs(n);
            n->mark = 2;
        }
        Tuple::UnlinkSrc(t, cp);
        Tuple *rest = SrcOf(t);
        n->src->next = rest;
        Tuple::AppendSrc(cp, n);
        t->src = cp;
        Tuple::AppendSrc(t, OptIdentityCst(t->opcode, t->type));
    }
    return t;
}
