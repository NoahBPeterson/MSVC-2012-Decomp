// build: ltcg /Ob1
// Decides which calls of a profiled function are inlined, the most useful ones first.
#include "sbv.h"
#include "partial_inline.h"
#include "context.h"

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
    __forceinline T operator=(T other) { return value = other; }
};

// The chunks of a bit vector, and the free ones of every pool.
struct tagBVList {
    tagSBV *first;
    signed char pool;                                   // 0x4
};
struct SbvFreePools {
    tagSBV *first[47];
    tagSBV *last[47];
};

// A call that may be inlined, in a list that has the largest benefit first.
struct tagPOGOINLINEE {
    tagCALLGRAPHCALLSITE *site;
    tagPOGOINLINEE *next;                               // 0x4
    __int64 benefit;                                    // 0x8
};

extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> OptRef;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoPagePacker;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineThreshold;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineSpeedSizeRatio;
extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalDynInst;
extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalStaInst;
extern AccessControlled<tagPOGODATASET *, ValidateNoWorkerWrite> PogoDataSetsFreeList;
tagPOGODATASET g_103fa958;                              // stands for the counts of a function that is always inlined
extern "C" double __cdecl log(double);
#pragma intrinsic(log)

tagPOGODATASET *PogoPrepAllocateDataSet(tagCALLGRAPHNODE *, unsigned long);
tagPGDSIMPLECOUNTRECORD *PogoPrepCreatePGDDataSet(tagCALLGRAPHNODE *);
void PogoPrepCombineDataSetsOnPath(tagCALLGRAPHNODE *, unsigned, unsigned);
void PogoPrepUpdateDynInst(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *, tagPOGODATASET *);
void PogoInlineUndoPartialInlinee(tagSYMBOL *);
void PogoInlineUndoPartialInlineDS(tagCALLGRAPHNODE *, tagPOGODATASET *);
void PogoInlineCombineRmdrDS(tagCALLGRAPHNODE *, tagPOGODATASET *);
int PogoInlineCantDirectSubstParams(tagPOGODATASET *, tagBV *);
void PogoLayoutInline(tagSYMBOL *, tagSYMBOL *, tagPOGODATASET *, __int64);
void LayoutInline(tagSYMBOL *, tagSYMBOL *, tagPOGODATASET *, __int64);
int PogoAlwaysInline(tagSYMBOL *);
unsigned PogoInlineFoldableNum(tagCALLGRAPHNODE *, short, short);
int InlSetParentFlags(int, int, int, int, int, int);
int InlCheckInlineeAttribs(tagFUNC *, tagSYMBOL *, int, int, int, int);
int ValidateInlineeSwitches(tagMOD *, tagSYMBOL *);

enum { NODE_PARTIAL = 0x100, NODE_READABLE = 0x2000, NODE_NOT_PROFILED = 0x10000 };    // in tagCALLGRAPHNODE::flags
const unsigned NO_PATH = ~0U;                           // tagCALLGRAPHCALLSITE::id
enum { DONT_INLINE_TOO_SMALL = -1, DONT_INLINE_NEVER = -2, DONT_INLINE_GROWS = -3, DONT_INLINE_FORBIDDEN = -4 };

static __forceinline int IsSiteIn(tagBV *sites, int index) { return sites && FbvTestBit(sites, index) ? 1 : 0; }
static __forceinline __int64 ParamCount(tagPOGODATASET *data, int number)
{
    if (number >= 0 && (unsigned)number < data->node->profile->paramCounts)
        return data->paramCounts[number];
    return 0;
}

