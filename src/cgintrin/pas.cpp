// Moving the set of memory locations a call or store may touch between instructions.
#include "tuple.h"

void CgiTransferDestinationPAS(Tuple *, Tuple *);
void CgiTransferSourcePAS(Tuple *, Tuple *);

// @ 0x1024f220 forced frame align pad
void CgiTransferPAS(Tuple *to, Tuple *from)
{
    CgiTransferDestinationPAS(to, from);
    CgiTransferSourcePAS(to, from);
}

// @ 0x1024ec00 exact
void CgiReverseArgs(Tuple **const args, int n)
{
    Tuple **left = args, **right = args + n - 1;
    while (left < right) {
        Tuple *tmp = *right;
        Tuple *oldLeft = *left;
        *left = tmp;
        *right = oldLeft;
        ++left;
        --right;
    }
}

// @ 0x1024b120 exact
int CgiIntrinProducesFlow(unsigned short op)
{
    int x = op;
    return x >= 0xa3 && (x <= 0xa7 || x == 0xaa || x == 0xd8 || (unsigned)(x - 843) <= 4);
}
