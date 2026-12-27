#include <string.h>
#include "context.h"

struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;
};
struct CommonState {
    CommonState *next;
    int state, last;
};

char *getmem(unsigned, unsigned);

static __forceinline int NewState()
{
    ++tlsContext.tls_12990;
    return tlsContext.tls_12990;
}

// @ 0x10183de0 forced 0,1,3,4,5,2; copyprop L11#1 off; order 2 3 < 4
int ComEHStatePush()
{
    CommonState *entry = tlsContext.tls_12988;
    if (entry)
        tlsContext.tls_12988 = entry->next;
    else
        entry = (CommonState *)getmem(8, sizeof(CommonState));
    entry->next = tlsContext.tls_1298c;
    tlsContext.tls_1298c = entry;
    int state = NewState();
    CommonState *top = tlsContext.tls_1298c;
    top->state = state;
    for (; entry; entry = entry->next)
        entry->last = tlsContext.tls_12990;
    return tlsContext.tls_12990;
}

// @ 0x100f1050 forced 0,2,1
void WvmEHLoInit()
{
    tlsContext.tls_12424 = 0;
    tlsContext.tls_12420 = 0;
    ((volatile int &)tlsContext.tls_1241c) = 0;
    tlsContext.tls_12998 = ((volatile int &)tlsContext.level);
    tlsContext.tryNest = 0;
    ((void * volatile&)tlsContext.tls_129a0) = 0;
    if (((tagFUNC * volatile&)tlsContext.func)->flags & 0xa00000) {
        int *table = (int *)getmem(0, ((volatile int &)tlsContext.nextState) * sizeof(int));
        ((int * volatile&)tlsContext.tls_12994) = table;
        memset(table, 0, ((volatile int &)tlsContext.nextState) * sizeof(int));
    }
}
