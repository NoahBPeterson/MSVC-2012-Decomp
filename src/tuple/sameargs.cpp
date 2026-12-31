#include "tuple.h"
struct tagCALLSIGNATURETYPE {
    int type;
    int kind;
};

// 1 when the first `count` arguments of two call signatures agree.
// @ 0x100eddb0 exact
int Tuple::SameArgsInCallSignature(int count, tagCALLSIGNATURETYPE *a, tagCALLSIGNATURETYPE *b)
{
    for (int i = 0; i < count; i++)
        if (a[i].type != b[i].type || a[i].kind != b[i].kind)
            return 0;
    return 1;
}
