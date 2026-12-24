// GSOpt (gs.obj): works out whether a function needs its /GS cookie at all, and records for its callers which of its
// pointer parameters are written through within known bounds.
// build: ltcg /GS /Ob1
struct tagSYM;
struct tagSYMTAB;
enum tagMEMPOOL { MEMPOOL_FUNC = 5, MEMPOOL_GS = 6 };

// One pointer parameter: at most `scale` times the argument `countArg`, and `offset` bytes, are written through it.
struct tagPARAMPTRGSINFO {
    unsigned short index : 5;               // 0x00; 0 is the returned pointer, 0x1f none
    unsigned short countArg : 5;            //       0 for none
    unsigned short scale : 6;
    unsigned short offset;                  // 0x02; 0xffff: not known
};
#define NO_PARAMETER 0x1f
#define UNKNOWN_OFFSET 0xffff

struct SymInfo;
// What the interprocedural pass found out about a function; written only while CanWriteRealValue says so.
class BottomUpInformation {
    char field_0[0x24];
    tagPARAMPTRGSINFO *ipParamPtrGSInfo;    // 0x24
    char field_28[0x10];
    unsigned char ipParamPtrGSInfoCount;    // 0x38

    bool CanWriteRealValue();
public:
    static void set_ipParamPtrGSInfo(SymInfo *info, tagPARAMPTRGSINFO *infos);
    static void set_ipParamPtrGSInfoCount(SymInfo *info, unsigned char count);
};
struct SymInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;           // 0x50
};
inline void BottomUpInformation::set_ipParamPtrGSInfo(SymInfo *info, tagPARAMPTRGSINFO *infos)
{
    if (info->bottomUp.CanWriteRealValue())
        info->bottomUp.ipParamPtrGSInfo = infos;
}
inline void BottomUpInformation::set_ipParamPtrGSInfoCount(SymInfo *info, unsigned char count)
{
    if (info->bottomUp.CanWriteRealValue())
        info->bottomUp.ipParamPtrGSInfoCount = count;
}
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x1c];
    int size;
    unsigned flags;                         // 0x20
    char field_24[4];
    unsigned hash;                          // 0x28
    char field_2c[8];
    unsigned char kind;                     // 0x34; 1: a variable
    char field_35[0xa];
    unsigned char storageBits;              // 0x3f; bits 1 to 3, 1: automatic, 3: parameter
    char field_40[0x18];
    SymInfo *info;                          // 0x58
};
#pragma pack(pop)
struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;                      // 0x04
    char field_8[3];
    unsigned char : 5;                      // 0x0b
    unsigned char field_b_5 : 1;
    unsigned char : 2;
    tagSYM *base;                           // 0x0c
    char field_10[0x10];
    unsigned long number;                   // 0x20
};
class Tuple {
public:
    void *field_0;
    Tuple *next;                            // 0x04
    char field_8[0x1c];
    tagSYM *sym;                            // 0x24
    int field_28;
    Tuple *parameters;                      // 0x2c

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static tagSYM *GetParameter(Tuple *entry, int index);
    static int GetParameterNumberFromSym(Tuple *entry, tagSYM *sym);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                           // 0x1c
};
struct tagFUNC {
    tagSYMBOL *symbol;
    tagSYMBOL *returnSymbol;                // 0x04
    tagBLOCK **blocks;                      // 0x08
    char field_c[0xc];
    tagSYMTAB *symbols;                     // 0x18
    char field_1c[0x4c];
    tagSYMBOL *cookie;                      // 0x68
    char field_6c[0x78];
    unsigned : 1;                           // 0xe4
    unsigned needsCookie : 1;
    unsigned : 1;
    unsigned field_e4_3 : 1;
    unsigned hasUnsafeUse : 1;
    unsigned : 7;
    unsigned field_e4_12 : 1;
    unsigned : 3;
    unsigned field_e4_16 : 1;
    unsigned : 15;
};
struct tagBV {
    void *head;
    unsigned char pool;                     // 0x04
};

