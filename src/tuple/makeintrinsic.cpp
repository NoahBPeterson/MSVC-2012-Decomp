// Builds an intrinsic instruction with up to four sources.
#include "context.h"
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned, unsigned);
unsigned long MapOpcode(unsigned long);

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    char field_14[12];
    unsigned short line, field_22;

    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, Insert, Tuple *);
};
class IntrinsicTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_24[12];
    Tuple *src, *dst;
    char field_38[0x10];
    unsigned short intrinsic;
    char field_4a[6];
    IntrinsicTuple() : Tuple(18) {}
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

// @ 0x100bb8e0 forced 0,2,3,4,5,7,9,11,13,14,15,1,6,8,10,12; frame align pad
Tuple *Tuple::MakeIntrinsic(unsigned long, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *c, Tuple *d,
                            unsigned short intrinsic, Insert insert, Tuple *where)
{
    IntrinsicTuple *t = allocateTuple<IntrinsicTuple>(tlsContext.freeTuples[0x50]);
    t->flags |= 1;
    t->opcode = MapOpcode(0x553);
    t->type = type;
    t->intrinsic = intrinsic;
    if (dst)
        t->dst = UseLeaf(dst);
    if (a)
        t->src = UseLeaf(a);
    if (b) {
        Tuple *last = t->src;
        last->next = UseLeaf(b);
    }
    if (c) {
        Tuple *last = t->src->next;
        last->next = UseLeaf(c);
    }
    if (d) {
        Tuple *last = t->src->next->next;
        last->next = UseLeaf(d);
    }
    AppendSrcInstrMemRefRegs(t);
    if (insert)
        insert(where, t);
    t->line = ((unsigned short &)tlsContext.line);
    return t;
}
