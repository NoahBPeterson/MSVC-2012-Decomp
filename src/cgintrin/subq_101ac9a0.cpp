#include "accessors.h"

enum tagMEMPOOL { NoPool = 0 };
enum { KIND_LABEL = 0x1a };                        // Tuple::kind
enum { TUPLE_IS_INSTR = 1 };                       // Tuple::flags

struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// Declared here for Copy, which tuple.h has with an int.
class Tuple {
public:
    void *vtable;
    Tuple *next;                                   // 0x04
    unsigned long opcode;                          // 0x08
    unsigned char kind;                            // 0x0c
    unsigned char flags;                           // 0x0d
    char field_e[2];
    TupleType type;                                // 0x10
    int field_14;
    Tuple *prev;                                   // 0x18
    char field_1c[8];
    tagSYM *sym;                                   // 0x24
    int field_28;
    tagSYM *indirectSym;                           // 0x2c
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
    int field_38;                                  // 0x38
    int field_3c;                                  // 0x3c

    static Tuple *FindNext(Tuple *, unsigned char kind);
    static int CmpLeafs(Tuple *, Tuple *);         // 0: equal
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeInstr(unsigned long opcode, TupleType, void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *AppendSrc(Tuple *, Tuple *);
};

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x28];
    int field_28;                                  // 0x28: the variable the symbol belongs to
    char field_2c[0x1b];
    unsigned short field_47_0 : 2;                 // 0x47
    unsigned short field_47_2 : 1;
};
#pragma pack(pop)

extern TupleType g_103fa5dc;

int ItfKilledInRange(Tuple *, Tuple *, Tuple *);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

CHECKED_READ(sym)
CHECKED_READ(indirectSym)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)


static __forceinline unsigned Bit(Tuple *t)
{
    unsigned bit = Read_indirectSym(t)->field_47_2;
    __assume(t != 0);
    return bit;
}

static __forceinline int EndsBlock(Tuple *t)
{
    if (t->kind == 0xe || t->kind == 0x11)
        return 1;
    if (t->kind == KIND_LABEL && !Bit(t))
        return 1;
    return 0;
}
static __forceinline int IsLabel(Tuple *t)
{
    return t->kind == KIND_LABEL;
}
static __forceinline int IsLabel2(Tuple *t)
{
    __assume(t != 0);
    int label = t->kind == KIND_LABEL;
    return label;
}

// @ 0x101ac9a0 open 93% other: frame:align=pad and the block order, and one instruction: the second test of the kind is `cmp cl, cl` here (c2 knows that it is a label), `cmp cl, 0x1a` in the original. A barrier after the first tests gives that cmp, but the way past the label test then runs through it too. Tried: predicates in inline helpers, switch, two reads, every copyprop and cse site off
// Looks backwards for the load that feeds a compare-and-exchange loop and puts a PREFETCHW in front of the loop.
void CgiAddPrefetchWForLockCmpXchg(Tuple *instr, Tuple **args)
{
    Tuple *load = 0;
    Tuple *address;
    Tuple *next = Tuple::FindNext(instr, 0x11);
    if (!next)
        return;
    if (!next->field_3c) {
        unsigned opcode = next->opcode;
        if (opcode != 0x54d) {
            if (opcode <= 0x5bb)
                return;
            _ReadWriteBarrier();
            if (opcode >= 0x71d)
                return;
            if (opcode == 0x627 || opcode == 0x63f || opcode == 0x6ae || opcode == 0x6af)
                return;
        }
    }
    if (!Read_sym(next->src))
        return;
    tagSYM *label = Read_sym(next->src);
    if (!label)
        return;
    for (Tuple *t = instr->prev; t; t = t->prev) {
        if (t->kind == 0xe || t->kind == 0x11)
            return;
        if (t->kind == KIND_LABEL && !Bit(t))
            return;
        if (t->kind == KIND_LABEL) {
            if (!load)
                return;
            tagSYM *target = Read_indirectSym(t);
            if (!target || label->field_28 != target->field_28)
                return;
            if (ItfKilledInRange(t, instr->prev, address->src))
                return;
            Tuple *leaf = SzoRetypeLeaf(Tuple::Copy(address, NoPool), g_103fa5dc, 0);
            Tuple::AppendSrc(Tuple::MakeInstr(0x1dc, g_103fa5dc, Tuple::InsertBefore, t), leaf);
            return;
        }
        if (t->flags & TUPLE_IS_INSTR) {
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind == 6 && src->opcode == 0x4fe && src->src && !src->indirectSym && !src->field_38
                    && !Tuple::CmpLeafs(src->src, args[0])) {
                    address = src;
                    load = t;
                }
            }
        }
    }
}
