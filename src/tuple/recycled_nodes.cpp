#include "instruction_types.h"
#include "context.h"
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned, unsigned);
extern const int Vex_Opcodes[];

class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym, *reg;
    RegTuple() : Tuple(1) {}
};
class SymTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym;
    unsigned field_28;
    SymTuple() : Tuple(2) {}
};
class PragmaTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_24[12];
    PragmaTuple() : Tuple(22) {}
};
class ExceptTuple : public OpTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    ExceptTuple() : OpTuple(20) {}
};

template<class T> __forceinline T *allocateTuple(Tuple *&freeList)
{
    Tuple *p = freeList;
    if (p) {
        freeList = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(0, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) T;
}

__forceinline unsigned long mappedOpcode(unsigned long op)
{
    if (tlsContext.module->vex && op - 1 <= 0x4f3)
        op = Vex_Opcodes[op];
    return op;
}

// @ 0x10093320 forced 0,1,3,6,2/4,5
Tuple *Tuple::MakeReg(unsigned long op, TupleType type, tagSYM *sym, tagSYM *reg)
{
    RegTuple *t = allocateTuple<RegTuple>(tlsContext.freeTuples[0x2c]);
    t->opcode = mappedOpcode(op);
    t->type = type;
    t->sym = sym;
    t->reg = reg;
    return t;
}

// @ 0x100cf500 forced 0,1,3,6,2/4,5; frame align pad
Tuple *Tuple::MakeSym(unsigned long op, TupleType type, tagSYM *sym)
{
    SymTuple *t = allocateTuple<SymTuple>(tlsContext.freeTuples[0x2c]);
    t->opcode = mappedOpcode(op);
    t->type = type;
    t->sym = sym;
    return t;
}

// @ 0x10097a00 forced 0,2,3,6,1/4,5
Tuple *Tuple::MakePragma(unsigned long op)
{
    PragmaTuple *t = allocateTuple<PragmaTuple>(tlsContext.freeTuples[0x30]);
    t->opcode = mappedOpcode(op);
    t->line = 0;
    return t;
}

// @ 0x100bb850 forced 0,2,3,6,1/4,5
Tuple *Tuple::MakeExcept(unsigned long op, TupleType type)
{
    ExceptTuple *t = allocateTuple<ExceptTuple>(tlsContext.freeTuples[0x40]);
    t->flags |= 1;
    t->opcode = mappedOpcode(op);
    t->type = type;
    t->line = ((unsigned short &)tlsContext.line);
    return t;
}
