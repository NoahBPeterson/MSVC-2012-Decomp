// A fixed pool of recently-freed CLinkError objects: reuse them instead of freeing.
#include <cstdlib>
#include <cstring>
#include "utccom.h"

extern volatile int g_103e5f00;
extern void *g_103e5f04[];

// @ 0x10224190 exact
void CLinkError::operator delete(void *p)
{
    if (g_103e5f00 < 5) {
        memset(p, 0, 0x30);
        g_103e5f04[g_103e5f00] = p;
        g_103e5f00++;
    } else {
        free(p);
    }
}
