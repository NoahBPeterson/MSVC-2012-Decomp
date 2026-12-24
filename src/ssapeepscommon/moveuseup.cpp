// The copy operation here takes tagMEMPOOL, and the operand can hold an immediate.
enum tagMEMPOOL { MEMPOOL_DEFAULT };
enum { KIND_REG = 1, TUPLE_IS_INSTR = 1 };
struct tagSYM;
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    unsigned field_14;
    union { Tuple *prev, *ud_link; };
    unsigned operandFlags;
    char field_20[8];
    union { tagSYM *reg; int low; };
    union { void *parent; int high; };
    Tuple *src, *dst;

    static void Unlink(Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
};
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

static __forceinline unsigned short Size(const TupleType &type)
{
    return type.bits & 0xfff;
}

int MdmCanReplaceOperandWithReg(Tuple *, Tuple *, tagSYM *);
int MdmCanReplaceRegWithImmed(Tuple *, Tuple *, Tuple *);
int ItfMovableInRange(Tuple *, Tuple *, Tuple *);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);
void PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
void PpSsaTupRemove(Tuple *);

// @ 0x100763a0 open 90% layout: the split operand masks, use eligibility tests and immediate path have different block placement
int PpSsaMoveUseUp(Tuple *t, Tuple **out)
{
    if (tls_1073c == 1)
        return 0;
    Tuple *dst = t->dst;
    if (!IsRegister(dst) || !HasDefinition(dst))
        return 0;
    Tuple *src = t->src;
    unsigned char kind = src->kind;
    if (!(kind == KIND_REG && src->reg && src->reg->kind == 1) && kind != 7)
        return 0;
    if ((t->opcode == 0x151 || t->opcode == 0x33c) && Size(dst->type) < 8)
        return 0;

    unsigned id = (unsigned)dst->field_14 >> 2;
    if (tls_114cc[id].count != 1)
        return 0;
    Tuple **link = tls_114cc[id].list[0].link;
    Tuple *use = tls_114cc[id].list[0].instruction;
    if (use->parent != t->parent || Size(use->type) > Size(t->type) ||
        use->type.BaseType() == 5)
        return 0;
    if (t->opcode == 0x161 && (Size(use->type) > Size(src->type) || ((*link)->operandFlags & 0x80)))
        return 0;
    if (!(use->flags & TUPLE_IS_INSTR) || use->kind != 0xc ||
        use->opcode == 0x529 || use->opcode == 0x52a)
        return 0;
    if (!use->dst || !HasDefinition(use->dst))
        return 0;

    if (kind == 7) {
        // Signed 64-bit upper bound. Negative immediates pass this test.
        if (src->high > 0 || (!src->high && (unsigned)src->low > 0xff))
            return 0;
        if (!MdmCanReplaceRegWithImmed(use, *link, src))
            return 0;
    } else if (!MdmCanReplaceOperandWithReg(use, *link, src->reg)) {
        return 0;
    }
    if (t->next != use && !ItfMovableInRange(t->next, use->prev, use))
        return 0;

    Tuple::Unlink(use);
    Tuple::InsertAfter(t, use);
    TupleType type = (*link)->type;
    Tuple *value = SzoRetypeLeaf(Tuple::Copy(src, MEMPOOL_DEFAULT), type, 0);
    PpSsaTupReplaceSrc(use, *link, value);
    PpSsaTupRemove(t);
    *out = use;
    return 1;
}
