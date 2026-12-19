// build: ltcg /Ob1
#include "tuple.h"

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
extern __declspec(thread) unsigned tls_dcbc, tls_dcb0;
extern __declspec(thread) long tls_dd48;
void SwMdLowerJumpTable(Tuple *, tagFUNC *);
Tuple *FgGetNextScopeExit(Tuple **, long *, tagARC **, Tuple **);

// @ 0x1011b380 open 88% regalloc: esi saved after empty graph check and reused as TLS base instead of edx
void FgLowerSwitches(tagFUNC *function)
{
    Tuple *end = function->graph->exit->last;
    Tuple *next;
    for (Tuple *t = function->graph->entry->first->next; t != end; t = next) {
        next = t->next;
        if (t->opcode == 0x550) {
            tls_dcbc = t->line;
            if (t->line)
                tls_dcb0 = function->firstLine + t->line;
            next = t->prev;
            SwMdLowerJumpTable(t, function);
        }
    }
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

// @ 0x101aba30 open 94% schedule: scope store precedes the source symbol load instead of following it
tagARC *FgGetScopeGotoArc(Tuple *jump)
{
    tagARC *arc = 0;
    long scope = Tuple::FindPrevOpcode(jump, 0x578)->field_3c;
    Tuple *label = jump->src->sym->label;
    while (scope != tls_dd48)
        FgGetNextScopeExit(&label, &scope, &arc, 0);
    return arc;
}
