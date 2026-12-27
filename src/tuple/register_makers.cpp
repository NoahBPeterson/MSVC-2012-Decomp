#include "control_types.h"
#include "context.h"
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
tagSYM *SymMakeTmpReg(TupleType);

class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *reg;
    RegTuple() : Tuple(1) {}
};
class LabelTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_28;
    tagSYMBOL *symbol;
    char field_30[16];
    LabelTuple() : Tuple(26) {}
};

// The free list goes by the size of the tuple.
template<class T> __forceinline T *allocateNode()
{
    Tuple *p = tlsContext.freeTuples[sizeof(T)];
    if (p) {
        tlsContext.freeTuples[sizeof(T)] = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(MP_HEAP, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) T;
}

// @ 0x10113930 forced 0,2,3,1; frame align pad; reg t256 ecx; speed off
Tuple *Tuple::MakeLabel(tagSYMBOL *sym)
{
    LabelTuple *t = allocateNode<LabelTuple>();
    t->symbol = sym;
    t->opcode = 0x590;
    sym->label = t;
    t->line = 0;
    return t;
}

// @ 0x100b0030 forced 0,2,3,1
Tuple *Tuple::MakePhysReg(unsigned long number, TupleType type)
{
    tagSYM *sym = &tlsContext.registers[number];
    TupleType saved = type;
    RegTuple *t = allocateNode<RegTuple>();
    t->type = saved;
    t->sym = sym;
    t->reg = sym;
    t->opcode = 0x4fb;
    return t;
}

// @ 0x100c0170 forced 0,1,3,2
Tuple *Tuple::MakeTmpUnary(unsigned long op, TupleType type, Tuple *src, Insert insert, Tuple *where)
{
    TupleType saved = type;
    tagSYM *sym = SymMakeTmpReg(saved);
    RegTuple *dst = allocateNode<RegTuple>();
    dst->opcode = MapOpcode(0x4fb);
    dst->type = saved;
    dst->sym = sym;
    dst->reg = sym;
    Tuple *t = MakeUnary(op, type, dst, src, insert, where);
    dst->sym->definition = t;
    return t;
}
