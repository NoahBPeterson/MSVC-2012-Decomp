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

static __forceinline unsigned Bit(Tuple *t)
{
    unsigned bit = Read_indirectSym(t)->field_47_2;
    __assume(t != 0);
    return bit;
}

// @ 0x101ac9a0 forced 0,1,9,10,11,12,13,14,17,18,19,20,27,28,29,30,31,15,37,16,32/2,3,4,5,6,7,8,21,22,23,24,25,26,33,34,35,36; frame align pad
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
            __assume(next != 0);                    // keeps the two halves of the range test apart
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
