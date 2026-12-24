// PpSsaShuffleToBroadcast: a shuffle of a broadcast becomes a move, or a load that broadcasts one lane.
class Tuple;
// The call does not keep the address it is given, so the slot of the leaf is free again after it.
__declspec(noalias) Tuple *PpSsaFindDef(Tuple *, Tuple **);
#include "immediates_b263.h"

extern const __int64 Opcode_dope[];
struct FunctionInfo {
    char field_0[0x363];
    unsigned char field_363;
};
struct ThreadState8 {
    char field_8[0x850 - 8];
    FunctionInfo *function;
};
extern __declspec(thread) ThreadState8 tls_8;
int PpSsaIsBroadcast(Tuple *, int);
int MscIsTupCopy(Tuple *, int);
unsigned long LoMoveOpcode(TupleType);

enum { KIND_INT_CONST = 7 };

static __forceinline bool SameType(const TupleType &a, TupleType b)
{
    return a.bits == b.bits;
}

static __forceinline bool IsVectorOf(Tuple *t, int base)
{
    return t->type.Base() == base && t->type.Size() <= 16;
}

// Whether `t` can read `bytes` of the memory that the move `def` loads from.
static __forceinline bool CanFoldLoad(Tuple *src, Tuple *def, Tuple *t, __int64 bytes)
{
    return (src->kind == 6 || src->kind == 2) && !(src->flags & 0x100) && src->type.Size() >= bytes &&
           def->symbol == t->symbol && PpCanPropagateForward(src, def, t);
}

static __forceinline Tuple *LaneOf(Tuple *src, int lane, unsigned short size)
{
    Tuple *leaf = Tuple::UseLeaf(src);
    leaf->flags &= ~0x40u;
    SzoRetypeLeaf(leaf, TupleType(leaf->type.Base(), size), lane * size);
    return leaf;
}

// @ 0x101b0a50 forced 0,1,2,3,4,6,7,12,28,61,62,13,14,20,5,8,9/10,11,15,16,17,18,59,60,19,21,22,23,24,25,26,27,41,42,43,44,45,46,47,48,49,50,51,52,53,29,30,31,32,33,34,35,36,37,38,39,40,54,55,56,57,58; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _leaf$1 ebx; prio _leaf$1 first; reg _inner$1 eax; reg _lane$1#3 ecx; reg _lane$1#4 ecx; reg _lane$1#5 ecx; order 37 3 < 4; order 34 4 < 5
int PpSsaShuffleToBroadcast(Tuple *t, Tuple **out)
{
    Tuple *a = t->src;
    if (!a)
        return 0;
    Tuple *b = a->next;
    if (!b)
        return 0;
    Tuple *selector = b->next;
    __int64 lane;
    if (selector) {
        if (selector->kind != KIND_INT_CONST)
            return 0;
        lane = ValueOf(selector) & 0xff;
    } else
        lane = 0;
    if (!IsVectorOf(t, 0xc) && !IsVectorOf(t, 0xd) && !IsVectorOf(t, 0xe))
        return 0;
    if (!PpSsaIsBroadcast(t, 16))
        return 0;
    Tuple *def;
    Tuple *source = PpSsaFindDef(a, &def);
    if (!source)
        return 0;
    Tuple *inner = source->src;
    if (PpSsaIsBroadcast(source, 16) && SameType(source->type, t->type)) {
        PpSsaTupRemoveSrc(t, b);
        if (selector)
            PpSsaTupRemoveSrc(t, selector);
        t->opcode = MapOpcode(LoMoveOpcode(t->type));
        *out = t->next;
        return 1;
    }

    ThreadState8 *state = &tls_8;
    __assume(state != 0);
    unsigned char enabled = state->function->field_363;
    __assume(state != 0);
    if (!enabled)
        return 0;
    Tuple *leaf;
    unsigned op;
    switch (t->opcode) {
    case 0x2a8: case 0x3e4:
        lane = 1;
        // fall through
    case 0x28c: case 0x2aa: case 0x3d5: case 0x3e6: {
        lane &= 1;
        if ((MscIsTupCopy(source, 0) || source->opcode == 0x33e || source->opcode == 0x154) &&
            CanFoldLoad(inner, source, t, (lane + 1) * 8))
            leaf = Tuple::UseLeaf(inner);
        else {
            if (lane)
                return 0;
            leaf = Tuple::UseLeaf(a);
        }
        leaf->flags &= ~0x40u;
        SzoRetypeLeaf(leaf, TupleType(leaf->type.Base(), 8), (int)lane * 8);
        op = (Opcode_dope[t->opcode] & 0x4000000) ? 0x329 : 0x13f;
        break;
    }
    case 0x3d6:
        lane &= 3;
        if (!(MscIsTupCopy(source, 0) || source->opcode == 0x342) || !(inner->kind == 6 || inner->kind == 2) ||
            (inner->flags & 0x100))
            return 0;
        if (inner->type.Size() < (lane + 1) * 4)
            return 0;
        if (source->symbol != t->symbol || !PpCanPropagateForward(inner, source, t))
            return 0;
        leaf = LaneOf(inner, (int)lane, 4);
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
