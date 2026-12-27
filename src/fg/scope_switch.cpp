// build: ltcg /Ob1
#include "tuple.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(line)

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
};
struct Graph { tagBLOCK *entry, *exit; };
struct tagFUNC {
    char field_0[8];
    Graph *graph;
    char field_c[0x3c];
    unsigned firstLine;
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[14];
    int def;
    char field_1c[0x1b];
    Tuple *label;
    char field_3b[0x71];
    Tuple *loop;
};
#pragma pack(pop)
struct tagARC;
void SwMdLowerJumpTable(Tuple *, tagFUNC *);
tagARC *FgFindScopeArc(void *, void *);

// Non-escaping stand-in for FgGetNextScopeExit (0x101abaa0, same fg.obj): reads and writes
// through its pointer parameters without escaping their addresses, so LTCG knows &scope
// cannot alias jump->src->sym.
__declspec(noinline) Tuple *FgGetNextScopeExit(Tuple **plabel, long *pscope, tagARC **parc, Tuple **pout)
{
    Tuple *cur = (*plabel)->next;
    if (cur && cur->field_40 == *pscope) {
        *plabel = cur->src;
        *pscope = cur->field_3c;
        if (pout)
            *pout = cur;
        if (parc)
            *parc = FgFindScopeArc(cur, *plabel);
    }
    return cur;
}

// A second caller keeps all four parameters of FgGetNextScopeExit live in the LTCG link.
Tuple *FgNextScopeExitCaller(Tuple **plabel, long *pscope, tagARC **parc, Tuple **pout)
{
    return FgGetNextScopeExit(plabel, pscope, parc, pout);
}

// Keep the search visible to LTCG: the caller reuses ecx after the call.
Tuple *Tuple::FindPrevOpcode(Tuple *t, unsigned long opcode)
{
    for (t = t->prev; t; t = t->prev)
        if (t->opcode == opcode)
            return t;
    return 0;
}

// A second caller (vect_dd.obj, 0x10165c60) keeps the opcode parameter
// live: with only FgGetScopeGotoArc, LTCG specializes the search to 0x578.
class DataDependence {
    static bool DD_SecondaryIVInializedProperly(Tuple *, Tuple *);
};

bool DataDependence::DD_SecondaryIVInializedProperly(Tuple *iv, Tuple *loop)
{
    if (!((1u << iv->type.BaseType()) & 0x1e))
        return false;
    Tuple *dst = iv->dst;
    if (((1u << dst->kind) & 6) && dst->sym->def)
        return false;
    if (dst->sym->flags & 2)
        return false;
    for (Tuple *src = iv->src; src; src = src->next) {
        if (src->ud_link) {
            Tuple *def = src->ud_link->prev;
            if (def->kind == 0x17 || Tuple::FindPrevOpcode(def, 0x591)->reg->loop != loop)
                return true;
        }
    }
    return false;
}

// @ 0x101aba30 exact
tagARC *FgGetScopeGotoArc(Tuple *jump)
{
    tagARC *arc = 0;
    long scope = Tuple::FindPrevOpcode(jump, 0x578)->field_3c;
    Tuple *label = jump->src->sym->label;
    while (scope != ((long &)tlsContext.level))
        FgGetNextScopeExit(&label, &scope, &arc, 0);
    return arc;
}
