// Gives an exception-handling state record its number, enters it in the hash table and pushes it on the state stack.
#include "context.h"
struct _eh_info {
    _eh_info *hashNext;
    int field_4;
    _eh_info *stackNext;
    int field_c;
    unsigned flags;
    int state, previous;
};

// @ 0x10098370 forced counts entry=1000 fill; speed off
void ehstate_push(_eh_info *info)
{
    int state = tlsContext.nextState++;
    info->state = state;
    info->previous = tlsContext.ehState ? tlsContext.ehState->state : -1;
    // Spell out the remainder to retain the sign extension before division.
    _eh_info **bucket = &tlsContext.ehBuckets[state % 32];
    info->hashNext = *bucket;
    *bucket = info;
    info->stackNext = tlsContext.ehState;
    tlsContext.ehState = info;
}
