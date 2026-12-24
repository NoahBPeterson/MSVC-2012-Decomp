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
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

CHECKED_READ(kind)
CHECKED_READ(reg)
CHECKED_READ(ud_link)

static __forceinline bool IsRegister(Tuple *operand)
{
    return Read_kind(operand) == KIND_REG && Read_reg(operand) && Read_reg(operand)->kind == 1;
}

static __forceinline bool HasDefinition(Tuple *operand)
{
    unsigned char kind = Read_kind(operand);
    if (!((1u << kind) & 0x66))
        return false;
    if (IsRegister(operand) && (RegAttrib[operand->reg->number] & 4))
        return false;
    return Read_ud_link(operand) != 0;
}

static __forceinline unsigned short Size(const TupleType &type)
{
    return type.bits & 0xfff;
}

unsigned char CCPTupCondcode(Tuple *);
Tuple *PpSsaFindDef(Tuple *, Tuple **);
int PpDstUse(Tuple *, Tuple *);
int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
void PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
void PpSsaTupRemove(Tuple *);

static __forceinline unsigned Uses(Tuple *operand)
{
    return tls_114cc[(unsigned)operand->field_14 >> 2].count;
}

// @ 0x1007fd00 open 90% layout: the producer opcode test and the condition-code dispatch form different blocks
int PpSsaSrcTest(Tuple *t, Tuple **out)
{
    if (tls_1073c == 1)
        return 0;
    Tuple *src = t->src;
    if (!IsRegister(src) || !IsRegister(src->next) ||
        src->reg->number != src->next->reg->number || !HasDefinition(src))
        return 0;
    unsigned id = (unsigned)t->dst->field_14 >> 2;
    if (tls_114cc[id].count != 1)
        return 0;
    Tuple *use = tls_114cc[id].list[0].instruction;
    if (!use)
        return 0;
    unsigned char cc = CCPTupCondcode(use);

    Tuple *def;
    Tuple *producer = PpSsaFindDef(src, &def);
    if (!producer || Size(def->type) < Size(t->type))
        return 0;
    int upper;
    switch (producer->opcode) {
    case 0x15d:
        if (Uses(def) != 2)
            return 0;
        // fall through
    case 0x15b: case 0x15c:
        upper = 0;
        break;
    case 0x162:
        if (Uses(def) != 2)
            return 0;
        // fall through
    case 0x160: case 0x161:
        upper = 1;
        break;
    default:
        return 0;
    }
    if (!IsRegister(producer->src))
        return 0;
    switch (cc) {
    case 1: case 2: case 13: case 14:
        break;
    case 3: case 4: case 5: case 6: case 11: case 12:
        if (upper)
            return 0;
        break;
    case 7: case 8: case 9: case 10:
        if (!upper)
            return 0;
        break;
    default:
        return 0;
    }

    if (Size(producer->src->type) > Size(src->type) || PpDstUse(producer->src, producer) ||
        !PpCanPropagateForward(producer->src, producer, t))
        return 0;

    t->type = producer->src->type;
    t->src->type = producer->src->type;
    t->src->next->type = producer->src->type;
    PpSsaTupReplaceSrc(t, t->src, producer->src);
    PpSsaTupReplaceSrc(t, t->src->next, producer->src);
    if (!Uses(def))
        PpSsaTupRemove(producer);
    *out = t;
    return 1;
}
