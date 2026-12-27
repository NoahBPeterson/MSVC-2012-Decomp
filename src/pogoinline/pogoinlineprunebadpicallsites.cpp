// Undoes partial inlining at indirect call sites that the profile no longer matches.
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
// The symbol called at a call site, or null when the number is out of range.
static __forceinline tagSYMBOL *CalledAt(tagCALLGRAPHNODE *node, int at)
{
    if (at >= 0 && (unsigned)at < node->data->callees)
        return node->data->symbols[at];
    return 0;
}
struct tagFBVNEXTPOS { int field_0[5]; };
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
tagCALLGRAPHEDGE *PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
tagCALLGRAPHCALLSITE *PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned);
tagPOGODATASET *PogoPrepLocateDataSet(tagCALLGRAPHNODE *, unsigned long);
void PogoInlineUndoPartialInlineDS(tagCALLGRAPHNODE *, tagPOGODATASET *);
void SbvFreeList(tagBV *);
static __forceinline void Undo(tagSYMBOL *sym, unsigned long id)
{
    tagPOGODATASET *set = PogoPrepLocateDataSet(sym->node, id);
    if (set) {
        PogoInlineUndoPartialInlineDS(sym->node, set);
        SbvFreeList(set->partial);
    }
}
// @ 0x102110a0 forced conv ?PogoInlineUndoPartialInlineDS@@YIXPAUtagCALLGRAPHNODE@@PAUtagPOGODATASET@@@Z dead=0; frame align pad
void PogoInlinePruneBadPICallSites()
{
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if ((node->field_fe & 1) || !node->data->callees)
            continue;
        tagFBVNEXTPOS pos;
        int at;
        for (at = FbvNextEx(node->data->indirect, &pos); at != -1; at = FbvNextEx(0, &pos)) {
            tagSYMBOL *sym = CalledAt(node, at);
            if (!sym || !(sym->node->flags & 0x100))
                continue;
            tagCALLGRAPHEDGE *edge = PogoCgFindCallGraphCallee(node, sym);
            if (!edge)
                continue;
            tagCALLGRAPHCALLSITE *site = PogoCgFindCallGraphCallSite(edge, at + 1);
            if (!site || site->id == -1)
                continue;
            for (tagPOGODATASET *set = node->data->first; set; set = set->next)
                Undo(sym, set->id + site->id);
            Undo(sym, node->id + site->id);
        }
    }
}
