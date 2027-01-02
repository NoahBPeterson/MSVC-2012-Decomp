// Skip an exception region and its second boundary when the first is a 0x573 marker.
#include "tuple.h"

// @ 0x101c2780 forced 0,1,2,3,4,6,7,8,9,10,11,5; reg start esi; reg end ecx; reg id edx
Tuple *__fastcall FgSkipExceptBlock(Tuple *start)
{
    Tuple *boundary = start->next;
    while (boundary->kind != 0x14 || boundary->field_3c != start->field_3c)
        boundary = boundary->next;
    if (boundary->opcode != 0x573)
        return boundary;

    Tuple *end = boundary->next;
    int id = start->field_3c;
    while (end->kind != 0x14 || end->field_3c != id)
        end = end->next;
    return end;
}
