// Finds the next place where a jump leaves an exception scope, and the scope it goes to.
#include "module.h"
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "symbol.h"
class Tuple;
struct tagGRAPHNODE;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagARC {
    char field_0[8];
    tagBLOCK *source;
    tagBLOCK *sink;
};
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct ScopeExit {
    int field_0;
    ScopeExit *next;
    int field_8;
    int field_c;
    long from;
    long to;
    Tuple *target;
};
struct tagGRAPHEDGE;
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
// @ 0x101abaa0 forced 0,1,5,7,8,2,9,11,12,14,15,16,10,3,6,13/4; reg _entry$1 ecx; reg t262 eax
Tuple *FgGetNextScopeExit(Tuple **at, long *scope, tagARC **arc, Tuple **exit)
{
    Tuple *t = (*at)->next;
    tagGRAPHNODE *block = (tagGRAPHNODE *)(*at)->reg;
    while (t) {
        if (In(t->kind, 0xa0000)) {
            if (t->opcode == 0x551)
                break;
            if (t->opcode != 0x54d)
                t = Tuple::FindPrev(((tagSYMBOL *)t->src->sym)->def_37, 0x19);
        }
        if (t->kind == 0x19)
            block = (tagGRAPHNODE *)t->reg;
        t = t->next;
    }
    ScopeExit *entry = (ScopeExit *)t->field_40;
    while (entry->from != *scope)
        entry = entry->next;
    *at = entry->target;
    *scope = entry->to;
    if (exit)
        *exit = (Tuple *)entry;
    if (arc)
        *arc = (tagARC *)GrFindEdge(block, (tagGRAPHNODE *)(*at)->reg);
    return t;
}
