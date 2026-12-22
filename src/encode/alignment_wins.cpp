#include "tuple.h"

// @ 0x101965f0 forced 0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,17,18,19,1,16; prio offset first; reg offset ebx; reg fitting esi; reg t edx; spill bytes; reg count ecx; prio count last
int AlignmentWins(Tuple *t, int offset)
{
    int count = 0, bytes = 0, fitting = 0;
    if (offset > 8)
        return 1;
    for (t = t->next; bytes < 16 && t; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && (unsigned char)t->field_24) {
            unsigned char length = (unsigned char)t->field_24;
            bytes += length;
            offset += length;
            if (bytes > 16)
                break;
            ++count;
            if (offset <= 16)
                ++fitting;
        }
        if (((1u << t->kind) & 0xa0000) || t->kind == 14 || t->kind == 15)
            break;
    }
    return count > fitting && fitting < 5;
}
