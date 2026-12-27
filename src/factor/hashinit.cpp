// The table the factoring pass hashes its facts into.
#include "context.h"

// Empty the fact hash.
// @ 0x1018f600 exact
void FactHashInit()
{
    for (int i = 0; i < 16; i++)
        tlsContext.tls_dc00[i] = 0;
}