// The next four are marked in other files; the linker needs to see here which registers they leave alone.
__declspec(noinline) tagPOGODATASET *PogoPrepLocateDataSet(tagCALLGRAPHNODE *node, unsigned long id)
{
    for (tagPOGODATASET *data = node->profile->first; data; data = data->next)
        if (data->id == id)
            return data;
    return 0;
}
__declspec(noinline) void SbvFreeList(tagBV *vector)
{
    tagBVList *list = (tagBVList *)vector;
    if (list->first) {
        int pool = list->pool;
        if ((*(SbvFreePools *)tlsContext.firstFreeNode).first[pool])
            (*(SbvFreePools *)tlsContext.firstFreeNode).last[pool]->next = list->first;
        else
            (*(SbvFreePools *)tlsContext.firstFreeNode).first[pool] = list->first;
        for (tagSBV *node = list->first; node; node = node->next) {
            if (!node->next) {
                (*(SbvFreePools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        list->first = 0;
    }
}
__declspec(noinline) int PogoInlineOverhead(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee)
{
    int overhead = 0;
    if (caller)
        overhead = caller->profile->field_44 + caller->profile->field_40;
    if (callee)
        overhead += callee->callSize;
    return overhead;
}
__declspec(noinline) int PogoInlineBusyTest(__int64 total, __int64 saved, double growth)
{
    double busy = (double)saved * 100.0 / (double)total;
    return busy >= growth;
}

// How much faster the program gets when the call is inlined, against how much larger; negative or 0: leave it.
// @ 0x1020f7c0 forced speed off; counts entry=0 fill; frame align pad; reg _calleeData$1#1 edi; reg _callee$1#1 edx; conv ?InlCheckInlineeAttribs@@YIHPAUtagFUNC@@PAUtagSYMBOL@@HHHH@Z dead=0; reg t393 ebx
__int64 PogoInlineBenefit(tagPOGODATASET *data, tagCALLGRAPHNODE *caller, tagSYMBOL *symbol, tagCALLGRAPHCALLSITE *site,
                          tagPOGODATASET *calleeData, unsigned, int flags)
{
    __int64 depth = caller->derefParams;
    tagCALLGRAPHNODE *callee = symbol->node;
    int index = site->number - 1;
    FunctionProfile *info = caller->profile;
    if (FbvTestBit(info->indirect, index))
        return 0;
    int in28 = IsSiteIn(info->sites_28, index);
    int in24 = IsSiteIn(info->sites_24, index);
    int in20 = IsSiteIn(info->sites_20, index);
    if (!ValidateInlineeSwitches(caller->symbol->module, symbol))
        return 0;
    FunctionProfile *calleeInfo = callee->profile;
    if (!InlCheckInlineeAttribs(0, symbol, callee->flags_b3 & 1, 0, calleeInfo->flags & 1,
                                InlSetParentFlags(flags, 0, info->flags >> 1 & 1, in20, in24, in28)))
        return 0;
    if (symbol->field_5c & 0x2000)
        return DONT_INLINE_FORBIDDEN;
    int threshold = PogoInlineThreshold;
    if (!threshold)
        return 0;
    int size = (calleeData ? calleeData->size : callee->profile->size) - PogoInlineOverhead(0, callee);
    if ((symbol->field_ae & INLINE_ASKED) == INLINE_NEVER)
        return DONT_INLINE_NEVER;
    if (size <= 0)
        return DONT_INLINE_GROWS;
    if (callee->profile->size < 6)
        return DONT_INLINE_TOO_SMALL;
    if (!calleeData)
        return 0;
    if (threshold == 100)
        return DONT_INLINE_FORBIDDEN;
    __int64 calls = calleeData->calls;
    if (!calls)
        return 0;
    __int64 saved = PogoInlineOverhead(0, callee) * calls;
    __int64 benefit = (PogoInlineOverhead(callee, 0) + (__int64)log(depth * 10.0 + 1.0)) * calls;
    CallSiteSavings *savings = site->savings;
    if (savings) {
        unsigned params = savings->params;
        for (unsigned i = 0; i < params; i++) {
            int number = PogoInlineFoldableNum(callee, savings->param[i].field_0, savings->param[i].field_4);
            if (number != -1)
                benefit += ParamCount(calleeData, number);
        }
        size -= savings->size;
        if (size <= 0)
            return DONT_INLINE_GROWS;
        if (symbol->field_8e == 1 && !(symbol->flags_20 & 0x2000) && (symbol->flags_20 & 0x20) && OptRef) {
            unsigned __int64 freed = (unsigned __int64)(savings->field_20 * 6) + savings->field_1c * 2 + savings->field_14 * 4
                + savings->field_18;
            benefit += (__int64)freed * calleeData->executed / size;
        }
    }
    benefit += saved;
    if (PogoInlineBusyTest(PogoPrepTotalDynInst, PogoInlineSpeedSizeRatio * benefit,
                           size * 100.0 / (double)PogoPrepTotalStaInst))
        return benefit;
    return 0;
}

// @ 0x10210f10 forced reg _number$1 edx; frame align pad
void PogoInlineProcessCallSite(tagPOGODATASET *data, tagCALLGRAPHNODE *caller, tagPOGODATASET *current, tagSYMBOL *symbol,
                               tagCALLGRAPHCALLSITE *site, unsigned, tagPOGOINLINEE **list, int flags, int *always)
{
    int number = site->number;
    tagCALLGRAPHNODE *callee = symbol->node;
    tagPOGODATASET *calleeData;
    if ((symbol->field_ae & INLINE_ASKED) == INLINE_ALWAYS) {
        g_103fa958.calls = SiteCount(current, number);
        g_103fa958.executed = callee->profile->size * g_103fa958.calls;
        calleeData = &g_103fa958;
    } else
        calleeData = PogoPrepLocateDataSet(callee, current->id + site->id);
    __int64 benefit = PogoInlineBenefit(data, caller, symbol, site, calleeData, number, flags);
    if (benefit && (symbol->field_ae & INLINE_ASKED) == INLINE_ALWAYS)
        ++*always;
    tagPOGOINLINEE *item = (tagPOGOINLINEE *)getmem(8, sizeof(tagPOGOINLINEE));
    item->site = site;
    item->benefit = benefit;
    tagPOGOINLINEE *previous = 0;
    tagPOGOINLINEE *next;
    for (next = *list; next; next = next->next) {
        if (next->benefit <= benefit && (next->benefit != benefit || next->site->id >= site->id))
            break;
        previous = next;
    }
    if (previous) {
        previous->next = item;
        item->next = next;
    } else {
        item->next = *list;
        *list = item;
    }
}
static __forceinline bool IsAlwaysInlined(tagSYMBOL *symbol) { return (symbol->field_ae & INLINE_ASKED) == INLINE_ALWAYS; }
static __forceinline bool IsReadable(tagCALLGRAPHNODE *node)
{
    unsigned flags = node->flags;
    return (flags & NODE_READABLE) && !(flags & NODE_NOT_PROFILED);
}
static __forceinline bool IsCandidate(tagCALLGRAPHCALLSITE *site, tagCALLGRAPHNODE *callee)
{
    return site->id != NO_PATH || (IsAlwaysInlined(callee->symbol) && !PogoAlwaysInline(callee->symbol));
}
static __forceinline tagSYMBOL *CalledAt(tagCALLGRAPHNODE *node, int index)
{
    if (index >= 0 && (unsigned)index < node->profile->callees)
        return node->profile->symbols[index];
    return 0;
}
// A call site's number starts from 1.
static __forceinline tagSYMBOL *CalledBy(tagCALLGRAPHNODE *node, unsigned number)
{
    if ((int)(number - 1) >= 0 && number - 1 < node->profile->callees)
        return node->profile->symbols[number - 1];
    return 0;
}
static __forceinline __int64 CountAt(tagPOGODATASET *data, int index)
{
    if (index >= 0 && (unsigned)index < data->node->profile->callees)
        return data->counts[index];
    return 0;
}

// Inlines the best calls of `node` into `root` as long as there is space, and goes on in what was inlined.
// Returns the space that is left.
// @ 0x1020fd80 forced frame align pad; reg _grown$1 ecx; reg _callee$1#2 edi; prio _data$1 86; reg _recorded$1#2 ebx; reg _data$1#1 ecx; reg _data$1#2 ecx; reg t1075 eax; corder _node$1 < _calls$1 < _root$1
int PogoInlineDecisionsFunc(tagCALLGRAPHNODE *root, tagCALLGRAPHNODE *node, tagPOGODATASET *rootData, tagPOGODATASET *data,
                            int space, int flags, tagBV *params)
{
    if (!IsReadable(node))
        return space;
    int always = 0;
    tagPOGOINLINEE *list = 0;
    NoCodeGenPass = 0;
    tagBV *substituted = NewSet(POOL_LOCAL);
    for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->nextCallee) {
        tagCALLGRAPHNODE *callee = edge->callee;
        if (!IsReadable(callee))
            continue;
        if ((root->symbol->flags_20 & 0x1000) && (callee->profile->flags & 4))
            continue;
        int calls = 0;
        for (tagCALLGRAPHCALLSITE *site = edge->sites; site; site = site->next) {
            if (!IsCandidate(site, callee))
                continue;
            tagSYMBOL *called = CalledBy(node, site->number);
            if (called && callee->symbol == called)
                calls++;
        }
        if (!calls)
            continue;
        for (tagCALLGRAPHCALLSITE *site = edge->sites; site; site = site->next) {
            if (!IsCandidate(site, callee))
                continue;
            tagSYMBOL *called = CalledBy(node, site->number);
            if (!called)
                continue;
            if ((root->flags_b2 & 0x10) && (callee->flags & NODE_PARTIAL))
                PogoInlineUndoPartialInlinee(callee->symbol);
            if (callee->symbol == called)
                PogoInlineProcessCallSite(rootData, node, data, callee->symbol, site, site->number, &list, flags, &always);
        }
    }
    NoCodeGenPass = 1;
    int recorded = always;
    if (recorded) {
        data->alwaysInlined = (unsigned short *)getmem(POOL_POGO, (recorded + 1) * sizeof(unsigned short));
        recorded = 0;
    }
    for (tagPOGOINLINEE *next = list; next;) {
        tagPOGOINLINEE *item = next;
        next = next->next;
        int index = item->site->number - 1;
        tagSYMBOL *symbol = CalledAt(node, index);
        if (!symbol)
            continue;
        tagCALLGRAPHNODE *callee = symbol->node;
        unsigned long id = item->site->id + data->id;
        int overhead = PogoInlineOverhead(0, callee);
        tagPOGODATASET *calleeData;
        if (IsAlwaysInlined(symbol)) {
            id = 0;
            calleeData = &g_103fa958;
            g_103fa958.calls = CountAt(data, index);
            g_103fa958.executed = callee->profile->size * g_103fa958.calls;
        } else {
            calleeData = PogoPrepLocateDataSet(callee, id);
            if (!calleeData) {
                calleeData = PogoPrepAllocateDataSet(callee, id);
                calleeData->flags |= 2;
                calleeData->record = PogoPrepCreatePGDDataSet(callee);
                if (callee->flags & NODE_PARTIAL)
                    calleeData->partial = NewSet(POOL_POGO);
            }
        }
        if (item->benefit && (item->benefit < 0 || (unsigned)space >= (unsigned)(calleeData->size - overhead))) {
            SbvFreeList(substituted);
            if (node->profile->substituted && node->profile->substituted[index])
                SbvCopy(substituted, node->profile->substituted[index]);
            if (params && node->profile->paramSubstituted) {
                tagSBVNEXTPOS pos;
                for (int param = SbvNextEx(params, &pos); param != -1; param = SbvNextEx(0, &pos))
                    if (node->profile->paramSubstituted[param] && node->profile->paramSubstituted[param][index])
                        SbvOr(substituted, node->profile->paramSubstituted[param][index]);
            }
            if (IsAlwaysInlined(symbol)) {
                data->alwaysInlined[recorded++] = index + 1;
            } else {
                tagPOGODATASET *remainder = calleeData->remainder;
                if (remainder) {
                    if (PogoInlineCantDirectSubstParams(calleeData, substituted)) {
                        PogoInlineUndoPartialInlineDS(callee, calleeData);
                    } else {
                        PogoInlineCombineRmdrDS(callee, remainder);
                        calleeData->remainder = 0;
                        remainder->next = PogoDataSetsFreeList;
                        PogoDataSetsFreeList = remainder;
                    }
                }
                calleeData->flags |= 1;
            }
            if (PogoPagePacker)
                LayoutInline(root->symbol, symbol, calleeData, CountAt(data, index));
            else
                PogoLayoutInline(root->symbol, symbol, calleeData, CountAt(data, index));
            PogoPrepUpdateDynInst(root, callee, calleeData);
            rootData->executed += calleeData->executed;
            FunctionProfile *info = node->profile;
            int in28 = IsSiteIn(info->sites_28, index);
            int in24 = IsSiteIn(info->sites_24, index);
            int in20 = IsSiteIn(info->sites_20, index);
            int calleeFlags = InlSetParentFlags(flags, 0, info->flags >> 1 & 1, in20, in24, in28);
            int left = PogoInlineDecisionsFunc(root, callee, rootData, calleeData, space, calleeFlags, substituted);
            int grown = calleeData->size - overhead;
            if (grown < 0)
                grown = 0;
            space = left - grown;
            if (space < 0)
                space = 0;
        } else {
            if ((callee->flags & NODE_PARTIAL) && calleeData->calls)
                PogoInlineUndoPartialInlinee(callee->symbol);
            if (calleeData->remainder)
                SbvFreeList(calleeData->partial);
            PogoPrepCombineDataSetsOnPath(callee, callee->optPath, id);
        }
    }
    if (data->alwaysInlined)
        data->alwaysInlined[recorded] = 0;
    SbvFree(substituted);
    return space;
}
