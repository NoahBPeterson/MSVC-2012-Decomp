#include "tuple.h"
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagEIT {
    char field_0[0x10];
    tagEIT *next;
};

// @ 0x101824d0 forced 0,2,3,1
void AddEITToEmitList(tagEIT *item)
{
    if (tlsContext.tls_12420)
        tlsContext.tls_12420->next = item;
    else
        tlsContext.tls_1241c = item;
    tlsContext.tls_12420 = item;
    _ReadWriteBarrier(); // Publish the tail before incrementing the count.
    ++((unsigned &)tlsContext.tls_12424);
}

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
struct tagMOD {
    char field_0[0x388];
    unsigned char flags;
};

// @ 0x100c5750 forced 0,2,3,1,4,5
int WvmEHIsUnmanaged(tagSYMBOL *sym)
{
    if ((!sym || !(sym->flags & 0x1000000)) && !(tlsContext.module->flags & 4))
        return 1;
    return 0;
}

extern TupleType g_103fa150;

// @ 0x101b3230 forced frame align pad; conv ?MakeSwitch@Tuple@@SIPAV1@KVTupleType@@PAV1@11P6IX11@Z1@Z dead=4
Tuple *ExceptMakeScopeExit(void (*insert)(Tuple *, Tuple *), Tuple *where, Tuple *target)
{
    return Tuple::MakeSwitch(0x551, g_103fa150, 0, target, 0, insert, where);
}
