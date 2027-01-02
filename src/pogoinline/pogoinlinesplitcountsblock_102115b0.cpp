// build: ltcg /Ob1
#include "probeinfo.h"
#include "fleet/pogoinline_s056.h"
#include "context.h"
#include "pgdstreams.h"



struct ProbeLink {
    tagPROBEINFO *probe;
    int field_4;
    ProbeLink *next;
    unsigned flags;
};

struct BlockProbes {
    unsigned short instructions;
    unsigned short field_2;
    ProbeLink *calls;
    tagPROBEINFO *branch;
    char pad_c[0xc];
    int field_18;
};

struct CountedArc {
    CountedArc *next;
    char pad_4[0x14];
    __int64 count;
};

enum POGOCALLPROBETYPES { CallBefore, CallAfter };
enum POGOARCTYPES { ArcFirst, ArcSecond };

void assert(const unsigned short *, int);
void FbvSetBit(tagBV *, unsigned long);
int PogoGetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64 *);
void PogoSetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64);
int PogoGetProfileCount(unsigned, __int64 *);
void PogoSetBranchInfoCount(tagPROBEINFO *, POGOARCTYPES, __int64);
extern AccessControlled<int *, ValidateNoWorkerWrite> g_103fa254;     // where in them the data set starts

struct PogoCountTable { __int64 counts[1]; };
struct tagPOGOCALLSITE { int field_0[7]; PogoCountTable *table; };

int PogoGetProfileCount(unsigned index, __int64 *out)
{
    __int64 count = tlsContext.callsite->table->counts[index];
    if (count == -1)
        return 0;
    *out = count;
    return 1;
}

int PogoGetCallInfoCount(tagPROBEINFO *probe, POGOCALLPROBETYPES type, __int64 *out)
{
    if (!PogoGetProfileCount(probe->id + 2 * probe->call.copy + type, out))
        return 0;
    if (probe->call.flags_4a & 0x10) {
        if (probe->call.count == -1)
            return 0;
        *out = probe->call.count;
    }
    return 1;
}

void PogoSetCallInfoCount(tagPROBEINFO *probe, POGOCALLPROBETYPES type, __int64 count)
{
    tlsContext.callsite->table->counts[probe->id + probe->call.copy * 2 + type] = count;
}

void PogoSetBranchInfoCount(tagPROBEINFO *probe, POGOARCTYPES arc, __int64 count)
{
    tlsContext.callsite->table->counts[probe->id + probe->branch.copy * 2 + arc] = count;
}

static __forceinline void selectCounts(tagPOGODATASET *ds)
{
    // As a number and through the addresses: c2 then takes other stores to change them, as the original does.
    *(int *)&g_103fa254 = (char *)ds->field_38 - *(char *const *)&g_103fa258.counts;
}

static __forceinline const __int64 &blockWeight(tagBLOCK *b)
{
    return *reinterpret_cast<const __int64 *>(&b->weight_lo);
}

struct SiteTable {
    char pad_14[8];
    __int64 *counts;
};

static __forceinline bool hasSite(tagPOGODATASET *ds, unsigned site)
{
    tagCALLGRAPHNODE *node = *reinterpret_cast<tagCALLGRAPHNODE **>(ds->pad4);
    return (int)(site - 1) >= 0 && site - 1 < (unsigned)node->pgd->num_entries;
}

static __forceinline __int64 *siteCounts(tagPOGODATASET *ds)
{
    return reinterpret_cast<SiteTable *>(ds->pad14)->counts;
}

