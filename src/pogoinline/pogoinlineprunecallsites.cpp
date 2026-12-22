// build: ltcg /Ob1
// Drops the call sites that the profile database has no record of.
typedef unsigned long BVWORD;
struct tagBV {
    void *words;
    unsigned char pool;
};
struct BlockNumbers {
    int field_0;
    int field_4;
    unsigned first;
    char field_c[8];
    unsigned char number;
};
struct tagCALLGRAPHNODE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned bits;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
    char field_5c[0x52];
    unsigned field_ae;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[3];
    tagSYM *owner;
};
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
struct PogoNodeData {
    char field_0[8];
    tagPOGODATASET *first;
    int field_c;
    tagPOGODATASET *current;
    int field_14;
    unsigned callees;
    tagBV *indirect;
    char field_20[0x18];
    tagSYMBOL **symbols;
    char field_3c[0x1c];
    struct tagFLOWGRAPH *graph;
    unsigned size;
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
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[8];
    tagCALLGRAPHEDGE *callees;
    char field_10[0x8e];
    PogoNodeData *data;
    char field_a2[0x25];
    unsigned long id;
    char field_cb[8];
    int depth;
    char field_d7[0x25];
    union { unsigned flags; struct { unsigned char field_fc; unsigned char field_fd; unsigned char field_fe; }; };
};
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
static __forceinline tagSYMBOL *Called(PogoNodeData *data, int number)
{
    if (IndexOf(number) >= 0 && (unsigned)IndexOf(number) < data->callees)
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
        unsigned count = node->data->callees;
        if (!count)
            continue;
        if (capacity < count) {
            capacity = count;
            found = (PogoDbCallee **)getmem(8, count * 4 + 4);
        } else
            memset(found, 0, count * 4 + 4);
        for (PogoDbCallee *callee = PogoDbReadCallGraphCallee(0, record); callee; callee = PogoDbReadCallGraphCallee(callee, record)) {
            PogoNodeData *data = node->data;
            if (callee->number > data->callees)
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
                if (number && number <= node->data->callees && !found[number])
                    site->id = -1;
            }
    }
    PogoDbCloseCallGraph();
}
