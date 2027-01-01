// build: /O2 /Zc:wchar_t-
// SsrFree (p2symtab.obj): takes a symbol out of every list and table that names it and puts its record on the free
// list of its type.
#include "module.h"
#include "callgraph.h"
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYMBOL;
#include "fesymbol.h"

enum tagSSR_TYPE {
    SSR_VARIABLE = 1, SSR_VARIABLE_2 = 2, SSR_FUNCTION = 4, SSR_SEGMENT = 9, SSR_DEFINED_FUNCTION = 0xe,
    SSR_THUNK = 0x10
};

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    int field_4[2];
    tagCALLGRAPHNODE *node;     // 0x0c
};
#pragma pack(push, 1)
struct Initializer {
    char field_0[0x18];
    unsigned freed : 1;
};
struct MsilInfo {
    tagSYMBOL *partner;
    tagSYMBOL *owned;
};
#pragma pack(pop)
struct tagHASHBUCKET {
    tagHASHBUCKET *next;
    int field_4;
    tagSYMBOL *symbol;
};
struct tagL2NAMESYMTAB { tagHASHBUCKET *buckets[0x33d91]; };
struct MapEntry {
    MapEntry *next;
    tagSYMBOL *symbol;
};
struct FESYMMAP { MapEntry *buckets[0x400]; };

