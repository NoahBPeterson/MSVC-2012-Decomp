// Where a goto or a leave arrives: the nesting level of the destination (except.obj).
#include "symbol.h"
#include "flowblocks.h"
#include "try_info.h"

#pragma pack(push, 1)
#pragma pack(pop)

Tuple *SehGetScopeGotoLabel(Tuple *, Tuple *, int, void (*)(Tuple *));

// A goto's label is found through the scopes; what comes back is a tuple whose symbol (+0x2c) holds the level, as
// the branch's own symbol does: the original's rare path jumps back into the common `mov eax, [eax + 0x3b]`.
// @ 0x101a20d0 forced 0,1,2,4/3; shrinkwrap off
int SehGetDestinationLevel(Tuple *branch, Tuple *scope)
{
    if (branch->opcode != 0x54b && branch->opcode != 0x54c)
        return branch->src->sym->level;
    Tuple *label = branch->src->sym->label;
    return ((tagSYM *)SehGetScopeGotoLabel(branch, label, scope->field_3c, 0)->field_2c)->level;
}
