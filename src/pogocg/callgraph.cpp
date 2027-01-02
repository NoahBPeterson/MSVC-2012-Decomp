// Call graph walks (pogocg.obj).
#include "pogocg.h"

// @ 0x10208ed0 exact
tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *edge, unsigned id)
{
    tagCALLGRAPHCALLSITE *s = edge->callees;
    while (s && s->number != id)
        s = s->next;
    return s;
}

// @ 0x10208ef0 exact
tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *node, tagSYMBOL *sym)
{
    if (sym->field_34 != 4 || !(sym->field_3b & 0x8000) || !sym->field_58)
        return 0;
    unsigned id = sym->field_58;
    tagCALLGRAPHEDGE *e = node->callees;
    while (e && e->field_c != id)
        e = e->next;
    return e;
}

// @ 0x102096e0 exact
void __fastcall PogoCgMarkRecursiveCallee(tagCALLGRAPHEDGE *edge)
{
    for (tagCALLGRAPHCALLSITE *s = edge->callees; s; s = s->next)
        s->path = -1;
    tagSYMBOL *sym = edge->info->sym;
    if (sym->field_34 == 4 && (sym->field_3b & 0x8000))
        sym->flags_ae |= 1;
}

// @ 0x102092e0 exact
void __fastcall PogoCgInitCallGraphPaths()
{
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->next) {
            unsigned f = edge->info->sym->flags_ae;
            if ((f & 0x60) == 0x20 || (f & 0x100)) {
                for (tagCALLGRAPHCALLSITE *s = edge->callees; s; s = s->next)
                    s->path = -1;
            }
        }
    }
}

// @ 0x10207f80 forced frame align pad
void __fastcall PogoCgBottomUpVirtualCallees()
{
    if (FPogoAnyVirtualCallees.value) {
        for (tagCALLGRAPHNODE *n = CGnodes.value; n; n = n->next) {
            n->flags_fc &= 0xfffffff3;
            CgBottomUpVirtualCall(n);
        }
        CgIdentifyRecursion();
        CgBottomUpOrder(1);
    }
}
