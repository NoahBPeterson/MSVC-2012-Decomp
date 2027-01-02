// build: ltcg
// Folds an add of a constant into the instructions that use its result: their immediates, their addresses, or a copy
// that becomes a lea. An add of 1 or -1 becomes an inc or a dec first.
#include "immediates_b263.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(next)
CHECKED_READ(src)
CHECKED_READ(dst)
CHECKED_READ(reg)
CHECKED_READ(opcode)
CHECKED_READ(value)
CHECKED_READ(def)

// The state of the compiling thread, checked at each use: the original computes the fields' addresses again.
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

// Stand-ins for the two in src/tuple/register_search.cpp, kept as calls: the compiler sees which registers they leave
// alone and that they write nothing but *head, so that fields are not read again after them.
__declspec(noinline) Tuple *Tuple::FindDstRegInterf(Tuple *instr, tagSYM *sym)
{
    tagSYM *base = sym->base;
    Tuple *p;
    for (p = instr->dst; p; p = p->next) {
        if (p->kind == 1) {
            tagSYM *reg = p->reg;
            if (reg && reg->base == base && reg->number == sym->number)
                break;
        }
    }
    return p;
}

__declspec(noinline) Tuple *Tuple::FindMemRef(Tuple *instr, Tuple *leaf, Tuple **head)
{
    Tuple *first = instr->src;
    for (Tuple *p = first; p; p = p->next) {
        if (((1 << p->kind) & 0x60) && (p->src == leaf || p->dst == leaf)) {
            *head = instr->src;
            return p;
        }
    }
    first = instr->dst;
    for (Tuple *p = first; ; p = p->next) {
        if (((1 << p->kind) & 0x60) && (p->src == leaf || p->dst == leaf)) {
            *head = instr->dst;
            return p;
        }
    }
}

// The checked accessor for a write.
static __forceinline void SetValue(Tuple *t, __int64 value)
{
    __assume(t != 0);
    t->value = value;
}

// The size is a parameter: the constant then stands first in the comparison, as in the original.
static __forceinline bool HasSize(const TupleType &type, unsigned short size)
{
    return size == type.Size();
}

