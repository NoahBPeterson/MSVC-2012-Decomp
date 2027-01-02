// Symbol and instruction-list helpers in misc.obj.
#include "symbol.h"
#include "func.h"

struct tagSYMLIST {
    int field_0;
    tagSYM *sym;
};

struct FuncTuples { int field_0[7]; Tuple *first; };   // first at 0x1c
struct FuncHead { FuncTuples *tuples; };

// @ 0x101d5ef0 exact
int __fastcall MscCompareSymPriority(tagSYMLIST *a, tagSYMLIST *b)
{
    tagSYM *sa = a->sym;
    tagSYM *sb = b->sym;
    unsigned pa = ((int)sa->priority_5d * 1000000 + 10000) / sa->weight;
    unsigned pb = ((int)sb->priority_5d * 1000000 + 10000) / sb->weight;
    if (pa == pb)
        return 0;
    return pa < pb ? 1 : -1;
}

// MscTupListFindSym (0x101d6ca0) is in misc/tuplistfindsym_ltcg.cpp: it needs the whole-program link.

// @ 0x101d5fb0 exact
int __fastcall MscIsAsmOnly(tagFUNC *f)
{
    for (Tuple *t = ((FuncHead *)f->head)->tuples->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->kind == 0x15 && t->opcode == 0x555)
            continue;
        if (t->kind != 0x11)
            return 0;
    }
    return 1;
}
