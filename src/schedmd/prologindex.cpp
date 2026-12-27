// The index of a tuple in the scheduler's prolog list, or -1 when it is not there.
#include "tuple.h"
#include "context.h"

// @ 0x100e6490 exact
int __fastcall SchmdProLogListIndex(Tuple *t)
{
    int i = 0;
    int count = tlsContext.tls_11cac;
    if (count <= 0)
        return -1;
    do {
        if (t == tlsContext.saved[i])
            return i;
        ++i;
    } while (i < count);
    return -1;
}
