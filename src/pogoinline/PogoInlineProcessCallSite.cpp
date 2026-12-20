// build: ltcg
// PGO inlining: queue a call site as an inlinee candidate, ordered by benefit.
// Types are declared here, in the shape this function sees them.

#pragma pack(push, 1)
struct tagCALLGRAPHNODE;
struct tagPOGODATASET;

struct tagPGD {
    char field_0[0x18];
    unsigned numEntries;                            // +0x18
    char field_1c[0x40];
    unsigned callCount;                             // +0x5c
};

struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    tagPGD *pgd;                                    // +0x9e
};

struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *node;                         // +0x58
    char field_5c[0x52];
    unsigned flags;                                 // +0xae
};

struct tagCALLGRAPHCALLSITE {
    char field_0[8];
    unsigned id;                                    // +8
    unsigned short position;                        // +0xc
};

struct tagPOGODATASET {
    tagPOGODATASET *next;                           // +0
    tagCALLGRAPHNODE *node;                         // +4
    unsigned id;                                    // +8
    char field_c[4];
    __int64 count;                                  // +0x10
    char field_18[4];
    __int64 *siteCounts;                            // +0x1c
    char field_20[8];
    __int64 scaledCount;                            // +0x28
};

struct tagPOGOINLINEE {
    tagCALLGRAPHCALLSITE *site;                     // +0
    tagPOGOINLINEE *next;                           // +4
    __int64 benefit;                                // +8
};
#pragma pack(pop)

// A static stand-in data set for call sites that have none of their own.
extern tagPOGODATASET g_103fa958;

// Stand-ins for the callees (0x10218f50, 0x1020f7c0), in this file for the whole-program link: it sees that
// PogoPrepLocateDataSet leaves ecx alone and that PogoInlineBenefit reads neither ds nor n.
__declspec(noinline) tagPOGODATASET *__fastcall PogoPrepLocateDataSet(tagCALLGRAPHNODE *node, unsigned long id)
{
    for (tagPOGODATASET *d = *(tagPOGODATASET **)((char *)node->pgd + 8); d; d = d->next) {
        if (d->id == id)
            return d;
    }
    return 0;
}

__declspec(noinline) int __fastcall PogoInlineOverhead(tagCALLGRAPHNODE *a, tagCALLGRAPHNODE *b);

__declspec(noinline) __int64 __fastcall PogoInlineBenefit(tagPOGODATASET *ds, tagCALLGRAPHNODE *node, tagSYMBOL *sym,
                                                          tagCALLGRAPHCALLSITE *site, tagPOGODATASET *found,
                                                          unsigned n, int s)
{
    int overhead = PogoInlineOverhead(node, sym->node);
    __int64 b = found->count * overhead;
    if (site->position > node->pgd->callCount)
        b -= found->scaledCount;
    if (sym->flags & 0x2000)
        b += s;
    return b;
}

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10210f10 open 94% frame: original reserves 8 bytes of locals (one unused, extra push ecx); callee now spills to the site slot like the original (pos before callee). Left: c=0 hoisted before the bounds test, push 0x10 and *out load scheduled differently. Needs ltcg stand-ins so the unused ds and n arguments of PogoInlineBenefit become push ecx
void __fastcall PogoInlineProcessCallSite(tagPOGODATASET *ds, tagCALLGRAPHNODE *node, tagPOGODATASET *callerDs,
                                          tagSYMBOL *sym, tagCALLGRAPHCALLSITE *site, unsigned n,
                                          tagPOGOINLINEE **out, int s, int *count)
{
    tagPOGODATASET *found;
    int pos = site->position;
    tagCALLGRAPHNODE *callee = sym->node;

    if ((sym->flags & 0x60) == 0x20) {
        // no data set of its own: fake one from the caller's per-site counts
        __int64 c = 0;
        if (pos - 1 >= 0 && (unsigned)(pos - 1) < callerDs->node->pgd->numEntries)
            c = callerDs->siteCounts[pos - 1];
        g_103fa958.count = c;
        g_103fa958.scaledCount = (unsigned __int64)callee->pgd->callCount * c;
        found = &g_103fa958;
    } else {
        found = PogoPrepLocateDataSet(callee, callerDs->id + site->id);
    }

    __int64 benefit = PogoInlineBenefit(ds, node, sym, site, found, n, s);
    if (benefit != 0 && (sym->flags & 0x60) == 0x20) {
        ++*count;
        tagPOGOINLINEE *e = (tagPOGOINLINEE *)getmem(8, 0x10);
        e->site = site;
        e->benefit = benefit;
        tagPOGOINLINEE *head = *out;
        tagPOGOINLINEE *prev = 0;
        tagPOGOINLINEE *cur = head;
        while (cur && (cur->benefit > benefit || (cur->benefit == benefit && cur->site->id < site->id))) {
            prev = cur;
            cur = cur->next;
        }
        if (prev) {
            prev->next = e;
            e->next = cur;
        } else {
            e->next = head;
            *out = e;
        }
    }
}
