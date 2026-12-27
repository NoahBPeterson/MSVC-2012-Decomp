#include "control_types.h"
#include "context.h"

struct tagBV {
    void *head;
    unsigned char pool;
};
struct LoopInfo {
    char field_0[0x60];
    tagBV *bits_60, *bits_64;
    char field_68[0x80];
};
class DoLoopTuple : public OpTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    DoLoopTuple() : OpTuple(31) {}
};
class SwitchTuple : public OpTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *cases;
    char field_44[16];
    SwitchTuple() : OpTuple(19) {}
};
class ReturnTuple : public OpTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    ReturnTuple() : OpTuple(15) {}
};
extern TupleType g_103f3874;
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);

// The linked routine specializes both the opcode and insertion callback.
// @ 0x10086f20 forced 0,1,3/2
Tuple *Tuple::MakeDoLoop(unsigned long, Insert, Tuple *where)
{
    DoLoopTuple *t = new (MP_HEAP) DoLoopTuple;
    t->flags |= 1;
    t->loop = (LoopInfo *)getmem(MP_HEAP, sizeof(LoopInfo));
    t->opcode = MapOpcode(0x556);
    t->type = g_103f3874;
    tagBV *a = BvAllocPbv(MP_LOOP);
    a->pool = MP_LOOP;
    tagBV *b = BvAllocPbv(MP_LOOP);
    b->pool = MP_LOOP;
    SbvFreeList(a);
    SbvFreeList(b);
    t->loop->bits_60 = a;
    t->loop->bits_64 = b;
    CompleteInstr(where, t, InsertAfter);
    return t;
}

// @ 0x101664c0 forced 0,1,3,4,5,6,7,2
Tuple *Tuple::MakeSwitch(unsigned long op, TupleType type, Tuple *src, Tuple *target,
                         Tuple *, Insert insert, Tuple *where)
{
    SwitchTuple *t = new (MP_HEAP) SwitchTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->cases = 0;
    t->defaultTarget = target;
    if (target)
        AddToBranchList(target, t);
    if (src)
        t->src = UseLeaf(src);
    CompleteInstr(where, t, insert);
    return t;
}

// @ 0x101813a0 forced 0,1,3,4,5,6,7,2
Tuple *Tuple::MakeReturn(unsigned long op, TupleType type, Tuple *, Tuple *src,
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
