// Entry of an exception handler: the callee-saved registers get a definition there, so that nothing is kept in them
// over the handler (lglobmd.obj).
#include <string.h>
#include "context.h"

enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};
extern TupleType g_103fa804;

#pragma pack(push, 1)
struct tagSYM {                                 // 100 bytes; registers are the first of a table
    TupleType type;                             // +0
    char field_4[5];
    unsigned char flags_9;                      // +9
    char field_a[0x16];
    int regNumber;                              // +0x20
    char field_24[0x40];
};
#pragma pack(pop)

char *getmem(unsigned pool, unsigned size);
unsigned long MapOpcode(unsigned long op);

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *operator new(unsigned, tagMEMPOOL);
    friend class RegTuple *NewReg(unsigned long op, TupleType type, tagSYM *sym);
public:
    Tuple *next;                                // +4
    unsigned long opcode;                       // +8
    unsigned char kind, flags, allocationFlags, condition;  // +0xc
    TupleType type;                             // +0x10
    int field_14;
    Tuple *prev;                                // +0x18
    unsigned operandFlags;
    unsigned short line, field_22;
    Tuple(unsigned char k) : kind(k) {}

    static Tuple *MakeExcept(unsigned long op, TupleType type);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *AppendDst(Tuple *instr, Tuple *dst);
    static void InsertAfter(Tuple *where, Tuple *t);
};
class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym, *reg;                          // +0x24
    RegTuple() : Tuple(1) {}
};

// Read again for the flags: the original loads the table's address twice, both times before it reads through the first.
// A barrier between two plain reads keeps the second behind the read of the number, so this one stays volatile.
static __forceinline int RegNumber(unsigned r) { return (*(tagSYM *volatile *)&tlsContext.registers)[r].regNumber; }

inline void *__cdecl operator new(unsigned, void *p) { return p; }

// Two copies of Tuple::MakeReg: the original inlined Tuple::operator new into the second only.
static __forceinline RegTuple *NewReg(unsigned long op, TupleType type, tagSYM *sym)
{
    RegTuple *t = new(MP_HEAP) RegTuple;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->sym = sym;
    t->reg = sym;
    return t;
}

static __forceinline RegTuple *NewRegInline(unsigned long op, TupleType type, tagSYM *sym)
{
    Tuple *p = tlsContext.freeTuples[0x2c];
    if (p) {
        tlsContext.freeTuples[0x2c] = p->next;
        memset(p, 0, sizeof(RegTuple));
    } else {
        p = (Tuple *)getmem(MP_HEAP, sizeof(RegTuple));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    RegTuple *t = ::new(p) RegTuple;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->sym = sym;
    t->reg = sym;
    return t;
}

// A physical register's operand, made in place. The original stores the type to the stack and never reads it there. c2
// keeps such a store when the type's address goes to a function, also from a branch it later folds away. The check on
// `op` is a guess that does this; for the constant opcode it leaves no code.
static __forceinline Tuple *PhysReg(unsigned long op, unsigned number, const TupleType &type)
{
    if (op == 0 && TupleType::EquivType(type, g_103fa804))
        return 0;
    return NewReg(op, type, &tlsContext.registers[number]);
}
static __forceinline Tuple *PhysRegInline(unsigned long op, unsigned number, const TupleType &type)
{
    if (op == 0 && TupleType::EquivType(type, g_103fa804))
        return 0;
    return NewRegInline(op, type, &tlsContext.registers[number]);
}

// @ 0x100bfa00 forced 0,1,8,9,10,11,12,13,14,16,18,19,20,21,22,2,3,5,7,15,6,17,4; cse L11#2 off; cse L23#2 off; swap 138; swap 151; reg t675 ecx; reg t680 ecx; reg s402 ecx; reg s405 ecx; reg t691 edx; reg t692 edx
void LmdBeginHandleEntry(Tuple *entry)
{
    TupleType type;                             // one for both loops: the original has one stack slot for it
    Tuple *instr = Tuple::MakeExcept(0x577, tlsContext.registers[5].type);
    Tuple::AppendDst(instr, Tuple::MakePhysReg(5, tlsContext.registers[5].type));
    Tuple::InsertAfter(entry, instr);

    instr = 0;
    for (unsigned r = 1; r <= 16; ++r)
        if (tlsContext.registers[RegNumber(r)].flags_9 & 0x10) {
            type = tlsContext.registers[r].type;
            Tuple *reg = PhysReg(0x4fb, r, type);
            if (!instr)
                instr = Tuple::MakeExcept(0x577, tlsContext.registers[1].type);
            Tuple::AppendDst(instr, reg);
        }
    if (instr)
        Tuple::InsertAfter(entry, instr);

    instr = 0;
    for (unsigned r = 0x70; r <= 0x7f; ++r)
        if (tlsContext.registers[RegNumber(r)].flags_9 & 0x10) {
            type = tlsContext.registers[r].type;
            Tuple *reg = PhysRegInline(0x4fb, r, type);
            if (!instr)
                instr = Tuple::MakeExcept(0x577, tlsContext.registers[r].type);
            Tuple::AppendDst(instr, reg);
        }
    if (instr)
        Tuple::InsertAfter(entry, instr);

    instr = Tuple::MakeExcept(0x577, tlsContext.registers[0x161].type);
    Tuple::AppendDst(instr, Tuple::MakePhysReg(0x161, tlsContext.registers[0x161].type));
    Tuple::InsertAfter(entry, instr);
}
