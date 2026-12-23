// build: ltcg
// std::vector instantiations the debug-info emitter uses, from the compiler's own headers.
// The link specializes _Reserve for the constant 1 that push_back passes.
#include <vector>
#include "pool.h"

struct tagMOD;

unsigned long dbg_vector_sink;
tagMOD *dbg_mod_sink;

// @ 0x1018b6b0 forced frame align pad; inline ?_Xlen@?$vector@KV?$UTCPoolAllocator@$07K@@@std@@IBEXXZ#1 no
void reserve_ulong_pool8(std::vector<unsigned long, UTCPoolAllocator<8, unsigned long> > *v, unsigned long x)
{
    v->push_back(x);
    dbg_vector_sink = v->size();
}

// @ 0x1018b810 forced frame align pad; inline ?_Xlen@?$vector@KV?$UTCPoolAllocator@$03K@@@std@@IBEXXZ#1 no
void reserve_ulong_pool4(std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > *v, unsigned long x)
{
    v->push_back(x);
    dbg_vector_sink = v->size();
}

// @ 0x1018c840 forced frame align pad; inline ?_Xlen@?$vector@PAUtagMOD@@V?$UTCPoolAllocator@$03PAUtagMOD@@@@@std@@IBEXXZ#1 no
void reserve_modptr_pool4(std::vector<tagMOD *, UTCPoolAllocator<4, tagMOD *> > *v, tagMOD *x)
{
    v->push_back(x);
    dbg_mod_sink = v->front();
}
