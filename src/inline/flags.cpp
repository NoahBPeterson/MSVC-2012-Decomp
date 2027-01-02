// Parent flags for inlining.
#include "tuple.h"

// @ 0x101c9f50 exact
int __fastcall InlSetParentFlags(int a, int b, int c, int d, int e, int f)
{
    if (b) a |= 1;
    if (c) a |= 0x10;
    if (d) a |= 2;
    if (e) a |= 4;
    if (f) a |= 8;
    return a;
}
