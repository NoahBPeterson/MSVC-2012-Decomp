// build: ltcg /Ob1
// Drops the call sites that the profile database has no record of.
#include "callgraph.h"
#include "fesymbol.h"
#include "symbol.h"
#include "bitvector.h"

typedef unsigned long BVWORD;
struct BlockNumbers {
    int field_0;
    int field_4;
    unsigned first;
    char field_c[8];
    unsigned char number;
};
#pragma pack(push, 1)
#pragma pack(pop)
struct tagPOGODATASET {
    tagPOGODATASET *next;
    tagCALLGRAPHNODE *node;
    unsigned long id;
    char field_c[0x10];
    __int64 *counts;
    char field_20[0x20];
    tagBV *partial;
    int field_44;
    tagBV *params;
    int *remainders;
};
struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;
    int field_4;
    int id;
    unsigned short number;
};
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char field_4[0xc];
    tagCALLGRAPHCALLSITE *sites;
};
#pragma pack(push, 1)
#pragma pack(pop)
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
struct PogoDbNode { unsigned long symbol; };
struct PogoDbCallee { int field_0; unsigned number; };
extern "C" __declspec(dllimport) PogoDbNode *__stdcall PogoDbReadCallGraphNode(PogoDbNode *);
extern "C" __declspec(dllimport) PogoDbCallee *__stdcall PogoDbReadCallGraphCallee(PogoDbCallee *, PogoDbNode *);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseCallGraph();
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma function(memset)
char *getmem(unsigned, unsigned);
tagSYMBOL *PogoCgMapPogoSymIdToSsr(unsigned long);
tagCALLGRAPHEDGE *PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
__declspec(noinline) tagCALLGRAPHCALLSITE *PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *edge, unsigned number)
{
    tagCALLGRAPHCALLSITE *site = edge->sites;
    while (site && site->number != number)
        site = site->next;
    return site;
}
static __forceinline int IndexOf(int number)
{
    __assume(number != 0x7fffffff);
    return number - 1;
}
static __forceinline tagSYMBOL *Called(FunctionProfile *data, int number)
{
    if (IndexOf(number) >= 0 && (unsigned)IndexOf(number) < data->symbolCount)
        return data->symbols[IndexOf(number)];
    return 0;
}
// @ 0x102111c0 forced shrinkwrap off; reg _callee$1 edi
void PogoInlinePruneCallSites()
{
    unsigned capacity = 0;
    PogoDbCallee **found;
    for (PogoDbNode *record = PogoDbReadCallGraphNode(0); record; record = PogoDbReadCallGraphNode(record)) {
        tagSYMBOL *sym = PogoCgMapPogoSymIdToSsr(record->symbol);
        if (!sym || !Bit(sym->bits, 15))
            continue;
        tagCALLGRAPHNODE *node = sym->node;
        if (!node)
            continue;
        unsigned flags = node->flags;
        if ((flags & 0x10000) || !(flags & 0x2000))
            continue;
        unsigned count = node->profile->symbolCount;
        if (!count)
            continue;
        if (capacity < count) {
            capacity = count;
            found = (PogoDbCallee **)getmem(8, count * 4 + 4);
        } else
            memset(found, 0, count * 4 + 4);
        for (PogoDbCallee *callee = PogoDbReadCallGraphCallee(0, record); callee; callee = PogoDbReadCallGraphCallee(callee, record)) {
            FunctionProfile *data = node->profile;
            if (callee->number > data->symbolCount)
                continue;
            tagSYMBOL *target = Called(data, callee->number);
            if (!target)
                continue;
            tagCALLGRAPHEDGE *edge = PogoCgFindCallGraphCallee(node, target);
            if (!edge)
                continue;
            unsigned number = callee->number;
            if (PogoCgFindCallGraphCallSite(edge, number))
                found[number] = callee;
        }
        for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->next)
            for (tagCALLGRAPHCALLSITE *site = edge->sites; site; site = site->next) {
                unsigned number = site->number;
                if (number && number <= node->profile->symbolCount && !found[number])
                    site->id = -1;
            }
    }
    PogoDbCloseCallGraph();
}
