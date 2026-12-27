// Pogo switch optimisation: the case tree and its profile data.
#include "fleet/pogovalop_s059.h"
#include "context.h"

void __fastcall PogoSwUnlinkCase(casenode_st *node);
char *getmem(unsigned pool, unsigned size);

enum _pogo_probe_type { PROBE_TYPE_DEAD_SWITCH = 0xc };

tagPROBEINFO *__fastcall PogoAllocProbeInfoFromPool(_pogo_probe_type type, int);
struct ProbeData {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
};
struct SwitchData {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    ValueRange *range;
};

int __cdecl PogoPrint(int, const char *, ...);

// @ 0x1021c190 exact
void __fastcall PogoSwCombineCase(casenode_st *a, casenode_st *b, int mode)
{
    if (mode == 0) {
        b->delta.value += a->delta.value;
        b->field_30 = a->field_30;
    } else if (mode == 1) {
        for (casenode_st *p = b; p; p = p->next)
            p->field_38 += a->delta.value;
    } else if (mode == 2) {
        if (a->delta.value != 0) {
            PogoPrint(0x85, "ERR:\tCase %d-%d is UNREACHED, yet has non-zero count %I64d!\n", a->field_8, a->field_c, a->field_10,
                      a->field_14, a->delta.parts.low, a->delta.parts.high);
        }
    }
    if (a->prev)
        a->prev->next = a->next;
}

// @ 0x1021bff0 exact
void __fastcall PogoSwAdjustBinarySplit(casenode_st *node)
{
    casenode_st *prev = node->prev;
    if (prev)
        prev->next = 0;
    node->next->prev = 0;
    __int64 delta = node->field_30 + node->delta.value;
    for (casenode_st *p = node->next; p; p = p->next) {
        p->field_30 -= delta;
        p->field_38 -= node->field_38;
    }
    __int64 delta2 = node->field_20 + node->delta.value;
    for (casenode_st *p = prev; p; p = p->prev)
        p->field_20 -= delta2;
}

// @ 0x1021c050 exact
void __fastcall PogoSwAdjustForRemovedCase(casenode_st *node, int flag)
{
    __int64 delta = node->delta.value;
    for (casenode_st *p = node->next; p->next; p = p->next) {
        p->field_30 -= delta;
        if (flag)
            p->field_38 -= delta;
    }
    for (casenode_st *p = node->prev; p; p = p->prev)
        p->field_20 -= delta;
}

// @ 0x1021c630 exact
void __fastcall PogoSwExpandTemplate(tagPROBEINFO *info, casenode_st *node)
{
    unsigned i = 0;
    if (*info->count) {
        casenode_st *n = node;
        while (n = n->prev) {
            if (n->delta.value != 0) {
                ValueRange *r1 = *info->ranges1;
                r1[i].low = n->field_8;
                r1[i].high = n->field_c;
                ValueRange *r2 = *info->ranges2;
                r2[i].low = n->delta.parts.low;
                r2[i].high = n->delta.parts.high;
                ++i;
            }
        }
    }
    *info->count = i;
    info->field_4 = 0x14;
}

// @ 0x1021c220 exact
Tuple *__fastcall PogoSwDeadSwitch(Tuple *t)
{
    Tuple *where = t->next;
    SwitchData *sw = (SwitchData *)where->field_28;
    tagPROBEINFO *info = PogoAllocProbeInfoFromPool(PROBE_TYPE_DEAD_SWITCH, 0);
    Tuple *probe = Tuple::MakeProbeWithInfo(info);
    ValueRange *r = sw->range;
    ProbeData *pd = (ProbeData *)probe->field_28;
    pd->field_18 = r->low;
    pd->field_1c = r->high;
    Tuple::InsertBefore(where, probe);
    return probe;
}

// @ 0x1021c790 forced 0,2,1,3
tagPOGOVALUEPROBE *__fastcall PogoSwLookupSwitch(unsigned value)
{
    tagPOGOVALUEPROBE *p = tlsContext.tls_107f0;
    while (p->value != value)
        p = p->next;
    return p;
}

// @ 0x1021cc70 exact
void __fastcall PogoSwUnlinkCase(casenode_st *node)
{
    node->next->prev = node->prev;
    if (node->prev)
        node->prev->next = node->next;
}
