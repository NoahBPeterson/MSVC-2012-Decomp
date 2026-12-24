// GSOpt (gs.obj): works out whether a function needs its /GS cookie at all, and records for its callers which of its
// pointer parameters are written through within known bounds.
// build: /GS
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

// What the interprocedural pass found out about a function; written only while CanWriteRealValue says so.
class BottomUpInformation {
    char field_0[0x24];
    tagPARAMPTRGSINFO *ipParamPtrGSInfo;    // 0x24
    char field_28[0x10];
    unsigned char ipParamPtrGSInfoCount;    // 0x38

    bool CanWriteRealValue();
public:
    void set_ipParamPtrGSInfo(tagPARAMPTRGSINFO *infos)
    {
        if (CanWriteRealValue())
            ipParamPtrGSInfo = infos;
    }
    void set_ipParamPtrGSInfoCount(unsigned char count)
    {
        if (CanWriteRealValue())
            ipParamPtrGSInfoCount = count;
    }
};
struct SymInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;           // 0x50
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x1c];
    int size;
    unsigned flags;                         // 0x20
    char field_24[0x10];
    unsigned char kind;                     // 0x34; 1: a variable
    char field_35[0xa];
    unsigned char : 1;                      // 0x3f
    unsigned char storage : 3;              //       1: automatic, 3: parameter
    unsigned char : 4;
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
    char field_8[0x24];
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
    unsigned : 2;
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
extern __declspec(thread) ThreadState tls_0;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite {};
template <class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

tagBV *BvAllocPbv(tagMEMPOOL pool);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
bool GSOptAnalyzeFunc(tagFUNC *func, int count, tagPARAMPTRGSINFO *const infos, tagBV *unsafe);
int GSBufferCandidate(tagFUNC *func, tagSYMBOL *local);
tagSYMBOL *foreach_ssr(tagSYMTAB *table, tagSYMBOL *previous);
tagSYM *SSGetBESym(tagSYMBOL *sym);
void SymFree(tagSYM *sym);
char *getmem(unsigned pool, unsigned size);
void freemem(tagMEMPOOL pool);

// SSGetBESym in line.
__forceinline tagSYM *GetBackendSym(tagSYMBOL *sym)
{
    FESYMMAP::MapEntry *entry = tls_0.symbols.GetEntry(sym, false, false);
    return entry ? entry->beSym : 0;
}
static __forceinline bool IsAuto(tagSYMBOL *sym) { return sym->kind == 1 && sym->storage == 1; }
static __forceinline bool IsParameter(tagSYMBOL *sym) { return sym->kind == 1 && sym->storage == 3; }

// @ 0x1005f3f0 open 85% inline: whole body from the original; repeated reads of the symbol fields are shared here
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
    int dropCookie = func->hasUnsafeUse ? 0 : 1;
    int record = 1;
    if (keepInfo || !CGnodes.value || tls_0.field_dd00)
        record = 0;

    int used = 0;
    tagSYMBOL *next;
    for (tagSYMBOL *sym = foreach_ssr(func->symbols, 0); sym; sym = next) {
        next = foreach_ssr(func->symbols, sym);
        if (!IsAuto(sym) && !IsParameter(sym))
            continue;
        if (!GetBackendSym(sym) || !GetBackendSym(sym)->symbol)
            continue;
        tagSYM *base = GetBackendSym(sym)->base;
        if ((IsAuto(sym) || IsParameter(sym)) && GSBufferCandidate(func, sym)) {
            if (!SbvTestBit(unsafe, base->number))
                sym->flags &= ~0x4000000;
            else
                dropCookie = 0;
        }
        if (IsParameter(sym) && record && sym != func->returnSymbol) {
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
        func->symbol->info->bottomUp.set_ipParamPtrGSInfoCount(used);
        if (used) {
            tagPARAMPTRGSINFO *list = (tagPARAMPTRGSINFO *)getmem(MEMPOOL_FUNC, used * sizeof(tagPARAMPTRGSINFO));
            func->symbol->info->bottomUp.set_ipParamPtrGSInfo(list);
            list += used;
            for (int i = 0; i <= count; i++)
                if (infos[i].offset != UNKNOWN_OFFSET)
                    *--list = infos[i];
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
