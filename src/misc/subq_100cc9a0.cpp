// build: ltcg /Ob1
// ExtractSubreg (misc.obj): an instruction reads a symbol that lies inside another one whose vector register is still
// loaded. The value is taken out of that register instead of memory.
enum TyBaseType { TyVector4 = 0xc, TyVector8 = 0xd, TyVector16 = 0xe };
enum TyFEAlign { TyAlignDefault = 0 };
class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, 12..16: the base type
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, TyAlignDefault); }
    static bool EquivType(const TupleType &a, const TupleType &b);
    __forceinline unsigned Base() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

// The whole-program link knows that Init does not keep the object's address. The real body (tupleType/init.cpp).
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}

struct RegInfo { unsigned long id; };
struct tagSYM {
    TupleType type;                 // 0x00
    char field_4[8];
    tagSYM *base;                   // 0x0c: the first of the symbols that share storage
    tagSYM *nextEquiv;              // 0x10
    char field_14[0x10];
    int size;                       // 0x24
    int offset;                     // 0x28
    char field_2c[0xc];
    RegInfo *regInfo;               // 0x38
    tagSYM *replacement;            // 0x3c
};
struct tagBV;

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[2];
    TupleType type;                 // 0x10
    char field_14[0x10];
    tagSYM *sym;                    // 0x24
    char field_28[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *MakeReg(unsigned long reg, TupleType type, tagSYM *sym, tagSYM *phys);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBinary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src1, Tuple *src2,
                             void (*insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *with);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
};

struct Target {
    char field_0[0x363];
    unsigned char sse41;            // 0x363
    unsigned char avx;              // 0x364
};
struct ThreadState {
    char field_8[0x848];
    Target *target;                 // 0x848
    char field_84c[0xdf2c - 0x84c];
    char noreg[1];                  // 0xdf2c: a tagSYM
};
// The thread's block, defined here so that this file's own link gives the state its real place, 8 bytes in.
struct ThreadBlock { char field_0[8]; ThreadState state; };
__declspec(thread) ThreadBlock tls_0;

extern const TupleType g_103e7370, g_103e736c, g_103e7368;     // the 16-byte vector types
extern const TupleType g_103e8184, g_103e8188, g_103e818c;     // the same in this object
extern const TupleType g_103e8198;
extern TupleType g_103e8168;                 // int, and a byte

unsigned long LoMoveOpcode(TupleType type);
unsigned long LoMOVorLEA(Tuple *leaf);
unsigned long MapOpcode(unsigned long opcode);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void SbvClrBit(tagBV *bv, unsigned long bit);

#include "accessors.h"
CHECKED_READ(size)
CHECKED_READ(offset)

