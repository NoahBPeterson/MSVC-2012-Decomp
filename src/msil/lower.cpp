// build: ltcg
// MSIL lowering: the exception instruction 0x574, which the reader makes for operator 0x6ac (msil/bytes.cpp), becomes a
// return tuple with that operator.
#include "context.h"
class Tuple;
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
    unsigned char kind, flags;
    char field_e[2];
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    unsigned short line, field_22;
    char field_24[4];

    Tuple(unsigned char k) : kind(k) {}
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
    static Tuple *UseLeaf(Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
};
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_28[8];
    Tuple *src, *dst;
    char field_38[8];
    OpTuple(unsigned char k) : Tuple(k) {}
};
class ReturnTuple : public OpTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    ReturnTuple() : OpTuple(15) {}
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                                    // +0x1c
    Tuple *last;                                      // +0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                              // +0x8
    char field_c[0xd8];
    unsigned flags;                                   // +0xe4
};
extern TupleType g_103fa180;
unsigned long MapOpcode(unsigned long);

// The original was linked knowing that MakeReturn does not read its third argument, nor Remove its second. Both
// bodies (matched in files of their own) are here for the whole-program link.
__declspec(noinline) Tuple *Tuple::MakeReturn(unsigned long op, TupleType type, Tuple *, Tuple *src,
                                              Insert insert, Tuple *where)
{
    ReturnTuple *t = new (MP_HEAP) ReturnTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    if (src)
        t->src = UseLeaf(src);
    AppendSrcInstrMemRefRegs(t);
    if (insert)
        insert(where, t);
    t->line = ((unsigned short &)tlsContext.line);
    return t;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// Keep the other call shape visible to the link: PtInlMakeInlineeCopy (0x1004b210) gives the return a source and
// puts it after a call.
Tuple *MakeReturnAfterCall(TupleType type, OpTuple *call)
{
    return Tuple::MakeReturn(0x528, type, 0, call->dst, Tuple::InsertAfter, call);
}

// @ 0x101ff0c0 exact
void MSILLower(tagFUNC *func)
{
    if (!(func->flags & 0x4000000))
        return;
    Tuple *last = func->graph->last->last;
    for (Tuple *t = func->graph->first->marker->next, *next; t != last; t = next) {
        next = t->next;
        if (t->opcode == 0x574) {
            Tuple::MakeReturn(0x6ac, g_103fa180, 0, 0, Tuple::InsertBefore, t);
            Tuple::Remove(t, 0);
        }
    }
}
