#include "symbol.h"
struct tagSYMBOL;

// 1 when a member of the parameter holds a pointer.
// @ 0x101b0bf0 forced 0,4,1,2,3,5
int GSPODParamHasPtrMember(tagSYM *sym, tagSYMBOL *)
{
    int found = 0;
    for (; sym; sym = sym->next)
        if (sym->flags_a & 8)
            found = 1;
    return found;
}
