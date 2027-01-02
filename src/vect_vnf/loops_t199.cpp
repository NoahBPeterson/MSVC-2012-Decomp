// Value-numbering / loop transformations of the vectoriser.
#include "vect.h"
#include "vnf.h"
#include "context.h"

// @ 0x101639a0 exact
void __fastcall VNF_WalkLoopsHelper(tagFUNC *func, Tuple *t, VNFWalkCallback callback)
{
    while (t) {
        VectInfo *info = (VectInfo *)t->field_3c;
        VNF_WalkLoopsHelper(func, (Tuple *)info->inner, callback);
        t = callback(func, t);
    }
}

