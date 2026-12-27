// A fixed pool of recently-freed CLinkError objects: reuse them instead of freeing.
#include <cstdlib>
#include <cstring>
#include "utccom.h"

static __forceinline volatile int &Kept() { return RecycleData[RecycledLinkError].count; }

// @ 0x10224190 exact
void CLinkError::operator delete(void *p)
{
    if (Kept() < 5) {
        memset(p, 0, 0x30);
        RecycleData[RecycledLinkError].objects[Kept()] = p;
        Kept()++;
    } else {
        free(p);
    }
}
