// K8 unit selection. Reject a busy unit or an instruction that cannot share the cycle.
#include "dagnode.h"
#include "tuple.h"
#include "context.h"

struct FuncUnit {
    short limit;
    short field_2;
    int field_4;
    int avail;
};

int SchmdTupRequiresSeparaterResource(Tuple *t);

// @ 0x100e5950 forced 0,3,4,2,5,6,7,8,1; counts entry=1000 fill; speed off
short __fastcall SchmdGetK8FuncUnit(tagDAGNODE *node, tagDAGNODE **, int bias)
{
    unsigned short unit = node->unit;
    const FuncUnit &resource = ((FuncUnit *)tlsContext.functionalUnits)[unit];
    if (resource.avail >= resource.limit)
        return -1;
    if (SchmdTupRequiresSeparaterResource(node->atom)) {
        int count = tlsContext.separateIndex;
        if (count && (tlsContext.tls_11444 - count + bias) % 4 != 2 &&
            (unsigned)(tlsContext.tls_1144c - tlsContext.separateCycle) < 100)
            return -1;
    }
    return unit;
}
