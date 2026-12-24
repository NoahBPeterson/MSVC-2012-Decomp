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

// volatile: the original reads the kind and the register again in each of these tests.
static __forceinline unsigned char KindInMemory(Tuple *operand)
{
    return *(volatile unsigned char *)&operand->kind;
}
static __forceinline tagSYM *RegInMemory(Tuple *operand)
{
    return *(tagSYM *volatile *)&operand->reg;
}

static __forceinline bool IsRegister(Tuple *operand)
{
    if (KindInMemory(operand) != KIND_REG)
        return false;
    tagSYM *reg = RegInMemory(operand);
    return reg && reg->kind == 1;
}

static __forceinline bool HasDefinition(Tuple *operand, unsigned number)
{
    unsigned char kind = Read_kind(operand);
    if (!((1u << kind) & 0x66))
        return false;
    if (kind == KIND_REG) {
        tagSYM *reg = Read_reg(operand);
        if (reg && reg->kind == 1 && (RegAttrib[number] & 4))
            return false;
    }
    if (!operand->ud_link)
        return false;
    return true;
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
    unsigned id = (unsigned)operand->field_14 >> 2;
    __assume(id != 0);
    return tls_114cc[id].count;
}

// Whether a branch on condition cc gives the same answer for the operand before its extension.
static __forceinline bool Allowed(unsigned char cc, int upper)
{
    switch (cc) {
    case 1: case 2: case 13: case 14:
        break;
    case 7: case 8: case 9: case 10:
        if (!upper)
            return false;
        break;
    case 3: case 4: case 5: case 6: case 11: case 12:
        if (upper)
            return false;
        break;
    default:
        return false;
    }
    return true;
}

// @ 0x1007fd00 open 93% other: byte-exact but for its cold piece, 13 bytes at 102cd2dd that only the jump table reaches: data/functions.csv lists it as a function of its own, so the check allows no cold piece here. With layout 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,42,43,19,20,21,22,23,24,25,27,28,29,30,31,32,35,36,37,38,39,41,26,40/33,34; reg _upper$1 edx; reg t579 ecx; reg t597 ecx; reg t582 ecx; reg t615#3 edx nothing else differs
int PpSsaSrcTest(Tuple *t, Tuple **out)
{
    if (tls_1073c == 1)
        return 0;
    Tuple *src = t->src;
    Tuple *second;
    if (!IsRegister(src) || !IsRegister(second = src->next))
        return 0;
    unsigned number = RegInMemory(src)->number;
    if (number != second->reg->number || !HasDefinition(src, number))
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
    switch ((unsigned)producer->opcode) {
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
    Tuple *value = producer->src;
    if (!IsRegister(producer->src))
        return 0;
    if (!Allowed(cc, upper))
        return 0;

    if (Size(value->type) > Size(src->type) || PpDstUse(producer->src, producer) ||
        !PpCanPropagateForward(producer->src, producer, t))
        return 0;

    t->type = producer->src->type;
    t->src->type = producer->src->type;
    Tuple *last = t->src->next;
    last->type = producer->src->type;
    PpSsaTupReplaceSrc(t, t->src, producer->src);
    PpSsaTupReplaceSrc(t, t->src->next, producer->src);
    if (!Uses(def))
        PpSsaTupRemove(producer);
    *out = t;
    return 1;
}
