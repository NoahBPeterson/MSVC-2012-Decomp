#include "tuple.h"
#include "accessors.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x20 - 9];
    unsigned number;
};
struct SsaUse { Tuple **link; Tuple *instruction; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
extern const unsigned long RegAttrib[];

CHECKED_READ(kind)
CHECKED_READ(reg)
CHECKED_READ(ud_link)

// Two returns keep the masks as values (docs/codegen.md, a kind test).
static __forceinline int LeafKind(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The `__assume`, true because t was just read, makes the compiler shift again.
static __forceinline int MemRefKind(Tuple *t)
{
    unsigned char kind = Read_kind(t);
    __assume(t != 0);
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsRegister(Tuple *operand)
{
    return Read_kind(operand) == KIND_REG && Read_reg(operand) && Read_reg(operand)->kind == 1;
}

static __forceinline bool HasDefinition(Tuple *operand)
{
    if (!LeafKind(operand) && !MemRefKind(operand))
        return false;
    if (IsRegister(operand) && (RegAttrib[operand->reg->number] & 4))
        return false;
    if (!operand->ud_link)
        return false;
    return true;
}

struct Options {
    char field_0[0x398];
    unsigned char flags;
};
// The compiler's thread block; the members stand at their offsets.
struct CompilerState {
    char field_0[0x848];
    Options *options;                                   // 0x850 of the block
};
struct ThreadState {
    char field_0[8];
    CompilerState compiler;                             // 0x8
    char field_854[0x114cc - 0x854];
    SsaDefUses *defUses;                                // 0x114cc
};
extern __declspec(thread) ThreadState tls_0;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
};

// Read the active SSA table at each use, as in the source and destination walks.
static __forceinline SsaDefUses *Uses()
{
    SsaDefUses **uses = &tls_0.defUses;
    __assume(uses != 0);
    return *uses;
}

static __forceinline Options *CurrentOptions()
{
    CompilerState *state = &tls_0.compiler;
    __assume(state != 0);
    return state->options;
}

// Stepping a local pointer, not indexing, gives the original's base and index registers.
static __forceinline SsaUse *ListOf(unsigned id)
{
    SsaDefUses *uses = Uses();
    uses += id;
    return uses->list;
}

static __forceinline unsigned Definition(Tuple *op)
{
    return (unsigned)op->field_14 >> 2;
}

// An operand flagged 0x80 does not count as another ordinary use here.
static __forceinline bool HasOtherUse(Tuple *operand, Tuple *t)
{
    unsigned id = Definition(operand);
    for (unsigned i = 0; i < Uses()[id].count; ++i) {
        Tuple **link = ListOf(id)[i].link;
        if (ListOf(id)[i].instruction != t && !((*link)->operandFlags & 0x80))
            return true;
    }
    return false;
}

// The instruction that makes a definition. The first `__assume`, true of two bits, keeps the `and` 32 bits wide in front
// of the byte compare.
static __forceinline Tuple *DefiningInstruction(Tuple *def)
{
    int bits = def->field_14 & 3;
    __assume(bits != 5);
    unsigned char kind = (unsigned char)bits;
    __assume(def != 0);
    if (kind == 2)
        return def->ud_link;
    return 0;
}

// Whether t may become part of an address: its operands come from moves or additions with no other use, and all uses of
// its result are moves of that kind.
// @ 0x10078c20 forced 0,1,2,11,12,37,13,14,15,16,18,19,20,21,22,23,24,26,27,28,61,63,64,10,29,30,31,32,33,34,35,36,38,39,40,41,44,45,46,47,48,49,50,59,51,52,53,54,55,56,58,57~,60,62,42,43,25/3,4,5,6,7,8,9,17
int PpSsaIsAGUOperationCandidate(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!IsRegister(dst) && HasDefinition(dst))
        return 0;
    if (dst->reg->number == 5)                          // an `if` of its own: it gives a second `return 0` block
        return 0;

    for (Tuple *src = t->src; src; src = src->next) {
        if (!IsRegister(src) || !HasDefinition(src))
            continue;
        Tuple *def = src->ud_link;
        Tuple *producer = DefiningInstruction(def);
        if (!producer || (producer->opcode != 0x529 && producer->opcode != 0x114))
            return 0;
        if (producer->field_2c != t->field_2c) {
            if (!(CurrentOptions()->flags & 0x40))
                return 0;
        } else if (HasOtherUse(Read_ud_link(src), t)) {
            return 0;
        }
    }

    unsigned id = Definition(t->dst);
    for (unsigned i = 0; i < Uses()[id].count; ++i) {
        Tuple **link = ListOf(id)[i].link;
        Tuple *use = ListOf(id)[i].instruction;
        if ((*link)->operandFlags & 0x80)
            continue;
        if (use->opcode != 0x529)
            return 0;
        if (use->field_2c != t->field_2c) {
            if (!(tls_0.compiler.options->flags & 0x40))
                return 0;
        } else if (HasOtherUse(use->dst, t)) {
            return 0;
        }
    }

    if (!(tls_0.compiler.options->flags & 0x40)) {
        tagBLOCK *block = (tagBLOCK *)t->field_2c;
        for (Tuple *p = block->first->next; p != block->last; p = p->next) {
            if (!(p->flags & TUPLE_IS_INSTR))
                continue;
            unsigned op = p->opcode;
            if (op >= 4 && (op <= 9 || (op > 0xed && (op <= 0xf0 || (op > 0x29e && op <= 0x2a2)))))
                return 0;
        }
    }
    return 1;
}
