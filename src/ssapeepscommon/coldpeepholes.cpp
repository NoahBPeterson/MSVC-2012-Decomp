#include "ssa.h"

struct tagSYMBOL;
union tagYMMVALTYPE;

extern const unsigned long RegAttrib[];
extern const __int64 Opcode_dope[];
extern __declspec(thread) int tls_index;

int __fastcall PpCcLiveAtTuple(Tuple *);
Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PpAddCcDst(Tuple *);
unsigned long __fastcall MapOpcode(unsigned long);
Tuple *__fastcall MscIsXmmConst(Tuple *, void *);
Tuple *__fastcall MscIsYmmConst(Tuple *, void *);
int __fastcall PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupRemoveSrc(Tuple *, Tuple *);
int __fastcall LoMoveOpcode(int);
int __fastcall PpSsaIsBroadcast(Tuple *, int);
void __fastcall SzoRetypeLeaf(Tuple *, unsigned);
void __fastcall Init(unsigned, int, void *, void *);


static __forceinline bool IsTrackedOperand(Tuple *p)
{
    unsigned char k = p->kind;
    if (!((1u << (k & 31)) & 6) && !((1u << (k & 31)) & 0x60))
        return false;
    if (k == 1 && p->reg && p->reg->kind == 1 && (RegAttrib[p->reg->number] & 4))
        return false;
    return true;
}


tagSYMBOL *__fastcall PpSsaIsVectorConstant(Tuple *t, tagYMMVALTYPE *valueType);

// The extractor reads the whole constant before taking its low byte.
union ExtractConstant {
    struct { unsigned low; int high; } words;
    unsigned char selector;
};
static __forceinline unsigned char ReadSelector(Tuple *constant)
{
    volatile ExtractConstant bits;
    bits.words.low = constant->field_28;
    bits.words.high = constant->field_2c;
    return bits.selector;
}

struct SsaDefUses {
    unsigned count, capacity;
    void *list;
};
extern __declspec(thread) SsaDefUses *tls_114cc;

enum TyBaseType { BaseUnknown = 0 };
enum TyFEAlign { DefaultAlign = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &ty) : bits(ty.bits) {}
    explicit TupleType(unsigned value) : bits(value) {}
    TupleType(TyBaseType base, unsigned short width) { Init(base, width, DefaultAlign); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct FunctionInfo {
    char field_0[0x363];
    unsigned char field_363;
};
extern __declspec(thread) FunctionInfo *tls_850;
unsigned long LoMoveOpcode(TupleType);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

static __forceinline unsigned typeBits(Tuple *t)
{
    return t->type | ((unsigned)t->field_12 << 16);
}

static __forceinline TyBaseType baseType(Tuple *t)
{
    return (TyBaseType)((typeBits(t) >> 12) & 31);
}

static __forceinline bool canFoldLoad(Tuple *src, Tuple *def, Tuple *t, __int64 bytes)
{
    unsigned char kind = src->kind;
    return (kind == 6 || kind == 2) && !((unsigned)src->block & 0x100) &&
           (src->type & 0xfff) >= bytes && def->field_2c == t->field_2c &&
           PpCanPropagateForward(src, def, t);
}

static __forceinline Tuple *laneLeaf(Tuple *src, int lane, unsigned short size)
{
    Tuple *leaf = Tuple::UseLeaf(src);
    leaf->block = (void *)((unsigned)leaf->block & ~0x40u);
    SzoRetypeLeaf(leaf, TupleType(baseType(leaf), size), lane * size);
    return leaf;
}

// @ 0x101b0a50 open 87% layout: the opcode switch and lane rewrites occupy a separate cold region in the original
int __fastcall PpSsaShuffleToBroadcast(Tuple *t, Tuple **out)
{
    Tuple *a = t->src;
    if (!a || !a->next)
        return 0;
    Tuple *b = a->next;
    Tuple *selector = b->next;
    __int64 lane = 0;
    if (selector) {
        if (selector->kind != 7)
            return 0;
        lane = (unsigned char)selector->field_28;
    }
    TyBaseType base = baseType(t);
    if (!((base == 0xc && (t->type & 0xfff) <= 16) ||
          (base == 0xd && (t->type & 0xfff) <= 16) ||
          (base == 0xe && (t->type & 0xfff) <= 16)))
        return 0;
    if (!PpSsaIsBroadcast(t, 16))
        return 0;
    Tuple *def;
    Tuple *source = PpSsaFindDef(a, &def);
    if (!source)
        return 0;
    Tuple *inner = source->src;
    if (PpSsaIsBroadcast(source, 16) && typeBits(source) == typeBits(t)) {
        PpSsaTupRemoveSrc(t, b);
        if (selector)
            PpSsaTupRemoveSrc(t, selector);
        t->opcode = MapOpcode(LoMoveOpcode(TupleType(typeBits(t))));
        *out = t->next;
        return 1;
    }

    if (!tls_850->field_363)
        return 0;
    Tuple *leaf;
    unsigned op;
    switch (t->opcode) {
    case 0x2a8:
    case 0x3e4:
        lane = 1;
        // fall through
    case 0x28c:
    case 0x2aa:
    case 0x3d5:
    case 0x3e6: {
        Tuple *selected = a;
        lane &= 1;
        if ((MscIsTupCopy(source, 0) || source->opcode == 0x33e || source->opcode == 0x154) &&
            canFoldLoad(inner, source, t, (lane + 1) * 8)) {
            selected = inner;
        } else if (lane != 0) {
            return 0;
        }
        leaf = laneLeaf(selected, (int)lane, 8);
        op = (Opcode_dope[t->opcode] & 0x4000000) ? 0x329 : 0x13f;
        break;
    }
    case 0x3d6:
        lane &= 3;
        if (!(MscIsTupCopy(source, 0) || source->opcode == 0x342) ||
            !canFoldLoad(inner, source, t, (lane + 1) * 4))
            return 0;
        leaf = laneLeaf(inner, (int)lane, 4);
        op = 0x2ec;
        break;
    default:
        return 0;
    }

    SsaRemoveAllUses(t);
    Tuple::RemoveSrc(t, a);
    Tuple::RemoveSrc(t, b);
    if (selector)
        Tuple::RemoveSrc(t, selector);
    Tuple::PrependSrc(t, leaf);
    SsaAddAllUses(t);
    t->opcode = MapOpcode(op);
    *out = t->next;
    return 1;
}
