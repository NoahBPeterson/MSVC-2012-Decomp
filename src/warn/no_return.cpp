#include "analysis_types.h"
#include "context.h"
unsigned short *und_namew(tagSYMBOL *, int);
void __cdecl warning(unsigned, int, ...);

// @ 0x101b0b60 forced 0,8/1,2,3,4,5,6,7; reg sym edx; speed off
void WrnNoReturn(tagFUNC *func)
{
    tagSYMBOL *sym = func->symbol;
    unsigned flags = sym->flags_3f;
    if (!(flags & 2))
        return;
    if (!(sym->flags_u8 & 0x80)) {
        if (sym->kind != 4)
            return;
        unsigned hasInfo = (sym->attributes >> 15) & 1;
        if (!hasInfo)
            return;
        FunctionInfo *info = (FunctionInfo *)sym->info;
        __assume(info != 0);
        if (!info->bottomUp.get_ipIsNoReturn())
            return;
    }
    Tuple *t = Tuple::FindPrev(func->graph->last->last, 0x18);
    ((unsigned &)tlsContext.line) = t->line;
    if (t->line)
        ((unsigned long &)tlsContext.sourceLine) = func->lineBase_u + t->line;
    warning(1, 0x2d2, und_namew(func->symbol, 0));
}
