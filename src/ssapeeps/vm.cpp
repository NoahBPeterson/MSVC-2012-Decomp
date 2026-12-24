// build: ltcg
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
struct ThreadState {
    char field_c0[0x113f4 - 0xc0];
    tagSYM *registers;                                  // 0x113f4
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *uses;                                   // 0x114cc: by SSA definition number
};
extern __declspec(thread) ThreadState tls_c0;
extern const unsigned long RegAttrib[];

enum { REG_FLAGS = 0x161 };

void SsaRemoveAllUses(Tuple *t);
void PpSsaTupRemove(Tuple *t);
void PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *src);
unsigned char CCPTupCondcode(Tuple *t);
void CCPChangeCC(Tuple *t, unsigned char condition);

// Two returns keep the masks as values (docs/codegen.md, a kind test).
static __forceinline int LeafKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The `__assume`, true because t was just read, makes the compiler shift again.
static __forceinline int MemRefKind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// A leaf or memory reference with a definition link, and not a register the allocator must keep.
static __forceinline bool HasDefinition(Tuple *operand)
{
    if (!LeafKind(operand) && !MemRefKind(operand))
        return false;
    if (operand->kind == KIND_REG && operand->reg && operand->reg->kind == 1 && (RegAttrib[operand->reg->number] & 4))
        return false;
    Tuple *definition = operand->ud_link;
    __assume(operand != 0);
    if (!definition)
        return false;
    return true;
}

static __forceinline unsigned Definition(Tuple *operand)
{
    return (unsigned)operand->field_14 >> 2;
}

// The `__assume` keeps equal reads of the table apart: the original reads it again wherever its register was reused.
static __forceinline SsaDefUses *Uses()
{
    ThreadState *state = &tls_c0;
    __assume(state != 0);
    return state->uses;
}

static __forceinline Tuple *FlagsOf(Tuple *t)
{
    return Tuple::FindDstRegInterf(t, &tls_c0.registers[REG_FLAGS]);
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

struct TupleCondition { char field_0[0xf]; unsigned char condition : 5; };

// The body of src/peeps/condcode.cpp: it leaves ecx alone, and the caller below relies on that.
__declspec(noinline) unsigned char CCPTupCondcode(Tuple *t)
{
    switch ((unsigned long)t->opcode) {
    case 0xff: case 0x100: case 0x546:
        return ((struct TupleCondition *)t)->condition;
    case 0x27: case 0x27b: return 2;
    case 0x26: case 0x27a: return 1;
    case 0x2a: case 0x27e: return 11;
    case 0x2e: case 0x282: return 3;
    case 0x31: case 0x285: return 4;
    case 0x28: case 0x27c: return 9;
    case 0x24: case 0x278: return 7;
    case 0x29: case 0x27d: return 8;
    case 0x25: case 0x279: return 10;
    case 0x2f: case 0x283: return 6;
    case 0x30: case 0x284: return 5;
    case 0x2b: case 0x27f: return 12;
    case 0x2c: case 0x280: return 13;
    case 0x2d: case 0x281: return 14;
    case 0x22: case 0x276: return 15;
    case 0x23: case 0x277: return 16;
    case 0x552:
        return (unsigned char)t->field_3c;
    }
    return 0;
}

// Its second parameter is not read, so the link drops the argument of the calls below.
void Tuple::Remove(Tuple *t, int)
{
    Unlink(t);
    Free(t);
}

// A VM instruction reports failure in the zero and the carry flag. The front end turns them into a value: 0x27a sets a
// register from the zero flag, 0x278 one from the carry flag, 2 combines the two, and the branch tests the result. Let the
// branch test both flags of the VM instruction at once (conditions 8 and 9) and drop the instructions between.
// @ 0x102209b0 forced frame align pad; swap 170; swap 172; swap 189; swap 206; swap 217; swap 242; reg t1042 ecx
int PpSsaVM(Tuple *t, Tuple **out)
{
    unsigned id = Definition(FlagsOf(t));
    if (Uses()[id].count != 1)
        return 0;
    Tuple **flags = Uses()[id].list->link;
    Tuple *first = Uses()[id].list->instruction;
    if (first->opcode != 0x27a)
        return 0;

    Tuple *dst = FlagsOf(first);
    if (!dst || !HasDefinition(dst))
        return 0;
    id = Definition(dst);
    Tuple *second = Uses()[id].list->instruction;
    if (second->opcode != 0x278)
        return 0;

    dst = FlagsOf(second);
    if (!dst || !HasDefinition(dst))
        return 0;
    id = Definition(dst);
    Tuple *sum = Uses()[id].list->instruction;
    if (sum->opcode != 2)
        return 0;

    Tuple *copy = 0;
    id = Definition(sum->dst);
    if (Uses()[id].count != 0) {
        if (Uses()[id].count != 1)
            return 0;
        copy = Uses()[id].list->instruction;
        if (copy->opcode != 0x13b)
            return 0;
        Tuple *copyDst = copy->dst;
        if (!HasDefinition(copyDst))
            return 0;
        if (copyDst->operandFlags & 0x2000)
            return 0;
        if (copyDst->operandFlags & 0x100)
            return 0;
        if (Uses()[Definition(copyDst)].count != 0)
            return 0;
    }

    id = Definition(FlagsOf(sum));
    Tuple **tested = Uses()[id].list->link;
    Tuple *branch = Uses()[id].list->instruction;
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
    if (copy)
        PpSsaTupRemove(copy);
    else
        PpSsaTupRemove(sum);

    int sawSecond = 0, sawFirst = 0;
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
