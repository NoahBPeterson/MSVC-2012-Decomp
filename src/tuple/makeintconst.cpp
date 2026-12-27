// build: /O2
// Makes an integer constant leaf, with the value cut to the size and signedness of its type.
#include "context.h"
struct tagSYM;
enum tagMEMPOOL { MP_HEAP = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *operator new(unsigned, tagMEMPOOL);
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line, field_22;
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *MakeIntConst(TupleType, __int64);
};
class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym, *reg;
    RegTuple() : Tuple(1) {}
};
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_24, field_28, field_2c;
    Tuple *src, *dst;
    unsigned field_38, field_3c;
    OpTuple() : Tuple(12) {}
};
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned, unsigned);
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
class IntConstTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_24;
    __int64 ival;
    IntConstTuple() : Tuple(7) {}
};
// @ 0x100ae7a0 forced 0,1,3,4,5,2,6,7; frame align on; reg t208 ecx; prio _base$1 first; copyprop L20#1 off; reg t207 eax; prio _p$1 first; ftail L19#1 off
Tuple *Tuple::MakeIntConst(TupleType type, __int64 value)
{
    Tuple *p = tlsContext.freeTuples[0x30];
    if (p) {
        tlsContext.freeTuples[0x30] = p->next;
        memset(p, 0, sizeof(IntConstTuple));
    } else {
        p = (Tuple *)getmem(0, sizeof(IntConstTuple));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    IntConstTuple *t = ::new(p) IntConstTuple;
    t->opcode = 0x4f7;
    t->type = type;
    int shift = (8 - (type.bits & 0xfff)) * 8;
    unsigned base = (type.bits >> 12) & 0x1f;
    if (base == 2 || base == 4)
        t->ival = value & (~0ULL >> shift);
    else
        t->ival = (value << shift) >> shift;
    return t;
}
