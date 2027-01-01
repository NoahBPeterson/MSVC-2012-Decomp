// build: ltcg
// Splits blocks at code_seg pragmas that name a segment other than the function's own, drops the others, then rebuilds the flow graph.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagPROBEINFO;
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
#include <string.h>
#pragma intrinsic(strlen)
Tuple *PogoOptBlockFindCodesegTuple(tagBLOCK *);
char *PogoOptExtractSegName(tagSYMBOL *, int);
tagSYMBOL *extract_base_text_segm(tagSYMBOL *);
tagBLOCK *FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
int PogoOptCanonBlock(tagFUNC *, tagBLOCK *, int);
void PogoOptRemoveCodesegInBB(tagBLOCK *);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
// The body from tuple/queries.cpp, here so the linked build sees which registers it uses.
__declspec(noinline) Tuple *Tuple::FindNextOpcodeBB(Tuple *t, unsigned long opcode)
{
    for (t = t->next; t; t = t->next) {
        if (t->opcode == opcode)
            return t;
        if (t->kind == 0x19)
            break;
    }
    return 0;
}
// Invented: a second caller with a variable opcode, so that the build does not fold 0x595 into the body.
__declspec(noinline) Tuple *FindNextOpcodeBBOf(Tuple *t, unsigned long opcode)
{
    return Tuple::FindNextOpcodeBB(t, opcode);
}
// The logic of emit/segments.cpp, without the original's load of 0x62, whose result is never used.
__declspec(noinline) tagSYMBOL *extract_base_text_segm(tagSYMBOL *sym)
{
    if (*((unsigned char *)sym + 0x4b) == 7)
        return *(tagSYMBOL **)((char *)sym + 0x5e);
    return sym;
}
// @ 0x10214af0 forced conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; reg t216 eax
void PogoOptHandleCodesegInFuncEntrance(tagFUNC *func)
{
    int split = 0;
    int seen = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        Tuple *t = PogoOptBlockFindCodesegTuple(b);
        if (t) {
            char *name = PogoOptExtractSegName((tagSYMBOL *)t->field_28, 0);
            if (name) {
                char *base = (char *)extract_base_text_segm(func->sym->segment)->name;
                if (strncmp(name, base, strlen(base))) {
                    Tuple *at = Tuple::FindNextOpcodeBB(b->first, 0x595);
                    if (at)
                        FgSplitBlock(func, b, at->next);
                    else if (!seen)
                        FgSplitBlock(func, b, b->first->next);
                    else
                        continue;
                    split = 1;
                    PogoOptCanonBlock(func, b, 1);
                } else
                    PogoOptRemoveCodesegInBB(b);
            } else
                PogoOptRemoveCodesegInBB(b);
        }
        if (!seen && Tuple::FindNextInstrBB(b->first))
            seen = 1;
    }
    if (split) {
        FgBuildFlowGraphMinimal(func, false);
        if (tlsContext.profileMode != 2)
            FgNumberBlocksHelper(func->graph, func->sym, 1);
    }
}
