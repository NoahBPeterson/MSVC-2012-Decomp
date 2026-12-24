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
unsigned char __fastcall allshr(unsigned __int64, unsigned);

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

// @ 0x101b1cf0 open other: the profile-split definition walk and the exception rewrite are not reproduced byte for byte
int __fastcall PpSsaExtract(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    if (!src)
        return 0;
    Tuple *def = 0;
    Tuple *use = src->next;
    unsigned constWord = 0;
    unsigned char constKind = 0;
    if (use && use->kind == 7) {
        Tuple *reg = use->next;
        if (!reg)
            return 0;
        constWord = (unsigned)reg->field_28;
        constKind = (unsigned char)constWord;
        use = reg;
    } else {
        use = 0;
    }
    def = PpSsaFindDef(src, &use);
    if (!def || !def->src || !def->src->next)
        return 0;
    if (!use)
        use = def->src->next;
    unsigned op = t->opcode;
    if (op < 0x145 || op > 0x146) {
        if (op != 0x247 && op != 0x310 && op != 0x32d && op != 0x32f)
            return 0;
    }
    Tuple *d = t->dst;
    if (!d)
        return 0;
    if (d->kind == 2) {
        if (def->opcode != 0x28d && def->opcode != 0x3d6)
            return 0;
        Tuple *reg = use->next;
        unsigned low = (unsigned)reg->field_28 & 3;
        unsigned __int64 wide = ((unsigned __int64)reg->field_2c << 32) | (unsigned)reg->field_28;
        unsigned amount = (low + low) * 8;
        unsigned __int64 shifted = allshr(wide, (unsigned char)amount);
        if (shifted == 0 && !(Opcode_dope[op] & 0x4000000))
            op = 0x342;
        else
            op = 0x159;
        if (!PpCanPropagateForward(use, d, t))
            return 0;
        PpSsaTupReplaceSrc(t, use, d);
    } else if (d->kind == 6) {
        unsigned defOp = def->opcode - 0x28c;
        if (defOp != 0 && defOp != 2 && defOp != 0x1c && defOp != 0x12b)
            return 0;
        Tuple *reg = use->next;
        unsigned low = (unsigned)reg->field_28 & 3;
        if (constKind == 6 || !(Opcode_dope[op] & 0x4000000))
            op = 0x33e;
        else
            op = 0x154;
        if (!PpCanPropagateForward(use, d, t))
            return 0;
        PpSsaTupReplaceSrc(t, use, d);
    } else {
        return 0;
    }
    t->opcode = MapOpcode(op);
    *out = t->next;
    return 1;
}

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
