// build: /O2 /Zc:wchar_t-
// SsrFree (p2symtab.obj): takes a symbol out of every list and table that names it and puts its record on the free
// list of its type.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagMOD;
struct tagSYMBOL;
struct tagCALLGRAPHNODE;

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
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    int field_4[2];
    tagCALLGRAPHEDGE *edges;    // 0x0c
    char field_10[0x9a];
    int wpaAnalysis;            // 0xaa
};
struct Initializer {
    char field_0[0x18];
    unsigned freed : 1;
};
struct MsilInfo {
    tagSYMBOL *partner;
    tagSYMBOL *owned;
};
struct tagMOD {
    char field_0[0x398];
    unsigned field_398_0 : 1;
    unsigned isMsil : 1;
};
struct tagSYMBOL {
    tagSYMBOL *next;            // 0x00
    char *name;                 // 0x04
    tagMOD *module;             // 0x08
    tagSYMBOL *segment;         // 0x0c
    char field_10[0x10];
    unsigned flags;             // 0x20
    int field_24;
    unsigned long key;          // 0x28
    char field_2c[8];
    unsigned char kind;         // 0x34
    char field_35;
    unsigned char toBeEmitted : 1;      // 0x36
    unsigned char field_36_1 : 7;
    Initializer *initializer;   // 0x37
    unsigned field_3b_0 : 5;    // 0x3b
    unsigned storage : 4;
    unsigned field_3c_1 : 1;
    unsigned isImport : 1;              // bit 10
    unsigned isImportHelper : 1;
    unsigned field_3c_4 : 2;
    unsigned isInLibrary : 1;           // bit 14
    unsigned isDefined : 1;
    unsigned isThunk : 1;               // bit 16
    unsigned field_3d_1 : 1;            // bit 17
    unsigned field_3d_2 : 2;
    unsigned field_3d_4 : 1;            // bit 20
    unsigned field_3d_5 : 11;
    unsigned char field_3f_0 : 5;       // 0x3f
    unsigned char field_3f_5 : 1;
    unsigned char field_3f_6 : 2;
    char field_40[7];
    tagSYMLIST *symbols;        // 0x47: of a segment
    char segmentClass;          // 0x4b
    char segmentKind;           // 0x4c
    char field_4d[7];
    union {
        MsilInfo *msil;         // 0x54: of a function
        struct {
            char field_54[2];
            tagSYMBOL *related; // 0x56: of a segment
        };
        struct {
            char field_54_2[4];
            tagCALLGRAPHNODE *callNode;     // 0x58: of a function
        };
        struct {
            char field_54_3[6];
            tagSYMBOL *related2;        // 0x5a: of a segment
        };
    };
    char field_5e[0x22];
    tagSYMBOL *nextInOrder;     // 0x80
    tagSYMBOL **linkInOrder;    // 0x84
};
#pragma pack(pop)
struct NameEntry {
    NameEntry *next;
    int field_4;
    tagSYMBOL *symbol;
};
struct tagL2NAMESYMTAB { NameEntry *buckets[0x33d91]; };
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

struct FreeLists {
    char field_0[0x444];
    NameEntry *freeNames;           // 0x444
    char field_448[0x23c];
    tagCALLGRAPHNODE *freeNodes;    // 0x684
};
struct ThreadState {
    union {
        struct {
            char field_0[0x3bc];
            tagSYMBOL *freeSymbols[0x24];   // 0x3bc: by tagSSR_TYPE
        };
        struct {
            char field_0_2[8];
            FreeLists lists;                // 0x008
        };
    };
    char field_690[0x1c8];
    FESYMMAP symbolMap;             // 0x858
};
extern __declspec(thread) ThreadState tls_0;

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
BIT_READER(field_3d_1)
BIT_READER(field_3d_4)
BIT_READER(field_3f_5)
BIT_READER(storage)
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
    NameEntry **link = &L2NameSymtab.buckets[hash % size];
    for (NameEntry *entry = *link; entry; link = &entry->next, entry = entry->next) {
        if (entry->symbol == sym) {
            *link = entry->next;
            FreeLists *state = &tls_0.lists;
            __assume(state != 0);
            entry->next = state->freeNames;
            state->freeNames = entry;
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
    tagCALLGRAPHNODE *node = sym->callNode;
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
        FreeLists *state = &tls_0.lists;
        __assume(state != 0);
        node->next = state->freeNodes;
        state->freeNodes = node;
    }
    if (sym->linkInOrder) {
        *sym->linkInOrder = sym->nextInOrder;
        if (sym->nextInOrder)
            sym->nextInOrder->linkInOrder = sym->linkInOrder;
    }
    sym->nextInOrder = 0;
    sym->linkInOrder = 0;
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
        if (segment->related2)
            SsrFree(segment->related2);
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
        if (sym->callNode && sym->callNode->wpaAnalysis)    // the test of the kind stands above: c2 repeats it otherwise
            FreeWpaAnalysis(SSGetWpaAnalysis(sym));
    }
    if (type == SSR_DEFINED_FUNCTION)
        RemoveCallNode(sym);
    else if (type == SSR_SEGMENT)
        RemoveSegment(sym);
    if (sym->kind == SSR_VARIABLE && (sym->flags & 0x4000))
        SsrRemoveFromDynamicInit(sym);
    else if (segment && segment->segmentKind == 0x1d)
        SsrRemoveInitializerSyms(sym);
    if (Read_toBeEmitted(sym))
        ModRemoveFromToBeEmitted(sym);
    if (type == SSR_VARIABLE && (sym->flags & 0x480) && sym->initializer)
        sym->initializer->freed = 1;
    int freedSegment = 0;
    if ((sym->flags & 0x20) && segment && segment->segmentClass == 7 && !(sym->flags & 0x200))
        freedSegment = FreeOwnSegment(sym, segment);
    else if (type == SSR_SEGMENT && sym->segmentKind == 0x12 && sym->related2)
        SsrFree(sym->related2);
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
        if (sym->msil->owned)
            SsrFree(sym->msil->owned);
        if (Read_field_3d_1(sym)) {
            if (sym->msil->partner)
                sym->msil->partner->msil->partner = 0;
        } else if (!Read_field_3d_4(sym)) {
            if (sym->msil->partner)
                sym->msil->partner->msil->partner = 0;
        }
    }
    RemoveFromMap(&tls_0.symbolMap, sym);
    sym->next = tls_0.freeSymbols[type];
    tls_0.freeSymbols[type] = sym;
    return freedSegment;
}
