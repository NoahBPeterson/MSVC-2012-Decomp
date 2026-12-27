// Target-specific register-dependence stall counts.
#include "context.h"
struct tagSYM;
struct tagDAGEDGE {
    char field_0[0x14];
    unsigned short stallCount;      // 0x14
};

extern const short g_1000648c[];    // table of output-dependence stalls, by unit index

// Raise the edge's stall count to the target's count for the current functional unit.
// @ 0x100e53a0 forced 0,2,1
void __fastcall SchmdAdjustRegOutputDepStall(tagSYM *, tagDAGEDGE *edge)
{
    int unit = tlsContext.tls_11c48;
    int stalls = g_1000648c[unit];
    if (stalls <= edge->stallCount)
        return;
    edge->stallCount = (unsigned short)stalls;
}
