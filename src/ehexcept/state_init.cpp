#include "context.h"
struct _eh_info {
    _eh_info *hashNext;
    int field_4;
    _eh_info *stackNext;
    int field_c;
    unsigned flags;
    int state, previous;
};

// @ 0x100c5630 exact
void init_ehinfo()
{
    tlsContext.ehFlagInits = 0;
    tlsContext.tls_db1c = 0;
    tlsContext.asynchronousEh = 0;
    tlsContext.ehFlags = 0;
    tlsContext.nextState = 0;
    tlsContext.tls_db30 = 0;
    tlsContext.tls_db20 = 0;
    tlsContext.tls_db38 = 0;
    tlsContext.tls_db3c = 0;
    tlsContext.ehState = 0;
    tlsContext.dtorCount = 0;
    tlsContext.funcletCount = 0;
    for (int i = 0; i < 32; ++i)
        tlsContext.ehBuckets[i] = 0;
}
