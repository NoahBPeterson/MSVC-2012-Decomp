// PpSsaExtract: extracting a lane of what a shuffle made becomes extracting the shuffle's own input.
#include "immediates_b263.h"

extern const __int64 Opcode_dope[];
struct ThreadState8 {
    char field_8[0x114cc - 8];
    SsaDefUses *uses;
};
extern __declspec(thread) ThreadState8 tls_8;

static __forceinline Tuple *RereadDst(Tuple *t)
{
    _ReadWriteBarrier();
    return t->dst;
}

// The original shifts anew for each mask and keeps each as a value (docs/codegen.md, a kind test).
static __forceinline int KindIn(Tuple *t, int kinds)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsTrackedOperand(Tuple *t)
{
    if (!KindIn(t, 6) && !KindIn(t, 0x60))
        return false;
    if (IsReg(t) && (RegAttrib[t->reg->number] & 4))
        return false;
    return true;
}

// @ 0x101b1cf0 open 94% layout: with the padding, `spill k2`, `reg _t$1 edi`, `reg _value$1 ebx` and the block order forced only two things differ: `index = 0` is stored before the branch, not on the path that needs it (an else branch gives that but costs a register), and one 0 (the masked high half) is kept in edx
int PpSsaExtract(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    if (!src)
        return 0;
    Tuple *index = 0;
    __int64 lane;
    if (NextOf(src) && KindOf(NextOf(src)) == 7) {
        index = NextOf(src);
        lane = ValueOf(index) & 0xff;
    }
    Tuple *operand;
    Tuple *def = PpSsaFindDef(src, &operand);
    if (!def || !def->src || !def->src->next)
        return 0;
    Tuple *value = def->src->next;
    unsigned op = t->opcode;
    switch (op) {
    case 0x145: case 0x146: case 0x32d: case 0x32f: {
        if (KindOf(RereadDst(t)) != 2 && KindOf(RereadDst(t)) != 6)
            return 0;
        __int64 select;
        switch (def->opcode) {
        case 0x28c: case 0x3d5:
            select = ValueOf(value->next) & 3;
            break;
        case 0x2a8: case 0x3e4:
            select = 2;
            break;
        case 0x2aa: case 0x3e6:
            select = 0;
            break;
        default:
            return 0;
        }
        if (!(select & 2))
            op = (Opcode_dope[op] & 0x4000000) ? 0x33e : 0x154;
        break;
    }
    case 0x247: case 0x310: {
        if (def->opcode != 0x28d && def->opcode != 0x3d6)
            return 0;
        // The low two selector bits choose the input and its two-bit lane field.
        __int64 control = ValueOf(value->next) & 0xff;
        lane &= 3;
        if (lane >= 2)
            value = def->src->next;
        else
            value = def->src;
        int shift = (int)lane * 2;
        lane = (control & (3 << shift)) >> shift;
        if (!lane)
            op = (Opcode_dope[op] & 0x4000000) ? 0x342 : 0x159;
        break;
    }
    default:
        return 0;
    }

    if (!IsTrackedOperand(value) || !value->def || !IsReg(value))
        return 0;
    // A single use advances the propagation start to the following instruction.
    ThreadState8 *state = &tls_8;
    __assume(state != 0);
    if (!(state->uses[operand->ssa].count == 1 && (def = def->next) == t) &&
        !PpCanPropagateForward(value, def, t))
        return 0;
    PpSsaTupReplaceSrc(t, src, value);
    if (index) {
        if (lane)
            index->value = lane;
        else
            PpSsaTupRemoveSrc(t, index);
    }
    t->opcode = MapOpcode(op);
    *out = t->next;
    return 1;
}
