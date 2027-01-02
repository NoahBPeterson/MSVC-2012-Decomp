#include "callgraph.h"
#include "bottomup.h"
#include "fesymbol.h"
#include "symbol.h"
#include "flowblocks.h"
bool WpaReturnIsRestrict(Tuple *);

// @ 0x101035a0 forced shrinkwrap off
void WpaBUTryMakeFuncRestrict(tagFUNC *func)
{
    tagSYMBOL *sym = func->symbol;
    if (sym->flags & 0x4000000)
        return;
    if (sym->kind == 4) {
        // The entry bit is read as a value: the assume keeps `and eax, 1` before the branch, and the frame the
        // original has (as in OptLiftSrc).
        unsigned hasEntry = (sym->field_3b >> 15) & 1;
        __assume(hasEntry <= 1);
        if (hasEntry) {
            // Holding the node in a local before this call keeps `lea ecx, [ecx + 0x50]` instead of `add ecx, 0x50`.
            tagCALLGRAPHNODE *entry = sym->entry;
            if (entry->bottomUp.get_ipIsRestrict())
                return;
        }
    }
    unsigned type = sym->field_3b & 0x1f;
    if (type != 3 && type != 4 && type != 12)
        return;
    bool found = false;
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t->kind == 15 && t->src) {
            found = true;
            if (!WpaReturnIsRestrict(t))
                return;
        }
    }
    if (found)
        sym->entry->bottomUp.set_ipIsRestrict(true);
}

