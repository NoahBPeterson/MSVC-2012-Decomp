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
extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

CHECKED_READ(kind)
CHECKED_READ(reg)
CHECKED_READ(ud_link)

static __forceinline bool IsRegister(Tuple *operand)
{
    return Read_kind(operand) == KIND_REG && Read_reg(operand) && Read_reg(operand)->kind == 1;
}

static __forceinline unsigned KindMask(unsigned char kind, unsigned mask)
{
    unsigned bits = (1u << kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

static __forceinline bool HasDefinition(Tuple *operand)
{
    unsigned char kind = Read_kind(operand);
    if (!KindMask(kind, 6) && !KindMask(kind, 0x60))
        return false;
    if (IsRegister(operand) && (RegAttrib[operand->reg->number] & 4))
        return false;
    return Read_ud_link(operand) != 0;
}

struct Options {
    char field_0[0x398];
    unsigned char flags;
};
extern __declspec(thread) Options *tls_850;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
};

// Read the active SSA table at each use, as in the source and destination walks.
static __forceinline SsaDefUses *Uses()
{
    __assume(tls_114cc != 0);
    return tls_114cc;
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
        Tuple **link = Uses()[id].list[i].link;
        if (Uses()[id].list[i].instruction != t && !((*link)->operandFlags & 0x80))
            return true;
    }
    return false;
}

// @ 0x10078c20 open 80% regalloc: the nested use scans reload fewer TLS pointers and keep different loop indices live
int PpSsaIsAGUOperationCandidate(Tuple *t)
{
    Tuple *dst = t->dst;
    if ((!IsRegister(dst) && HasDefinition(dst)) || dst->reg->number == 5)
        return 0;

    for (Tuple *src = t->src; src; src = src->next) {
        if (!IsRegister(src) || !HasDefinition(src))
            continue;
        Tuple *def = src->ud_link;
        Tuple *producer = (def->field_14 & 3) == 2 ? def->ud_link : 0;
        if (!producer || (producer->opcode != 0x529 && producer->opcode != 0x114))
            return 0;
        if (producer->field_2c != t->field_2c) {
            if (!(tls_850->flags & 0x40))
                return 0;
        } else if (HasOtherUse(def, t)) {
            return 0;
        }
    }

    unsigned id = Definition(t->dst);
    for (unsigned i = 0; i < Uses()[id].count; ++i) {
        Tuple **link = Uses()[id].list[i].link;
        Tuple *use = Uses()[id].list[i].instruction;
        if ((*link)->operandFlags & 0x80)
            continue;
        if (use->opcode != 0x529)
            return 0;
        if (use->field_2c != t->field_2c) {
            if (!(tls_850->flags & 0x40))
                return 0;
        } else if (HasOtherUse(use->dst, t)) {
            return 0;
        }
    }

    if (!(tls_850->flags & 0x40)) {
        tagBLOCK *block = (tagBLOCK *)t->field_2c;
        for (Tuple *p = block->first->next; p != block->last; p = p->next) {
            if (!(p->flags & TUPLE_IS_INSTR))
                continue;
            unsigned op = p->opcode;
            if ((op >= 4 && op <= 9) || (op > 0xed && op <= 0xf0) ||
                (op > 0x29e && op <= 0x2a2))
                return 0;
        }
    }
    return 1;
}
