#include "tuple.h"
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
    char field_24[0x94];
    unsigned long number;
};
extern __declspec(thread) tagBV **tls_b9c0;
unsigned char FbvTestBit(tagBV *, unsigned long);

static __forceinline int HasCall(tagBLOCK *from, tagBLOCK *block)
{
    Tuple *p = block->first;
    while ((p = p->next) != block->last) {
        if (p->kind == 0xe)
            break;
    }
    return p->kind == 0xe && !FbvTestBit(tls_b9c0[from->number], block->number);
}

// @ 0x10082f10 forced 0,2,1,3,6,7,9,8,11,12,10,13,16,18,19,4,5,14,15,17
int BpCallHeuristic(tagBLOCK *from, tagBLOCK *left, tagBLOCK *right)
{
    int rightCall = HasCall(from, right);
    int leftCall = HasCall(from, left);
    if (rightCall) {
        if (!leftCall)
            return 1;
    } else if (leftCall)
        return 0;
    return -1;
}
