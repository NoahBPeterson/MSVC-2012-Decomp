// Vectoriser: gives the loops of a function to several threads, by moving each into a function of its own.
#include "context.h"
class Tuple;
struct tagSYMBOL;
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    void *graph;
    int field_c;
    Tuple *loops;                   // 0x10
};

void VNF_WalkLoopsHelper(tagFUNC *, Tuple *, Tuple *(*)(tagFUNC *, Tuple *));
int OtlEnqueueOutlinedFuncs(tagFUNC *, unsigned char);
void OtlFinish();
Tuple *sub_101e81c0(tagFUNC *, Tuple *);

// @ 0x101e8880 exact
void sub_101e8880(tagFUNC *func)
{
    tlsContext.tls_11568 = 0;
    VNF_WalkLoopsHelper(func, func->loops, sub_101e81c0);
    OtlEnqueueOutlinedFuncs(func, 0);
    OtlFinish();
}