struct FESYMMAP {
    struct MapEntry {
        MapEntry *next;
        tagSYMBOL *sym;
        tagSYM *beSym;                      // 0x08
    };
    MapEntry *buckets[0x400];
private:
    MapEntry *GetEntry(tagSYMBOL *sym, bool insert, bool remove);
    friend tagSYM *GetBackendSym(tagSYMBOL *sym);
};
struct ThreadState {
    char field_0[0x858];
    FESYMMAP symbols;                       // 0x858
    char field_1858[0xdcf4 - 0x1858];
    int optimizing;                         // 0xdcf4
    char field_dcf8[8];
    int field_dd00;                         // 0xdd00
    char field_dd04[0x123f4 - 0xdd04];
    int field_123f4;                        // 0x123f4
};
__declspec(thread) ThreadState tls_0;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite {};
template <class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

tagBV *BvAllocPbv(tagMEMPOOL pool);
bool GSOptAnalyzeFunc(tagFUNC *func, int count, tagPARAMPTRGSINFO *const infos, tagBV *unsafe);
tagSYMBOL *foreach_ssr(tagSYMTAB *table, tagSYMBOL *previous);
void SymFree(tagSYM *sym);
char *getmem(unsigned pool, unsigned size);
void freemem(tagMEMPOOL pool);

// The queries below have their matched bodies in bitvect, tuple and buffercandidate.cpp. They only read memory: the
// link knows it, so the code here keeps what it read in registers over these calls.
struct SparseWord {                         // a node of a sparse bit vector
    unsigned long firstBit;
    unsigned long bits[2];
    SparseWord *next;
};
extern const unsigned long BIT_masks[][2];

__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    SparseWord *n = (SparseWord *)bv->head;
    while (n && n->firstBit < (bit & ~63))
        n = n->next;
    if (!n || n->firstBit != (bit & ~63))
        return 0;
    return ((n->bits[0] & BIT_masks[bit & 63][0]) | (n->bits[1] & BIT_masks[bit & 63][1])) != 0;
}

__declspec(noinline) int GSBufferCandidate(tagFUNC *func, tagSYMBOL *local)
{
    if (func->symbol->flags & 0x10000000)
        return 0;
    if (!(local->flags & 0x4000000))
        return 0;
    if (func->field_e4_3)
        return 1;
    return local->size > 4;
}

__declspec(noinline) int Tuple::GetParameterNumberFromSym(Tuple *entry, tagSYM *sym)
{
    sym = sym->base;
    int number = 1;
    for (Tuple *param = entry->parameters; param; param = param->next, ++number)
        if (sym == param->sym->base)
            return number;
    return -1;
}

__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    FESYMMAP *map = &tls_0.symbols;
    __assume(map != 0);
    FESYMMAP::MapEntry *entry = map->buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

__declspec(noinline) tagSYM *Tuple::GetParameter(Tuple *entry, int index)
{
    int number = 1;
    for (Tuple *param = entry->parameters; param; param = param->next, ++number)
        if (number == index)
            return param->sym;
    return SSGetBESym(entry->sym->symbol);
}

// SSGetBESym in line.
__forceinline tagSYM *GetBackendSym(tagSYMBOL *sym)
{
    FESYMMAP::MapEntry *entry = tls_0.symbols.GetEntry(sym, false, false);
    return entry ? entry->beSym : 0;
}
// By-value reads of a symbol; the __assume keeps them int-sized compares, as in the original.
static __forceinline int Kind(tagSYMBOL *sym)
{
    int kind = sym->kind;
    __assume(kind >= 0);
    return kind;
}
static __forceinline int Storage(tagSYMBOL *sym)
{
    int storage = (sym->storageBits >> 1) & 7;
    __assume(storage >= 0);
    return storage;
}
static __forceinline int IsVariable(int kind, tagSYMBOL *sym)
{
    return kind == 1 && (Storage(sym) == 1 || Storage(sym) == 3);
}
static __forceinline int IsParameter(int kind, tagSYMBOL *sym) { return kind == 1 && Storage(sym) == 3; }