// @ 0x102115b0 forced prio _i$1 65; reg _i$1 ebx; reg _to$1#1 ebx; reg _link$1#1 ecx
void __fastcall PogoInlineSplitCountsBlock(tagBLOCK *block, tagPOGODATASET *from,
                                         tagPOGODATASET *to, __int64 splitCount)
{
    if (splitCount != 0)
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\pogoinline.c", 0x873);
    __assume(splitCount == 0);

    unsigned shared = block->flags & 1;
    unsigned instructions = ((BlockProbes *)block->field_24)->instructions;
    if (!shared)
        from->field_20 -= instructions;
    to->field_20 += instructions;

    __int64 first, second;
    for (ProbeLink *link = ((BlockProbes *)block->field_24)->calls; link; link = link->next) {
        if (link->flags & 1)
            continue;
        tagPROBEINFO *probe = link->probe;
        tagPROBEINFO *targets = probe->call.targets;
        unsigned short site = probe->call.callSiteId;
        if (targets) {
            if (!blockWeight(block) || !from->field_34)
                continue;
            for (unsigned i = 0; i < *((tagPROBEINFO *)from->field_34)->value.count; ++i) {
                for (unsigned j = 0; j < *targets->value.count; ++j) {
                    tagPROBEINFO *source = (tagPROBEINFO *)from->field_34;
                    if ((*source->value.values)[i] == (*targets->value.values)[j]) {
                        __int64 part = (*targets->value.counts)[j] * splitCount / blockWeight(block);
                        (*source->value.counts)[i] -= part;
                        (*((tagPROBEINFO *)to->field_34)->value.counts)[i] += part;
                        break;
                    }
                }
            }
        } else {
            if (!shared)
                FbvSetBit(to->field_44, site);
            if (!blockWeight(block))
                continue;
            __int64 calls = hasSite(from, site) ? siteCounts(from)[site - 1] : 0;
            __int64 part = calls * splitCount / blockWeight(block);
            if (hasSite(from, site))
                siteCounts(from)[site - 1] -= part;
            if (hasSite(to, site))
                siteCounts(to)[site - 1] += part;

            selectCounts(from);
            if (PogoGetCallInfoCount(probe, CallBefore, &first)) {
                PogoGetCallInfoCount(probe, CallAfter, &second);
                part = first * splitCount / blockWeight(block);
                PogoSetCallInfoCount(probe, CallBefore, first - part);
                first = part;
                if (probe->call.nonReturn)
                    part = second * splitCount / blockWeight(block);
                PogoSetCallInfoCount(probe, CallAfter, second - part);
                second = part;
                selectCounts(to);
                PogoSetCallInfoCount(probe, CallBefore, first);
                PogoSetCallInfoCount(probe, CallAfter, second);
            }
            *(int *)&g_103fa254 = 0;
        }
    }

    BlockProbes *probes = (BlockProbes *)block->field_24;
    if (probes->field_18 || !blockWeight(block))
        return;
    tagPROBEINFO *branch = probes->branch;
    selectCounts(from);
    __int64 total = 0;
    for (CountedArc *arc = (CountedArc *)block->outgoing; arc; arc = arc->next)
        total += arc->count;
    if (total) {
        if (PogoGetProfileCount(branch->id + 2 * branch->branch.copy + 1, &first)) {
            PogoSetBranchInfoCount(branch, ArcSecond, (total - splitCount) * first / total);
            selectCounts(to);
            second = splitCount * first / total;
            PogoSetBranchInfoCount(branch, ArcSecond, second);
            selectCounts(from);
        }
        unsigned index = branch->id + 2 * branch->branch.copy;
        if (PogoGetProfileCount(index, &first)) {
            if (PogoGetProfileCount(index + 1, &second)) {
                second = total - splitCount - second;
                PogoSetBranchInfoCount(branch, ArcFirst, second);
                selectCounts(to);
                PogoGetProfileCount(branch->id + 2 * branch->branch.copy + 1, &second);
                PogoSetBranchInfoCount(branch, ArcFirst, splitCount - second);
            } else {
                PogoSetBranchInfoCount(branch, ArcFirst, (total - splitCount) * first / total);
                selectCounts(to);
                PogoSetBranchInfoCount(branch, ArcFirst, splitCount * first / total);
            }
        }
    }
    *(int *)&g_103fa254 = 0;
}
