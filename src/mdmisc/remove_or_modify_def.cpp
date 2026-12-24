// MdmRemoveOrModifyDef (mdmisc.obj): a store to a stack slot that is followed by a load from the same slot with the
// constant 0 (opcode 0x2b5 and a constant source) is taken out, and the instruction is returned as the next one to
// look at; a definition (opcode 3) of the symbol itself with the constant is turned into the move of 0 (0x13b). The
// symbol's definition is followed back to the constant it stands for.
#include "accessors.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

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

CHECKED_READ(next)
CHECKED_READ(size)
CHECKED_READ(reg)

// The barrier keeps the load of the kind apart from the comparison.
static __forceinline int IsReg(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind == 1;
}

// @ 0x101414d0 open 95% regalloc: the build spills the target register rather than the input symbol and repeats the null test at the loop back edge
Tuple *__fastcall MdmRemoveOrModifyDef(Tuple *t, tagSYM *sym)
{
    Tuple *constant = sym->value;
    while (constant && constant->kind != 7)
        constant = constant->udLink;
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
    if (!IsReg(Read_next(src)))
        return 0;
    tagSYM *reg = dst->reg;
    if (reg != Read_next(src)->reg || sym->field_c != reg->field_c)
        return 0;
    int size = Read_size(sym);
    if (size > Read_size(Read_reg(dst)))
        return 0;
    _ReadWriteBarrier(); // Reload the offset and extent for the final comparison.
    if (sym->offset + size < reg->offset + reg->size)
        return 0;
    if (dst->next) {
        _ReadWriteBarrier(); // Test the link first, then fetch the register operand.
        if (IsReg(Read_next(dst)) && Read_next(dst)->sym->kind != 1)
            return 0;
    }
    Tuple *next = t->next;
    Tuple::Remove(t, 0);
    return next;
}
