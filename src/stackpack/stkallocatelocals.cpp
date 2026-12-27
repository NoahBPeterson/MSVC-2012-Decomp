// Allocates stack space for everything a function's instructions use.
#include "accessors.h"
#include "context.h"
CHECKED_READ(line)
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
#include "tuple.h"
#pragma pack(push, 1)
struct tagSYMBOL;
#pragma pack(pop)
struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind, flags, field_a, field_b;
    tagSYM *equiv;
};
struct Block { char field_0[0x1c]; Tuple *marker; };
struct Graph { Block *first; };
struct tagFUNC {
    char field_0[8];
    Graph *graph;
    char field_c[0x3c];
    unsigned lineBase;
    char field_4c[0x98];
    unsigned flags;
};
struct ProfileState { tagSYM *profileSym; };
CHECKED_READ(profileSym)

class StackPack {
    void StkAllocateAutomatic(tagSYMBOL *);
    void StkAllocateTemp(tagSYM *);
    void StkAllocateInstrLocals(Tuple *, int);
    void StkAllocateLocals(tagFUNC *, int);
};
struct ExtraLocals { char field_0[0x14]; tagSYMBOL *symbol; };
struct ProfileOperands { char field_0[0x20]; Tuple *first, *second, *third, *fourth; };

static __forceinline bool isProfileBranch(Tuple *t)
{
    if (t->field_3c || t->opcode == 0x54d)
        return true;
    return (unsigned)t->opcode > 0x5bb && (unsigned)t->opcode < 0x71d &&
        t->opcode != 0x627 && t->opcode != 0x63f && t->opcode != 0x6ae && t->opcode != 0x6af;
}
// @ 0x1017c7c0 forced 0,1,2,4,5,9,31,38,39,40,47,3,32,33,6,7,8/10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,34,35,36,37,41,42,43,44,45,46; conv ?StkAllocateAutomatic@StackPack@@AAEXPAUtagSYMBOL@@@Z dead=0; conv ?StkAllocateTemp@StackPack@@AAEXPAUtagSYM@@@Z dead=0; conv ?StkAllocateInstrLocals@StackPack@@AAEXPAVTuple@@H@Z dead=0
void StackPack::StkAllocateLocals(tagFUNC *func, int allocate)
{
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        ((unsigned &)tlsContext.line) = t->line;
        if (Read_line(t))
            ((unsigned &)tlsContext.sourceLine) = Read_line(t) + func->lineBase;
        if (t->flags & TUPLE_IS_INSTR) {
            StkAllocateInstrLocals(t, allocate);
            if (t->opcode == 0x57e) {
                ExtraLocals *extra = *(ExtraLocals **)t->field_3c;
                if (extra->symbol && allocate)
                    StkAllocateAutomatic(extra->symbol);
            }
            if (tlsContext.profileMode == 1) {
                ProfileOperands *ops;
                tagSYM *a = 0, *b = 0;
                if (IsKind(t->kind, 0x11) && isProfileBranch(t)) {
                    ops = (ProfileOperands *)t->field_28;
                    if (ops && ops->third) {
                        a = ops->first->sym;
                        b = ops->second->sym;
                    }
                } else if (IsKind(t->kind, 0xe)) {
                    ops = (ProfileOperands *)t->field_28;
                    if (ops && ops->first) {
                        a = ops->third->sym;
                        b = ops->fourth->sym;
                    }
                }
                if (a) {
                    if (a->kind == 3) {
                        StkAllocateTemp(a);
                        StkAllocateTemp(b);
                    } else if (allocate) {
                        StkAllocateAutomatic(a->symbol);
                        StkAllocateAutomatic(b->symbol);
                    }
                }
            }
        }
        if (allocate && t->kind == 0x15)
            for (Tuple *in = t->inlineList; in; in = in->next)
                if (in->flags & TUPLE_IS_INSTR)
                    StkAllocateInstrLocals(in, allocate);
    }

    if (tlsContext.profileMode && Read_profileSym(&((ProfileState &)tlsContext.tls_107e8)) && !(func->flags & 0x80000)) {
        tagSYM *sym = Read_profileSym(&((ProfileState &)tlsContext.tls_107e8));
        if (sym->kind == 3)
            StkAllocateTemp(sym);
        else if (allocate)
            StkAllocateAutomatic(sym->symbol);
    }
    tlsContext.line = 0;
}
