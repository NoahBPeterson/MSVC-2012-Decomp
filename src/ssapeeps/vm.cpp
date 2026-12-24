#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x20 - 9];
    unsigned number;
    char field_24[0x64 - 0x24];
};

// One use of an SSA definition: the operand slot that reads it and the instruction the slot is in.
struct SsaUse { Tuple **link; Tuple *instruction; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;        // by SSA definition number
extern __declspec(thread) tagSYM *tls_113f4;            // the registers
extern const unsigned long RegAttrib[];

enum { REG_FLAGS = 0x161 };

void SsaRemoveAllUses(Tuple *t);
void PpSsaTupRemove(Tuple *t);
void PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *src);
unsigned char CCPTupCondcode(Tuple *t);
void CCPChangeCC(Tuple *t, unsigned char condition);

// Two returns keep the mask as a value (docs/codegen.md, a kind test).
static __forceinline unsigned KindMask(unsigned char kind, unsigned mask)
{
    unsigned bits = (1u << kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

// A leaf or memory reference with a definition link, and not a register the allocator must keep.
static __forceinline bool HasDefinition(Tuple *operand)
{
    unsigned char kind = operand->kind;
    if (!KindMask(kind, 6) && !KindMask(kind, 0x60))
        return false;
    if (kind == KIND_REG && operand->reg && operand->reg->kind == 1 && (RegAttrib[operand->reg->number] & 4))
        return false;
    return operand->ud_link != 0;
}

static __forceinline unsigned Definition(Tuple *operand)
{
    return (unsigned)operand->field_14 >> 2;
}

static __forceinline Tuple *FlagsOf(Tuple *t)
{
    return Tuple::FindDstRegInterf(t, &tls_113f4[REG_FLAGS]);
}

// Turn an instruction whose result is no longer read into the marker 0x577 that only keeps its destination.
static __forceinline void ReplaceByMarker(Tuple *t)
{
    Tuple *dst = t->dst;
    Tuple::UnlinkDst(t, dst);
    Tuple *marker = Tuple::MakeExcept(0x577, dst->type);
    Tuple::AppendDst(marker, dst);
    dst->ud_link = marker;
    Tuple::InsertAfter(t, marker);
    marker->field_2c = t->field_2c;
    Tuple::Remove(t, 0);
}

// The flags of a VM instruction go through 0x27a, 0x278 and 2 (a sum of the two) into a branch; let the branch test
// the flags themselves.
// @ 0x102209b0 open 91%
int PpSsaVM(Tuple *t, Tuple **out)
{
    unsigned id = Definition(FlagsOf(t));
    if (tls_114cc[id].count != 1)
        return 0;
    Tuple **flags = tls_114cc[id].list->link;
    Tuple *first = tls_114cc[id].list->instruction;
    if (first->opcode != 0x27a)
        return 0;

    Tuple *dst = FlagsOf(first);
    if (!dst || !HasDefinition(dst))
        return 0;
    Tuple *second = tls_114cc[Definition(dst)].list->instruction;
    if (second->opcode != 0x278)
        return 0;

    dst = FlagsOf(second);
    if (!dst || !HasDefinition(dst))
        return 0;
    Tuple *sum = tls_114cc[Definition(dst)].list->instruction;
    if (sum->opcode != 2)
        return 0;

    Tuple *copy = 0;
    id = Definition(sum->dst);
    if (tls_114cc[id].count != 0) {
        if (tls_114cc[id].count != 1)
            return 0;
        copy = tls_114cc[id].list->instruction;
        if (copy->opcode != 0x13b)
            return 0;
        Tuple *copyDst = copy->dst;
        if (!HasDefinition(copyDst))
            return 0;
        if (copyDst->operandFlags & 0x2000)
            return 0;
        if (copyDst->operandFlags & 0x100)
            return 0;
        if (tls_114cc[Definition(copyDst)].count != 0)
            return 0;
    }

    id = Definition(FlagsOf(sum));
    Tuple **tested = tls_114cc[id].list->link;
    Tuple *branch = tls_114cc[id].list->instruction;
    unsigned char condition;
    switch (CCPTupCondcode(branch)) {
    case 1:
        condition = 8;
        break;
    case 2:
    case 4:
        condition = 9;
        break;
    default:
        return 0;
    }
    PpSsaTupReplaceSrc(branch, *tested, *flags);
    CCPChangeCC(branch, condition);
    PpSsaTupRemove(copy ? copy : sum);

    int sawFirst = 0, sawSecond = 0;
    for (Tuple *p = branch->prev; p != t; p = p->prev) {
        sawFirst |= p == first;
        sawSecond |= p == second;
    }
    if (sawSecond)
        SsaRemoveAllUses(second);
    if (sawFirst)
        SsaRemoveAllUses(first);
    if (sawSecond)
        ReplaceByMarker(second);
    if (sawFirst)
        ReplaceByMarker(first);
    *out = t->prev;
    return 1;
}