// @ 0x1005f3f0 forced 0,1,72,2,3,4,5,6,7,8,9,10,11,12,14,15,44,45,46,47,54,55,56,57,58,59,60,61,62,63,64,65,66,67,69,71,16,18,19,21,22,23,25,26,27,29,33,34,35,36,37,38,39,40,42,17~,28~,48,49,50,52,30,32,70,13,31,68,20,41,43,51,53,24; conv ?GSOptAnalyzeFunc@@YI_NPAUtagFUNC@@HQAUtagPARAMPTRGSINFO@@PAUtagBV@@@Z dead=1; conv ?CanWriteRealValue@BottomUpInformation@@AAE_NXZ dead=0; order 26 5 < 2
void GSOpt(tagFUNC *func, int keepInfo)
{
    int count = 0;
    if (func->field_e4_16 || !tls_0.optimizing)
        return;
    if (FWvmSafe.value || tls_0.field_123f4)
        return;
    Tuple *entry = Tuple::FindNext(func->blocks[0]->first, 0x17);
    for (Tuple *param = entry->parameters; param; param = param->next)
        ++count;
    if ((unsigned)count >= 0x1f)
        return;

    tagBV *unsafe = BvAllocPbv(MEMPOOL_GS);
    unsafe->pool = MEMPOOL_GS;
    tagPARAMPTRGSINFO infos[33];
    for (int i = 0; i <= count; i++) {
        infos[i].index = i;
        infos[i].countArg = 0;
        infos[i].scale = 1;
        infos[i].offset = 0;
    }
    func->hasUnsafeUse = GSOptAnalyzeFunc(func, count, infos, unsafe);
    int used = 0;
    int dropCookie = 1;
    if (func->hasUnsafeUse)
        dropCookie = 0;
    int record;
    if (keepInfo || !CGnodes.value || tls_0.field_dd00)
        record = 0;
    else
        record = 1;

    tagSYMBOL *next;
    for (tagSYMBOL *sym = foreach_ssr(func->symbols, 0); sym; sym = next) {
        next = foreach_ssr(func->symbols, sym);
        if (Kind(sym) != 1)
            continue;
        int first = Storage(sym);
        if (first != 1 && first != 3)
            continue;
        if (!GetBackendSym(sym))
            continue;
        tagSYM *backend = GetBackendSym(sym);
        if (!backend->symbol)
            continue;
        tagSYM *base = backend->base;
        if (IsVariable(Kind(sym), sym) && GSBufferCandidate(func, sym)) {
            if (!SbvTestBit(unsafe, base->number))
                sym->flags &= ~0x4000000;
            else
                dropCookie = 0;
        }
        if (IsParameter(Kind(sym), sym) && record && sym != func->returnSymbol) {
            int number = Tuple::GetParameterNumberFromSym(entry, base);
            if (base->field_b_5 && !SbvTestBit(unsafe, base->number)
                && (!infos[number].countArg
                    || !SbvTestBit(unsafe, Tuple::GetParameter(entry, infos[number].countArg)->number))) {
                ++used;
            } else {
                infos[number].index = NO_PARAMETER;
                infos[number].countArg = 0;
                infos[number].scale = 0x3f;
                infos[number].offset = UNKNOWN_OFFSET;
            }
        }
    }

    if (record) {
        tagSYMBOL *symbol = func->symbol;
        if (infos[0].index && !SbvTestBit(unsafe, 0)
            && !SbvTestBit(unsafe, Tuple::GetParameter(entry, infos[0].index)->number)
            && (!infos[0].countArg
                || !SbvTestBit(unsafe, Tuple::GetParameter(entry, infos[0].countArg)->number))) {
            infos[0].index = 0;
            ++used;
        } else {
            infos[0].index = NO_PARAMETER;
            infos[0].countArg = 0;
            infos[0].offset = UNKNOWN_OFFSET;
            infos[0].scale = 0x3f;
        }
        BottomUpInformation::set_ipParamPtrGSInfoCount(symbol->info, used);
        if (used) {
            tagPARAMPTRGSINFO *list = (tagPARAMPTRGSINFO *)getmem(MEMPOOL_FUNC, used * sizeof(tagPARAMPTRGSINFO));
            BottomUpInformation::set_ipParamPtrGSInfo(symbol->info, list);
            for (int i = 0; i <= count; i++)
                if (infos[i].offset != UNKNOWN_OFFSET)
                    list[--used] = infos[i];
        }
    }

    if (dropCookie && !func->field_e4_12) {
        if (func->cookie)
            SymFree(SSGetBESym(func->cookie));
        func->cookie = 0;
        func->needsCookie = 0;
    } else {
        func->needsCookie = 1;
    }
    freemem(MEMPOOL_GS);
}