// The mask in a local, returned by value, keeps the full-width `and eax, 0x1e` of the original (docs/codegen.md).
static __forceinline int IsInt(const TupleType &type)
{
    int mask = (1 << type.Base()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char HasSse41(ThreadState *state)
{
    unsigned char has = state->target->sse41;
    __assume(state != 0);
    return has;
}

static __forceinline unsigned char HasAvx(ThreadState *state)
{
    unsigned char has = state->target->avx;
    __assume(state != 0);
    return has;
}

static __forceinline int End(const tagSYM *p) { __assume(p != 0); return p->offset + p->size; }
// Takes the address of the thread's state itself, so that the state is addressed twice, as in the original.
static __forceinline tagSYM *NoReg() { ThreadState *state = &tls_0.state; return (tagSYM *)state->noreg; }

static __forceinline bool IsShortVector(const TupleType &type)
{
    return (type.Base() == TyVector4 && type.Size() <= 16) || (type.Base() == TyVector8 && type.Size() <= 16) ||
           (type.Base() == TyVector16 && type.Size() <= 16);
}

// The instruction becomes a move of the register's low part.
static __forceinline void LoadLowPart(Tuple *t, Tuple *leaf, Tuple *value, TyBaseType base, int size)
{
    TupleType part(base, (unsigned short)size);
    Tuple::ReplaceSrc(t, leaf, value);
    Tuple::ChangeLeafType(t->src, part);
    t->opcode = MapOpcode(LoMOVorLEA(t->src));
}

// @ 0x100cc9a0 forced 0,1,2,3,4,20,5,22,6,8,9,11,12,13,14,15,16,25,49,50,51,52,53,59,60,61,27,10,17,18,31,32,33,34,40,46,41,48,42,43~,45,44,28,29,30,35,36,37,38,24,26,19,47,54,86,87,88,92,77,80,79,68,65,55,56,57,89,90,62,63,64,93,66,67,21,7,73,76,75,39,23,74,78/81,82,83,84,85,91,94,95,69,70,71,72,58,96; lines docs/forced/100cc9a0.txt
void ExtractSubreg(Tuple *t, tagBV *available, tagBV *pending)
{
    Tuple *leaf = t->src;
    const TupleType &type = leaf->type;
    if (!(TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
          TupleType::EquivType(type, g_103e7368) || IsShortVector(type) || IsInt(type) || type.Base() == 5))
        return;
    if (leaf->kind != 2)
        return;

    int size = type.Size();
    tagSYM *sym = leaf->sym;
    if (sym->replacement)
        sym = sym->replacement;
    for (tagSYM *equiv = sym->base; equiv; equiv = equiv->nextEquiv) {
        tagSYM *whole = equiv->replacement;
        if (!whole)
            whole = equiv;
        if (whole->size < 16)
            continue;
        if (!(TupleType::EquivType(whole->type, g_103e8184) || TupleType::EquivType(whole->type, g_103e8188) ||
              TupleType::EquivType(whole->type, g_103e818c) || IsShortVector(whole->type)))
            continue;
        if (Read_size(whole) <= sym->size || Read_offset(whole) > Read_offset(sym) || End(whole) < End(sym))
            continue;
        int delta = sym->offset - whole->offset;
        if (delta % size != 0 || !SbvTestBit(available, whole->regInfo->id))
            continue;

        TyBaseType base = TyVector16;
        if (!IsInt(t->type)) {
            if (size >= 16)
                base = (TyBaseType)type.Base();
            else
                base = size == 8 ? TyVector8 : TyVector4;
        }

        ThreadState *state;
        Tuple *value, *reg;
        TupleType vector;
        if (whole->size > 16) {
            if (delta >= 16) {
                delta -= 16;
                vector = TupleType(base, 16);
                value = Tuple::MakeTmpReg(vector);
                state = &tls_0.state;
                reg = Tuple::MakeReg(0x4fb, TupleType(base, 32), whole, NoReg());
                reg = Tuple::MakeBinary(0x30f, vector, value, reg, Tuple::MakeIntConst(g_103e8168, 1),
                                        Tuple::InsertBefore, t)->dst;
            } else {
                vector = TupleType(base, 32);
                Tuple *copy = Tuple::MakeTmpReg(vector);
                state = &tls_0.state;
                reg = Tuple::MakeReg(0x4fb, vector, whole, NoReg());
                Tuple::MakeUnary(LoMoveOpcode(vector), vector, copy, reg, Tuple::InsertBefore, t);
                vector = TupleType(base, 16);
                value = Tuple::MakeTmpReg(vector);
                Tuple *move = Tuple::MakeUnary(LoMoveOpcode(vector), vector, value, copy, Tuple::InsertBefore, t);
                Tuple::ChangeLeafType(move->src, vector);
                reg = move->dst;
            }
        } else {
            vector = TupleType(base, 16);
            state = &tls_0.state;
            reg = Tuple::MakeReg(0x4fb, vector, whole, NoReg());
            value = Tuple::MakeTmpReg(vector);
            Tuple::MakeUnary(LoMoveOpcode(vector), vector, value, reg, Tuple::InsertBefore, t);
        }
        SbvClrBit(pending, whole->regInfo->id);
        SbvClrBit(pending, sym->regInfo->id);

        __int64 index = delta / size;
        if (index != 0) {
            Tuple *shuffle;
            switch (size) {
            case 1:
                if (HasSse41(state)) {
                    Tuple::ReplaceSrc(t, t->src, value);
                    t->opcode = MapOpcode(0x250);
                    Tuple::AppendSrc(t, Tuple::MakeIntConst(g_103e8168, index));
                    return;
                }
                Tuple::MakeBinary(0x1e9, vector, value, value, Tuple::MakeIntConst(g_103e8168, index), Tuple::InsertBefore, t);
                break;
            case 2:
                Tuple::ReplaceSrc(t, t->src, value);
                t->opcode = MapOpcode(0x1b2);
                Tuple::AppendSrc(t, Tuple::MakeIntConst(g_103e8168, index));
                return;
            case 4:
                if (IsInt(t->type)) {
                    if (HasSse41(state)) {
                        Tuple::ReplaceSrc(t, t->src, value);
                        t->opcode = MapOpcode(0x251);
                        Tuple::AppendSrc(t, Tuple::MakeIntConst(g_103e8168, index));
                        return;
                    }
                    index <<= 2;
                    shuffle = Tuple::MakeUnary(0x1e9, vector, value, value, Tuple::InsertBefore, t);
                } else {
                    index = ((((index << 2) | index) << 2 | index) << 2) | index;
                    if (HasAvx(state))
                        shuffle = Tuple::MakeBinary(0x28d, vector, value, reg, reg, Tuple::InsertBefore, t);
                    else
                        shuffle = Tuple::MakeBinary(0x28d, vector, value, value, reg, Tuple::InsertBefore, t);
                }
                Tuple::AppendSrc(shuffle, Tuple::MakeIntConst(g_103e8168, index));
                break;
            case 8:
                if (IsInt(t->type)) {
                    if (HasSse41(state)) {
                        Tuple::ReplaceSrc(t, t->src, value);
                        t->opcode = MapOpcode(0x252);
                        Tuple::AppendSrc(t, Tuple::MakeIntConst(g_103e8168, 1));
                        return;
                    }
                    Tuple::MakeBinary(0x1e9, vector, value, value, Tuple::MakeIntConst(g_103e8168, 8), Tuple::InsertBefore, t);
                } else if (HasAvx(state)) {
                    Tuple::MakeBinary(0x2a8, vector, value, reg, reg, Tuple::InsertBefore, t);
                } else {
                    Tuple::MakeBinary(0x2a8, vector, value, value, reg, Tuple::InsertBefore, t);
                }
                break;
            default:
                __assume(0);
            }
        }

        if (size < 4) {
            Tuple *moved = Tuple::MakeUnary(0x13e, g_103e8168, Tuple::MakeTmpReg(g_103e8168), value, Tuple::InsertBefore, t);
            Tuple::ChangeLeafType(moved->src, g_103e8198);
            Tuple::ReplaceSrc(t, leaf, moved->dst);
            Tuple::ChangeLeafType(t->src, t->type);
            t->opcode = MapOpcode(0x13b);
        } else {
            LoadLowPart(t, leaf, value, base, size);
        }
        return;
    }
}
