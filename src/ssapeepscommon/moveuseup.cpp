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
    union {
        struct { tagSYM *reg; void *parent; };
        __int64 value;
    };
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

static __forceinline int KindMask(unsigned char kind, int kinds)
{
    // The explicit zero branch keeps the mask in a register, as the original has it.
    int mask = (1 << kind) & kinds;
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
    if (!KindMask(Read_kind(operand), 6) && !KindMask(Read_kind(operand), 0x60))
        return false;
    if (IsRegister(operand) && (RegAttrib[Read_reg(operand)->number] & 4))
        return false;
    if (!operand->ud_link)
        return false;
    return true;
}

// The assertion keeps the address of the entry as a sum of table and offset.
static __forceinline unsigned UseCount(SsaDefUses *table, unsigned id)
{
    __assume(table != 0);
    return table[id].count;
}

// The original loads the table again for the second member; volatile keeps that load.
static __forceinline SsaUse *FirstUse(unsigned id)
{
    return (*(SsaDefUses *volatile *)&tls_114cc)[id].list;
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

// @ 0x100763a0 forced 0,1,2,3,4,6,7,8,9,10,11,14,48,49,12,13,15,16,18,19,20,21,22,25,26,27,28,29,30,32,33,34,35,36,37,44,42,43,45,46,47,38,39,40,41,31~,23,24/5,17; conv ?MdmCanReplaceOperandWithReg@@YIHPAVTuple@@0PAUtagSYM@@@Z dead=2; reg s900 cl; reg id ecx; reg dst esi; reg link eax; reg src ebx; prio src first; prio use 2; reg use edi; reg _t$1 edi; reg _t$1#2 esi; swap 115; reg s911 esi; reg s904 eax
int PpSsaMoveUseUp(Tuple *t, Tuple **out)
{
    if (tls_1073c == 1)
        return 0;
    Tuple *dst = t->dst;
    if (!IsRegister(dst) || !HasDefinition(dst))
        return 0;
    Tuple *src = t->src;
    unsigned char kind = src->kind;
    if (!IsRegister(src) && kind != 7)
        return 0;
    if ((t->opcode == 0x151 || t->opcode == 0x33c) && Size(dst->type) < 8)
        return 0;

    unsigned id = (unsigned)dst->field_14 >> 2;
    if (UseCount(tls_114cc, id) != 1)
        return 0;
    Tuple **link = tls_114cc[id].list->link;
    Tuple *use = FirstUse(id)->instruction;
    if (use->parent != t->parent || Size(use->type) > Size(t->type) ||
        use->type.BaseType() == 5)
        return 0;
    if (t->opcode == 0x161 && (Size(use->type) > Size(src->type) || ((*link)->operandFlags & 0x80)))
        return 0;
    if (!(use->flags & TUPLE_IS_INSTR) || use->kind != 0xc ||
        use->opcode == 0x529 || use->opcode == 0x52a)
        return 0;
    Tuple *useDst = use->dst;
    if (!useDst || !HasDefinition(useDst))
        return 0;

    if (kind == 7) {
        if (src->value > 0xff)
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
