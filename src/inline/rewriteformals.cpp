// Replaces the formal parameters in a list of instructions, and in the lists that these hold.
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int Among(signed char kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "symbol.h"
#include "accessors.h"
CHECKED_READ(def)
CHECKED_READ(next)

struct tagFUNCBODY { char field_0[0x1c]; Tuple *list; };
struct tagFUNC { char field_0[8]; tagFUNCBODY **body; };
struct tagFUNCSYM { char field_0[0x34]; tagFUNC *func; };
struct tagSCOPEITEM { int field_0; tagFUNCSYM *sym; };
void RewriteFormal(Tuple *t, Tuple *leaf, Tuple *(*replace)(Tuple *, Tuple *, Tuple *));
// @ 0x100b99e0 forced 0,1,17,18,2,3,5,7,8,11,12,13,16~,9,10,14,15,4/6; frame align pad
void RewriteFormals(Tuple *t)
{
    do {
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x555)
            RewriteFormals((Tuple *)t->field_3c);
        else if (t->opcode == 0x579) {
            RewriteFormals((*((tagSCOPEITEM *)t->field_3c)->sym->func->body)->list);
            Tuple::ClearLinenumbers((*((tagSCOPEITEM *)t->field_3c)->sym->func->body)->list, 0);
        } else if (t->opcode == 0x58d)
            RewriteFormals((Tuple *)t->field_3c);
        Tuple *next;
        for (Tuple *leaf = t->src; leaf; leaf = next) {
            next = leaf->next;
            if (In(leaf->kind, 0xc) && leaf->sym->kind == 5)
                RewriteFormal(t, leaf, Tuple::ReplaceSrc);
        }
        for (Tuple *leaf = t->dst; leaf; leaf = next) {
            next = leaf->next;
            if (1 << leaf->kind & 0xc && leaf->sym->kind == 5)
                RewriteFormal(t, leaf, Tuple::ReplaceDst);
        }
    } while ((t = t->next) != 0);
}
