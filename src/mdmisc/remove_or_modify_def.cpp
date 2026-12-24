// MdmRemoveOrModifyDef (mdmisc.obj): a store to a stack slot that is followed by a load from the same slot with the
// constant 0 (opcode 0x2b5 and a constant source) is taken out, and the instruction is returned as the next one to
// look at; a definition (opcode 3) of the symbol itself with the constant is turned into the move of 0 (0x13b). The
// symbol's definition is followed back to the constant it stands for.
#include "accessors.h"

struct tagSYM;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 1 a register, 7 an integer constant
    unsigned char field_d[0x18 - 0xd];
    Tuple *udLink;                  // 0x18: the use-def link of a leaf
    unsigned char field_1c[0x24 - 0x1c];
    tagSYM *sym;                    // 0x24
    union {
        __int64 value;              // 0x28: an integer constant's value
        tagSYM *reg;                // 0x28: a register's symbol
        struct {
            int field_28;
            int field_2c;
        };
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static void Remove(Tuple *t, int how);
    static void RemoveSrc(Tuple *t, Tuple *src);
};

struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char field_9[3];
    int field_c;                    // 0x0c: the variable
    unsigned char field_10[0x24 - 0x10];
    int offset;                     // 0x24: where in the variable it begins
    int size;                       // 0x28
    unsigned char field_2c[0x3c - 0x2c];
    Tuple *value;                   // 0x3c: the leaf it was defined with
};

unsigned long __fastcall MapOpcode(unsigned long op);
Tuple *__fastcall MdmCCUsed(Tuple *t);

CHECKED_READ(size)

// The assertion after the read keeps the register a value of its own.
static __forceinline tagSYM *RegOf(Tuple *t)
{
    tagSYM *reg = t->reg;
    __assume(t != 0);
    return reg;
}

// volatile: the original reads the link again at every use.
static __forceinline Tuple *Read_next(Tuple *t) { return *(Tuple *volatile *)&t->next; }

// The assertion after the read keeps the load of the kind apart from the comparison.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The integer constant at the end of a leaf's use-def chain, or 0.
static __forceinline Tuple *FindConstant(Tuple *leaf)
{
    while (leaf) {
        if (leaf->kind == 7)
            return leaf;
        leaf = leaf->udLink;
    }
    return leaf;
}

// @ 0x101414d0 forced 0,1,4,5,2,3,10,6,7,8,9,14,15,16,17,20,21,22,23,24,25,26,27,28,11,12,13,18,19; counts entry=1000 fill; speed off; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg _dst$1 edi; reg _t$1 ebx; recalc _size$1 off; reg _src$1 esi; cse L26#2 off; reg t352 edx
Tuple *__fastcall MdmRemoveOrModifyDef(Tuple *t, tagSYM *sym)
{
    Tuple *constant = FindConstant(sym->value);
    if (!constant)
        return 0;
    Tuple *dst = t->dst;
    if (dst->kind != 1)
        return 0;
    if (t->opcode == 3) {
        if (dst->reg != sym || constant->value != 0 || MdmCCUsed(t))
            return 0;
        t->opcode = MapOpcode(0x13b);
        Tuple::RemoveSrc(t, t->src);
        return 0;
    }
    if (t->opcode != 0x2b5)
        return 0;
    if (constant->value != 0)
        return 0;
    Tuple *src = t->src;
    if (KindOf(Read_next(src)) != 1)
        return 0;
    Tuple *other = Read_next(src);
    tagSYM *reg = dst->reg;
    if (reg != other->reg || sym->field_c != reg->field_c)
        return 0;
    tagSYM *target = RegOf(dst);
    int size = Read_size(sym);
    if (size > Read_size(target))
        return 0;
    if (sym->offset + size < reg->offset + Read_size(reg))
        return 0;
    if (Read_next(dst) && KindOf(Read_next(dst)) == 1 && Read_next(dst)->sym->kind != 1)
        return 0;
    Tuple *next = t->next;
    Tuple::Remove(t, 0);
    return next;
}