class ValidateNoWorkerWrite;
class NoValidation;
template<class T, class Policy> class AccessControlled { public: T value; };
template<class T> class InterlockedCounter { public: volatile T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern InterlockedCounter<unsigned long> L2Key;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> ToBeAllocatedSegs;
extern AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindDtor, WvmSsrCallUnwindDelDtor, WvmSsrCallUnwindVecDtor;
extern tagL2NAMESYMTAB L2NameSymtab;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> g_103e81b4;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81a8;      // symbols that wait for something in module g_103e81b4.value

struct _WPAANALYSIS;
int ModRevertReplacedSymbol(tagSYMBOL *);
unsigned long ModHashName(const char *);
void ModDeleteSsrInL2Symtab(tagSYMBOL *);
int ModRemoveFromToBeEmitted(tagSYMBOL *);
void LtcgRemoveFromDifferentSizeSymbolList(tagSYMBOL *);
tagSYMBOL *remove_import(tagSYMBOL *);
void remove_libentry(tagSYMBOL *);
void remove_segment(tagSYMBOL *);
void CgRemoveCallerEdge(tagCALLGRAPHEDGE *, tagCALLGRAPHNODE *);
void CgRemoveOneCallee(tagCALLGRAPHEDGE *);
void CgRemoveFromOrderList(tagCALLGRAPHNODE *);
_WPAANALYSIS *SSGetWpaAnalysis(tagSYMBOL *);
void FreeWpaAnalysis(_WPAANALYSIS *);
void SsrRemoveFromDynamicInit(tagSYMBOL *);
void SsrRemoveInitializerSyms(tagSYMBOL *);

// Accessors with an assertion after the read: c2 then reads each time and keeps the shift of a bit.
#define BIT_READER(name) \
    static __forceinline unsigned Read_##name(tagSYMBOL *sym) { unsigned v = sym->name; __assume(sym != 0); return v; }
BIT_READER(isImport)
BIT_READER(isImportHelper)
BIT_READER(isInLibrary)
BIT_READER(isDefined)
BIT_READER(isThunk)
static __forceinline unsigned Read_field_3d_1(tagSYMBOL *sym) { unsigned v = sym->field_3b_17; __assume(sym != 0); return v; }
static __forceinline unsigned Read_field_3d_4(tagSYMBOL *sym) { unsigned v = sym->field_3b_20; __assume(sym != 0); return v; }
BIT_READER(field_3f_5)
static __forceinline unsigned Read_storage(tagSYMBOL *sym) { unsigned v = sym->storage_3b; __assume(sym != 0); return v; }
static __forceinline unsigned char Read_toBeEmitted(tagSYMBOL *sym) { unsigned char v = sym->toBeEmitted; __assume(sym != 0); return v; }
BIT_READER(key)
BIT_READER(kind)

// The type under which the record was allocated.
static __forceinline unsigned TypeOf(tagSYMBOL *sym)
{
    unsigned type = sym->kind;
    if (type == SSR_FUNCTION) {
        if (Read_isDefined(sym))
            type = SSR_DEFINED_FUNCTION;
        else if (Read_isThunk(sym))
            type = SSR_THUNK;
    } else if (type == SSR_VARIABLE) {
        if (Read_field_3f_5(sym))
            type = SSR_VARIABLE_2;
    }
    return type;
}

static __forceinline void RemoveName(tagSYMBOL *sym)
{
    unsigned long hash = ModHashName(sym->name);
    hash ^= hash >> 16;
    unsigned size = 0x33d91;
    __assume(size != 0);        // so that c2 divides, as the original does
    tagHASHBUCKET **link = &L2NameSymtab.buckets[hash % size];
    for (tagHASHBUCKET *entry = *link; entry; link = &entry->next, entry = entry->next) {
        if (entry->symbol == sym) {
            *link = entry->next;
            CContext *state = &tlsContext;
            __assume(state != 0);
            entry->next = state->freeBuckets;
            state->freeBuckets = entry;
            break;
        }
    }
}

static __forceinline void RemoveFromProgram(tagSYMBOL *sym)
{
    if (sym->module == g_103e81b4.value) {
        for (tagSYMLIST *item = g_103e81a8.value; item; item = item->next) {
            if (item->symbol == sym) {
                item->symbol = 0;
                break;
            }
        }
    }
    if (ModRevertReplacedSymbol(sym)) {
        LtcgRemoveFromDifferentSizeSymbolList(sym);
    } else {
        RemoveName(sym);
        ModDeleteSsrInL2Symtab(sym);
    }
}

static __forceinline bool IsAtMost4(unsigned v) { __assume(v != 0); return v <= 4; }
static __forceinline void RemoveFromSegment(tagSYMBOL *sym)
{
    unsigned storage = Read_storage(sym);
    if (storage == 1 || (storage >= 3 && IsAtMost4(storage))) {
        tagSYMBOL *segment = sym->segment;
        if (segment) {
            tagSYMLIST *item = segment->symbols;
            if (item) {
                if (item->symbol == sym) {
                    segment->symbols = item->next;
                } else {
                    tagSYMLIST *before = item;
                    for (item = item->next; item; item = item->next) {
                        if (item->symbol == sym) {
                            before->next = item->next;
                            break;
                        }
                        before = item;
                    }
                }
            }
        }
    }
}

static __forceinline void RemoveCallNode(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *node = sym->cgnode;
    if (node) {
        for (tagCALLGRAPHEDGE *edge = node->edges; edge;) {
            tagCALLGRAPHEDGE *next = edge->next;
            CgRemoveCallerEdge(edge, edge->node);
            CgRemoveOneCallee(edge);
            edge = next;
        }
        node->edges = 0;
        CgRemoveFromOrderList(node);
        tagCALLGRAPHNODE *before = 0;
        for (tagCALLGRAPHNODE *other = CGnodes.value; other != node; other = other->next)
            before = other;
        if (before)
            before->next = node->next;
        else
            CGnodes.value = node->next;
        node->next = 0;
        CContext *state = &tlsContext;
        __assume(state != 0);
        node->next = state->freeCallNodes;
        state->freeCallNodes = node;
    }
    if (sym->prevLink) {
        *sym->prevLink = sym->nextEntry;
        if (sym->nextEntry)
            sym->nextEntry->prevLink = sym->prevLink;
    }
    sym->nextEntry = 0;
    sym->prevLink = 0;
}

static __forceinline void RemoveSegment(tagSYMBOL *sym)
{
    if (ToBeAllocatedSegs.value) {
        tagSYMLIST **link = &ToBeAllocatedSegs.value;
        tagSYMLIST *item;
        do {
            item = *link;
            if (item->symbol == sym) {
                *link = item->next;
                remove_segment(sym);
                return;
            }
            link = &item->next;
        } while (item->next);
        remove_segment(sym);
    } else {
        remove_segment(sym);
    }
}

static __forceinline void RemoveFromMap(FESYMMAP *map, tagSYMBOL *sym)
{
    unsigned index = sym->key & 0x3ff;
    MapEntry *entry = map->buckets[index], *before = 0;
    for (; entry; entry = entry->next) {
        if (entry->symbol == sym) {
            if (before)
                before->next = entry->next;
            else
                map->buckets[index] = entry->next;
            break;
        }
        before = entry;
    }
}

int SsrFree(tagSYMBOL *sym);

// Frees the segment that was made for this symbol alone; the result is 1 when it did. (The kind is read three ways, or c2 knows it after the first test and drops the later compares, which the original has.)
static __forceinline int FreeOwnSegment(tagSYMBOL *sym, tagSYMBOL *segment)
{
    unsigned kind = Read_kind(sym);
    if (Read_kind(sym) == SSR_FUNCTION && Read_isDefined(sym) && Read_storage(sym) != sym->kind) {
        if (segment->related)
            SsrFree(segment->related);
        if (segment->field_5a)
            SsrFree(segment->field_5a);
        SsrFree(segment);
        return 1;
    }
    if (kind == SSR_VARIABLE) {
        SsrFree(segment);
        return 1;
    }
    return 0;
}

// @ 0x10117e20 forced 0,1,2,3,4,5,6,7,8,10,11,12,13,14,15,16,17,18,20,21,22,23,24,25,27,29,30,31,32,33,34,35,36,37,41,38,95,96,132,133,139,140,26~,61,62,63,64,68,69,77,78,120,121,122,123,124,94,66,67,49,42,43,44,19~,141,46,142,143,101,102,114,52,53,54,55,56,57,58,59,60,135,111,112,9,28,109,110,79,80,81,129,88,89,90,91,45,47,48,97,98,99,147,75,76,73,74,39,40~,70,71,134,72,104,105,106,107,146,130,131,138,136,137~,145,92,93,128~/108,86,144,84,85,113,50,51,100,65,87,115,116,117,118,119,125,126,127,82,83,103; lines docs/forced/10117e20.txt
int SsrFree(tagSYMBOL *sym)
{
    unsigned type = TypeOf(sym);
    if (Ltcg.value && Read_key(sym) >= L2Key.value)
        RemoveFromProgram(sym);
    tagSYMBOL *segment = Read_kind(sym) == SSR_SEGMENT ? 0 : sym->segment;
    if (Read_kind(sym) == SSR_VARIABLE && (sym->flags & 0x800))
        RemoveFromSegment(sym);
    if (Read_kind(sym) == SSR_FUNCTION || Read_kind(sym) == SSR_VARIABLE) {
        if (Read_isImport(sym) && !Read_isImportHelper(sym)) {
            tagSYMBOL *import = remove_import(sym);
            if (import)
                SsrFree(import);
        }
    }
    if (sym->kind == SSR_FUNCTION && Read_isInLibrary(sym))
        remove_libentry(sym);
    if (Read_kind(sym) == SSR_FUNCTION ? Read_isDefined(sym) : Read_kind(sym) == SSR_DEFINED_FUNCTION && Read_kind(sym) != SSR_VARIABLE) {
        if (sym->cgnode && sym->cgnode->wpaAnalysis)    // the test of the kind stands above: c2 repeats it otherwise
            FreeWpaAnalysis(SSGetWpaAnalysis(sym));
    }
    if (type == SSR_DEFINED_FUNCTION)
        RemoveCallNode(sym);
    else if (type == SSR_SEGMENT)
        RemoveSegment(sym);
    if (sym->kind == SSR_VARIABLE && (sym->flags & 0x4000))
        SsrRemoveFromDynamicInit(sym);
    else if (segment && segment->segmentKind_4c_c == 0x1d)
        SsrRemoveInitializerSyms(sym);
    if (Read_toBeEmitted(sym))
        ModRemoveFromToBeEmitted(sym);
    if (type == SSR_VARIABLE && (sym->flags & 0x480) && sym->initializer)
        ((Initializer *)sym->initializer)->freed = 1;
    int freedSegment = 0;
    if ((sym->flags & 0x20) && segment && segment->segmentClass_4b == 7 && !(sym->flags & 0x200))
        freedSegment = FreeOwnSegment(sym, segment);
    else if (type == SSR_SEGMENT && sym->segmentKind_4c_c == 0x12 && sym->field_5a)
        SsrFree(sym->field_5a);
    if (sym == WvmSsrCallUnwindDtor.value)
        WvmSsrCallUnwindDtor.value = 0;
    else if (sym == WvmSsrCallUnwindDelDtor.value)
        WvmSsrCallUnwindDelDtor.value = 0;
    else if (sym == WvmSsrCallUnwindVecDtor.value)
    {
        WvmSsrCallUnwindVecDtor.value = 0;
        _ReadWriteBarrier();    // without it c2 stores without a branch, which the original does not
    }
    if (sym->kind == SSR_FUNCTION && Read_isDefined(sym) && sym->module->isMsil) {
        if (((MsilInfo *)sym->cinfo)->owned)
            SsrFree(((MsilInfo *)sym->cinfo)->owned);
        if (Read_field_3d_1(sym)) {
            if (((MsilInfo *)sym->cinfo)->partner)
                ((MsilInfo *)((MsilInfo *)sym->cinfo)->partner->cinfo)->partner = 0;
        } else if (!Read_field_3d_4(sym)) {
            if (((MsilInfo *)sym->cinfo)->partner)
                ((MsilInfo *)((MsilInfo *)sym->cinfo)->partner->cinfo)->partner = 0;
        }
    }
    RemoveFromMap(&(*(FESYMMAP *)tlsContext.symbolMap), sym);
    sym->next = tlsContext.freeSymbols[type];
    tlsContext.freeSymbols[type] = sym;
    return freedSegment;
}