// Whether bit n is in the set. Two returns keep the mask as a value.
static __forceinline int MaskOf(unsigned n, int set)
{
    int mask = (1 << n) & set;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline bool IsPhysReg(Tuple *t)
{
    return Kind(t) == 1 && t->reg && t->reg->kind == 1;
}

// In the next three the field is read through a reference: the original reads it again in the test that follows.
static __forceinline int IsLeaf(Tuple *t)
{
    const unsigned char &kind = t->kind;
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemRef(Tuple *t)
{
    const unsigned char &kind = t->kind;
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// Whether the SSA form knows the definition of an operand.
static __forceinline bool HasDefinition(Tuple *t)
{
    if (!IsLeaf(t) && !IsMemRef(t))
        return false;
    if (IsPhysReg(t) && (RegAttrib[t->reg->number] & 4))
        return false;
    Tuple *const &def = t->def;
    if (!def)
        return false;
    return true;
}

static __forceinline unsigned Uses(Tuple *def)
{
    return State()->uses[def->ssa].count;
}

static __forceinline Tuple *Flags(Tuple *instr)
{
    return Tuple::FindDstRegInterf(instr, &State()->registers[REG_FLAGS]);
}

// The original tests the halves of the number one after the other, here and in IsMinusOne.
static __forceinline bool IsZero(Tuple *number)
{
    if (number->low)
        return false;
    if (number->high)
        return false;
    return true;
}

static __forceinline bool IsMinusOne(__int64 v)
{
    union { __int64 whole; struct { unsigned low; long high; }; } value;
    value.whole = v;
    if (value.low != 0xffffffff)
        return false;
    if (value.high != -1)
        return false;
    return true;
}

// Gives a register operand its old width again.
static __forceinline void NarrowReg(Tuple *leaf, TupleType type)
{
    leaf->reg = RegGetSubReg(&State()->registers[leaf->reg->base->number], (type.bits & 0xfff) * 8, 0);
}

static __forceinline bool IsStackPointer(Tuple *leaf)
{
    return IsPhysReg(leaf) && leaf->reg->number == 5;
}

// @ 0x1007f040 forced 0,1,2,6,33,60,61,62,63,64,65,66,67,68,69,70,71,73,75,76,77,78,79,80,197,198,7,8,9,16,17,18,20,21,22,25,28,29,30,34,35,36,43,44,45,47,48,49,52,55,56,57,58,72~,81,83,84,82,88,89,91,92,93,94,95,96,107,108,109,110,111,112,122,123,124,125,126,127,128,129,130,131,85,86,113,114,115,116,117,119,120,121,132,133,134,135,138,142,97,98,100,101,143,144,145,146,147,87,99,90~,23,24,31,32,148,149,150,153,160,162,163,164,165,166,167,192,151,193,195,196,168,189,191,152~,154,155,156,157,158,159,194,102,103,104,105,106,3,4,5,161,169,170,171,172,174,175,10,11,12,13,14,15,118~,139,53,54~,19,37,38,39,40,41,141,179,180,181,182,188,140,137,26,27~,176,178,183,184,185,186,136,173,177,46,59,190/42,50,51,74,187; conv ?PpSsaNotUseCarryOverflow@@YIHPAVTuple@@0H@Z dead=0; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; cse L11#11 off; cse L29#11 off; reg _delta$1 edx; slot _found$1 -60; prio _use$1#1 151; prio _leaf$1#2 152; prio _op$1 153; prio _part$1 154; prio _dst$1 155; prio _src$1 156; prio _delta$2 162; prio _i$1#1 163; prio _use$1#2 164; prio t2767 165; reg _i$1#1 esi
int PpSsaAddImmed(Tuple *t, Tuple **out)
{
    Tuple *flags = Flags(t);
    if ((t->opcode == 3 || t->opcode == 0x29e) && HasSize(t->type, 1)) {
        Tuple *to = t->dst;
        if (KindOf(to) == 1 && to->reg && to->reg->kind == 1)
            return 0;
    }
    if (t->opcode == 3) {
        if (Kind(t->src->next) == 7) {
            __int64 value = Read_next(t->src)->value;
            if (value == 0x80 && !Uses(flags) && !IsStackPointer(t->dst)) {
                NextOf(t->src)->value = -0x80;
                t->opcode = MapOpcode(0x29e);
            } else if (PpSsaNotUseCarryOverflow(t, flags, 1)) {
                if (value == 1) {
                    t->opcode = MapOpcode(0xf7);
                    PpSsaTupRemoveSrc(t, t->src->next);
                } else if (IsMinusOne(value) || HasSize(t->type, 1) && value == 0xff ||
                           HasSize(t->type, 2) && value == 0xffff || HasSize(t->type, 4) && value == 0xffffffff) {
                    t->opcode = MapOpcode(0x75);
                    PpSsaTupRemoveSrc(t, t->src->next);
                }
            }
        }
    }
    if (t->opcode == 0x29e) {
        if (Kind(t->src->next) == 7) {
            __int64 value = Read_next(t->src)->value;
            if (value == 0x80 && !Uses(flags) && !IsStackPointer(t->dst)) {
                NextOf(t->src)->value = -0x80;
                t->opcode = MapOpcode(3);
            } else if (PpSsaNotUseCarryOverflow(t, flags, 1)) {
                if (value == 1) {
                    t->opcode = MapOpcode(0x75);
                    PpSsaTupRemoveSrc(t, t->src->next);
                } else if (IsMinusOne(value) || HasSize(t->type, 1) && value == 0xff ||
                           HasSize(t->type, 2) && value == 0xffff || HasSize(t->type, 4) && value == 0xffffffff) {
                    t->opcode = MapOpcode(0xf7);
                    PpSsaTupRemoveSrc(t, t->src->next);
                }
            }
        }
    }
    if (Uses(flags))
        return 0;
    Tuple *dst = t->dst;
    if (!IsPhysReg(dst))
        return 0;
    Tuple *src = t->src;
    if (!IsPhysReg(src))
        return 0;
    if (RegOf(dst)->base != RegOf(src)->base)
        return 0;
    if (t->opcode == 3 && Kind(src->next) != 7)
        return 0;
    if (t->opcode == 0x29e && Kind(Read_next(src)) != 7)
        return 0;
    if (!HasDefinition(src))
        return 0;
    if (dst->reg->number == 5)
        return 0;

    unsigned id = dst->ssa;
    __int64 delta;
    unsigned op = t->opcode;
    if (op == 3)
        delta = src->next->value;
    else if (op == 0xf7)
        delta = 1;
    else if (op == 0x75)
        delta = -1;
    else
        delta = -Read_next(src)->value;
    // Many uses: only a constant that fits a byte is worth it.
    if (State()->tls_115ac && State()->uses[id].count > 5 && (signed char)delta != (long)delta)
        return 0;

    // Whether every use can take the constant.
    unsigned copies = 0;
    for (unsigned i = 0; i < State()->uses[id].count; ++i) {
        Tuple *&leaf = *State()->uses[id].list[i].link;
        Tuple *use = State()->uses[id].list[i].instr;
        if (leaf->type.Size() > t->type.Size())
            return 0;
        if (!MaskOf(leaf->type.Base(), 0x1e))
            return 0;
        __int64 total;
        if (leaf->isMemRefReg) {
            Tuple *found;
            Tuple *ref = Tuple::FindMemRef(use, leaf, &found);
            long refOffset;
            if (leaf == ref->src) {
                refOffset = ref->offset;
                total = refOffset + delta;
            } else {
                refOffset = ref->offset;
                total = (delta << ref->scale) + refOffset;
            }
            if (State()->tls_115ac && use->opcode == 0x114 && ref->opcode == 0x4ff && total != 0 && !refOffset &&
                !ref->indirectSym)
                return 0;
        } else {
            unsigned useOp = use->opcode;
            switch (useOp) {
            case 3:
            case 0x29e:
                if (!MaskOf(Kind(use->src->next), 0x180))
                    return 0;
            case 0x75:
            case 0xf7:
                if (!IsPhysReg(use->dst))
                    return 0;
                if (!IsPhysReg(use->src))
                    return 0;
                if (Read_reg(Read_dst(use))->base != Read_reg(Read_src(use))->base)
                    return 0;
                if (Uses(Flags(use)))
                    return 0;
                break;
            case 0x13b:
                if (t->type.Size() < use->type.Size())
                    return 0;
                if (Kind(use->dst) != 1 || !use->dst->reg || use->dst->reg->kind != 1)
                    return 0;
                if (!HasSize(use->type, 8) && !HasSize(use->type, 4))
                    return 0;
                if (use->dst->next)
                    return 0;
                if (++copies > 2)
                    return 0;
                break;
            default:
                return 0;
            }
            switch (useOp) {
            case 3:
                total = use->src->next->value + delta;
                break;
            case 0x75:
                total = 1 - delta;
                break;
            case 0xf7:
                total = delta + 1;
                break;
            case 0x13b:
                total = delta;
                break;
            default:
                total = use->src->next->value - delta;
                break;
            }
        }
        if (total < (int)0x80000000 || total > 0x7fffffff)
            return 0;
    }

    Tuple *def = src->def;
    for (unsigned i = 0; i < State()->uses[id].count;) {
        Tuple **link = State()->uses[id].list[i].link;
        Tuple *use = State()->uses[id].list[i].instr;
        SsaRemoveAllUses(use);
        Tuple *leaf = use->dst;
        int pass = 0;  // the results first, then the sources
        for (Tuple *next; leaf || !pass++ && (leaf = use->src) != 0; leaf = next) {
            next = leaf->next;
            if (IsMemRef(leaf)) {
                Tuple *part = leaf->src;
                if (part && part->def == dst)
                    leaf->offset += (long)delta;
                part = leaf->dst;
                if (part && part->def == dst)
                    leaf->offset += (long)(delta << leaf->scale);
            } else if (HasDefinition(leaf) && leaf->def == dst) {
                TupleType type = leaf->type;
                if (!leaf->isMemRefReg) {
                    switch (use->opcode) {
                    case 0x13b: {
                        use->opcode = MapOpcode(0x114);
                        Tuple *ea = Tuple::MakeEa(0x4fe, use->type, 0, (long)delta, t->src, 0);
                        Tuple *base = ea->src;
                        base->ssaKind = 0;
                        base->set_ssa_DefNo(0);
                        base->def = t->src->def;
                        Tuple::ReplaceSrc(use, use->src, ea);
                        if (base->type.Size() != 8) {
                            TupleType wide;
                            wide = TupleType((TyBaseType)base->type.Base(), 8);
                            SzoRetypeLeaf(base, wide, 0);
                            NarrowReg(base, wide);
                        }
                        continue;
                    }
                    case 3:
                        SetValue(use->src->next, Read_value(use->src->next) + delta);
                        break;
                    case 0x75:
                        use->opcode = MapOpcode(0x29e);
                        Tuple::InsertAfterLeaf(use, use->src, Tuple::MakeIntConst(type, 1 - delta));
                        break;
                    case 0xf7:
                        use->opcode = MapOpcode(3);
                        Tuple::InsertAfterLeaf(use, use->src, Tuple::MakeIntConst(type, delta + 1));
                        break;
                    default:
                        SetValue(use->src->next, Read_value(use->src->next) - delta);
                        break;
                    }
                    Flags(use)->reg = &State()->registers[REG_FLAGS];
                    if (IsZero(Read_next(use->src))) {
                        use->opcode = MapOpcode(0x13b);
                        if (next == Read_next(use->src))
                            next = next->next;
                        Tuple::RemoveSrc(use, use->src->next);
                        if (HasSize(t->type, 8) && HasSize(use->type, 4)) {
                            use->opcode = MapOpcode(0xa);
                            Tuple::AppendSrc(use, leaf);
                            Tuple::ChangeLeafType(use->src->next, type);
                            Tuple *first = use->src;
                            int number = first->next->reg->base->number;
                            first->next->reg = RegGetSubReg(&State()->registers[number], (type.bits & 0xfff) * 8, 0);
                            use->src->next->ssaKind = 0;
                            use->src->next->set_ssa_DefNo(0);
                            use->src->next->def = def;
                        }
                    }
                }
                Tuple *copy = Tuple::ReplaceSrc(use, leaf, t->src);
                if (((unsigned short)copy->type.bits ^ (unsigned short)type.bits) & 0xfff) {
                    Tuple::ChangeLeafType(copy, type);
                    NarrowReg(copy, type);
                }
                copy->ssaKind = 0;
                copy->set_ssa_DefNo(0);
                copy->def = def;
            }
        }
        SsaAddAllUses(use);
        // Removing the uses may have moved another one into this place.
        if (State()->uses[id].list[i].link == link)
            ++i;
    }
    Tuple *next = t->next;
    PpSsaTupRemove(t);
    *out = next->prev;
    return 1;
}
