#include "func.h"
struct tagSYMBOL {
    char field_0[0x1c];
    int size;
    unsigned flags_20;
};

// Whether /GS treats a local as a buffer: more than 4 bytes, or any size when the function asks for it.
// @ 0x1005f210 forced 0,2,1,3,5,6,4
int GSBufferCandidate(tagFUNC *func, tagSYMBOL *local)
{
    if (func->symbol->flags_20 & 0x10000000)
        return 0;
    if (!(local->flags_20 & 0x4000000))
        return 0;
    if (func->flags_e4_u8 & 8)
        return 1;
    return local->size > 4;
}
