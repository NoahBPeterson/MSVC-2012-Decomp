// build: /O2
// getsym (p2symtab.obj): reads the symbol records of a module, or of one function, from the IL and enters them into
// the symbol tables.
class ValidateNoWorkerWrite;
class NoValidation;
template<class T, class Policy> class AccessControlled { public: T value; };
class rwlock {
public:
    __declspec(nothrow) void AcquireExclusive();
    __declspec(nothrow) void Release();
};
struct tagILMAP;
struct tagSYMTAB;
struct tagSYMBOL;
enum PutSymFlags { PUT_DEFAULT = 0 };

enum Linkage { LINK_1 = 1, LINK_2, LINK_AUTO, LINK_4, LINK_5, LINK_6, LINK_7 };

struct FunctionInfo {                                   // of a function symbol
    char field_0[0x14];
    signed char special;                                // 0x14, 8, 9, 16: the C++ unwind helpers
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *segment;                                 // 0x0c
    char field_10[0xc];
    long size;                                          // 0x1c
    unsigned flags;                                     // 0x20
    char field_24[4];
    unsigned long key;                                  // 0x28
    char field_2c[8];
    unsigned char kind;                                 // 0x34
    char field_35;
    unsigned char field_36_0 : 3;                       // 0x36
    unsigned char listed : 1;                           // 0x36, 8: is in the block's list
    unsigned char field_36_4 : 1;
    unsigned char permanent : 1;                        // 0x36, 0x20
    unsigned char field_36_6 : 2;
    char field_37[4];
    unsigned type : 5;                                  // 0x3b
    unsigned storage : 4;
    unsigned field_3b_9 : 1;
    unsigned imported : 1;                              // 0x3b, 0x400
    unsigned field_3b_11 : 4;
    unsigned defined : 1;                               // 0x3b, 0x8000
    unsigned field_3b_16 : 16;
    unsigned char field_3f_0 : 1;
    unsigned char linkage : 3;                          // 0x3f
    unsigned char field_3f_4 : 1;
    unsigned char field_3f_5 : 3;
    union {
        struct {
            unsigned char field_40 : 4;
            unsigned char alignCode : 4;                // 0x40
            unsigned char field_41;
            unsigned char field_42 : 5;
            unsigned char alignFixed : 1;               // 0x42, 0x20
            unsigned char field_42_6 : 2;
        };
        struct {                                        // a segment
            char field_40s[3];
            unsigned long segmentAlign;                 // 0x43
        };
        struct {                                        // a function
            char field_40f[4];
            long returnSize;                            // 0x44
        };
        struct {                                        // a block
            char field_40b[9];
            unsigned char blockKind;                    // 0x49
            char field_4a[2];
            unsigned char segmentKind;                  // 0x4c
        };
    };
    char field_4d[7];
    FunctionInfo *info;                                 // 0x54
    char field_58[4];
    unsigned functionFlags;                             // 0x5c
    char field_60[4];
    int order;                                          // 0x64
    char field_68[0x18];
    tagSYMBOL *nextEntry;                               // 0x80, the list of entry points, in the order of `order`
    tagSYMBOL **previousEntry;                          // 0x84

    __forceinline unsigned LinkageOf() const { unsigned value = linkage; __assume(value <= 7); return value; }
    __forceinline unsigned KindOf() const { unsigned value = kind; return value; }
    __forceinline unsigned StorageOf() const { unsigned value = storage; __assume(value <= 15); return value; }
    __forceinline unsigned TypeOf() const { unsigned value = type; __assume(value <= 31); return value; }
    __forceinline unsigned IsDefined() const { unsigned value = defined; __assume(value <= 1); return value; }
    __forceinline unsigned IsImported() const { unsigned value = imported; __assume(value <= 1); return value; }
    __forceinline unsigned IsAlignFixed() const { unsigned value = alignFixed; __assume(value <= 1); return value; }
    __forceinline unsigned IsPermanent() const { unsigned value = permanent; __assume(value <= 1); return value; }
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    char field_4[0x14];
    tagSYMTAB *symtab;                                  // 0x18
    char field_1c[0xc];
    struct BlockSymbols *blocks;                        // 0x28
};
struct SymbolList {
    SymbolList *next;
    tagSYMBOL *symbol;
};
struct BlockSymbols {
    unsigned short kind;                                // 0x00
    SymbolList *symbols;                                // 0x04
    int field_8;
    BlockSymbols *next;                                 // 0x0c
    int field_10[2];
};
struct ScopeSymbols {
    SymbolList *symbols;                                // 0x00
    ScopeSymbols *next;                                 // 0x04
    ScopeSymbols *previous;                             // 0x08
    int field_c;
};
struct SizedSymbol {
    SizedSymbol *next;
    tagSYMBOL *symbol;
    long size;                                          // 0x08, of the aggregate before it became a pointer
};
struct tagSYM {
    char field_0[12];
    tagSYM *base;
};
struct MapEntry {
    MapEntry *next;
    tagSYMBOL *symbol;
    tagSYM *sym;                                        // 0x08
};
struct SymbolMap { MapEntry *buckets[0x400]; };
struct tagMOD {
    char field_0[0x34c];
    int linkMode;                                       // 0x34c
    char field_350[0x44];
    unsigned flags;                                     // 0x394
    unsigned managedFlags;                              // 0x398
};
struct pool {
    pool *next;
    unsigned size;
};
struct pool_header {
    pool *blocks;                                       // 0x08
    char *next;                                         // 0x0c
    unsigned left;                                      // 0x10
    char *spare;                                        // 0x14
    unsigned spareLeft;                                 // 0x18
};
class MEMALLO { public: static __declspec(nothrow) pool *GetPool(); };
struct ThreadState {                                    // names count from the start of the thread's block
    pool_header memory;                                 // 0x008
    char field_1c[0x850 - 0x1c];
    tagMOD *module;                                     // 0x850
    int field_854;
    SymbolMap symMap;                                   // 0x858
    char field_1858[0x10730 - 0x1858];
    SizedSymbol *sizedSymbols;                          // 0x10730
    BlockSymbols *block;                                // 0x10734
    int field_10738;
    int phase;                                          // 0x1073c
    char field_10740[0x108bc - 0x10740];
    ScopeSymbols *scope;                                // 0x108bc
    char field_108c0[0x123f4 - 0x108c0];
    int managed;                                        // 0x123f4
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
extern __declspec(thread) ThreadBlock tls_0;

extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, Ltcg, PogoMasterFlag, AlignmentInfo;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindDtor, WvmSsrCallUnwindDelDtor, WvmSsrCallUnwindVecDtor;
extern rwlock *global_symtab_lock;
extern tagSYMTAB Symtab0;
extern int g_103fa9f4;                                  // 1: the next one has its first value
extern tagSYMBOL **g_10304040;                          // where the last entry point went into the list

// None of these throws (the link of the original saw that): no unwind code for the lock.
#define NOTHROW __declspec(nothrow)
__declspec(noreturn) NOTHROW void assert(const unsigned short *, int);
extern "C" void *__cdecl memset(void *, int, unsigned);
NOTHROW void CiEmitM2NandN2Mentries(tagSYMBOL *);
NOTHROW long datalloc(tagSYMBOL *);
NOTHROW char *getmem(unsigned pool, unsigned size);
NOTHROW int InlMightInlineEntry(tagSYMBOL *, tagSYMBOL *);
NOTHROW int MdmSizeBasedAlignment(int size, int align);
NOTHROW void PogoCgTrackImportEntry(tagSYMBOL *);
NOTHROW void PogoSetFunctionSegment(tagSYMBOL *);
NOTHROW tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
NOTHROW tagSYMBOL *readsym(tagILMAP *, int, int, int);
NOTHROW tagSYMBOL *seginit(tagSYMBOL *);
NOTHROW tagSYM *SSGetBESym(tagSYMBOL *);
NOTHROW void SsrAddToDynamicInit(tagSYMBOL *);
NOTHROW void SsrSegmap(tagSYMBOL *, int);
NOTHROW tagSYMBOL *symadd(tagSYMBOL *, int);
NOTHROW void SymChangeAlignment(tagSYM *, unsigned char);
NOTHROW tagSYMBOL *symtablook(tagSYMTAB *, unsigned long);
NOTHROW int to_be_emitted(tagSYMBOL *, int);

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// Takes the lock only when told to.
class ConditionalLock {
    rwlock *lock;
    bool held;
public:
    __forceinline ConditionalLock(rwlock *l, bool take) : lock(l), held(take) { if (held) lock->AcquireExclusive(); }
    __forceinline ~ConditionalLock() { if (held) lock->Release(); }
};

// getmem (0x10128440), inlined for the first pool.
static __forceinline char *PoolAlloc(unsigned size)
{
    pool_header *h = &tls_0.state.memory;
    size = (size + 7) & ~7u;
    if (size <= h->spareLeft) {
        char *p = h->spare;
        h->spare = p + size;
        h->spareLeft -= size;
        return p;
    }
    if (size <= h->left) {
        char *p = h->next;
        h->next = p + size;
        h->left -= size;
        return p;
    }
    pool *b = MEMALLO::GetPool();
    if (0xff8 - size < h->left) {
        b->next = h->blocks->next;
        h->blocks->next = b;
        char *data = (char *)(b + 1);
        h->spareLeft = b->size - size;
        memset(data, 0, b->size & ~3u);
        h->spare = data + size;
        return data;
    }
    b->next = h->blocks;
    h->blocks = b;
    h->spareLeft = h->left;
    h->spare = h->next;
    char *data = (char *)(b + 1);
    h->next = data;
    h->left = b->size - size;
    memset(data, 0, b->size & ~3u);
    h->next += size;
    return data;
}

static __forceinline int OrderOf(tagSYMBOL *sym)
{
    __assume(sym != 0);
    return sym->order;
}
static __forceinline int SpecialOf(FunctionInfo *info)
{
    signed char special = info->special;
    __assume(special >= 0);
    return special;
}

static __forceinline bool IsShared(tagSYMBOL *sym)
{
    switch (sym->linkage) {
    case 2:
    case 4:
        return true;
    case 1:
    case 3:
    case 6:
    case 7:
        return false;
    default:
        __assume(0);
    }
}

// The size field of an aggregate that is one vector register says which: this gives it its type and its real size.
template<long tagSYMBOL::*Size> static __forceinline void NormalizeVector(tagSYMBOL *sym)
{
    switch (sym->*Size) {
    case 8: break;
    case 0x10: sym->type = 0x13; sym->*Size = 0x10; break;
    case 0x11: sym->type = 0x12; sym->*Size = 0x10; break;
    case 0x12: sym->type = 0x11; sym->*Size = 0x10; break;
    case 0x1d: sym->type = 0x14; sym->*Size = 0x20; break;
    case 0x1e: sym->type = 0x16; sym->*Size = 0x20; break;
    case 0x1f: sym->type = 0x15; sym->*Size = 0x20; break;
    default: __assume(0);
    }
}

// MdmParamAlignment (mdmisc/paramalign.cpp), inlined.
static __forceinline unsigned long ParamAlignment(tagSYMBOL *sym)
{
    switch (sym->type) {
    case 13:
    case 17:
    case 18:
        return sym->size;
    case 20:
    case 21:
    case 22:
        return 32;
    }
    return 8;
}

template<int Use> static __forceinline unsigned char AlignmentLog(unsigned long size)
{
    unsigned count = 0;
    while (size >>= 1)
        ++count;
    return (unsigned char)count;
}

// SsrChangeAlignment (p2symtab/param_alignment.cpp), inlined.
static __forceinline void ChangeAlignment(tagSYMBOL *sym, unsigned char logAlignment)
{
    SymbolMap *map = &tls_0.state.symMap;
    sym->alignCode = logAlignment;
    __assume(map != 0);
    MapEntry *entry = map->buckets[sym->key & 0x3ff];
    while (entry && entry->symbol != sym)
        entry = entry->next;
    tagSYM *be = entry ? entry->sym : 0;
    if (be)
        SymChangeAlignment(be->base, sym->alignCode + 1);
}

// SsrAlignParam (p2symtab/ssralignparam.cpp), inlined.
static __forceinline void AlignParam(tagSYMBOL *sym)
{
    unsigned long size = ParamAlignment(sym);
    if (sym->IsAlignFixed()) {
        sym->alignCode = AlignmentLog<1>(size);
        if (SSGetBESym(sym))
            SymChangeAlignment(SSGetBESym(sym)->base, AlignmentLog<2>(size) + 1);
    } else {
        ChangeAlignment(sym, AlignmentLog<3>(size));
    }
}

// The logarithm comes in as an int here: the original widens it before it goes into the 4 bits. Without the __assume c2
// drops that instruction.
static __forceinline void SetAlignCode(tagSYMBOL *sym, unsigned code)
{
    __assume(code <= 0xff);
    sym->alignCode = code;
}

static __forceinline SymbolList *NewEntry(tagSYMBOL *sym)
{
    SymbolList *entry = (SymbolList *)getmem(0, sizeof(SymbolList));
    entry->symbol = sym;
    return entry;
}

// @ 0x10123ee0 forced 0,1,2,3,4,5,6,7,8,9,76,77,78,79,80,81,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,49,50,51,52,37,38,39,40,53,54,61,62,63,94,95,96,97,133,134,207,163,209,210,211,213,214,215,141,142,143,144,146,90,91,92,137,138,64,65,66,110,212,216,164,98,118,119,99,101,102,103,104,105,106,107,108,120,55,56,89,57,58,59,60,67,69,112,139,140,150,151,153,154,70,71,72,73,74,75,41,42,179,43,44,45,46,47,48,124,125,152,217,135,84,85,177,145,88~,111,126,127,128,129,130,109,131,132,193,194,114,86,87,82,83,195,162,93,123,68,136,208,100,121,122,147,148,149,158,115,116,117,180,181,155,156,157,159/166,167,160,168,169,170,171,172,173,174,175,176,178~,182,183,184,161,185,186,187,188,189,190,36,191,192,196,197,198,199,200,201,202,203,204,205,206,218,219,165,113; lines docs/forced/10123ee0.txt
void getsym(tagILMAP *map, tagFUNC *func)
{
    bool global = false;
    tagSYMTAB *table;
    int inlined;
    if (func) {
        State()->sizedSymbols = 0;
        table = func->symtab;
        if (!NoCodeGenPass.value)
            inlined = InlMightInlineEntry(func->symbol, 0);
        else
            inlined = 0;
    } else {
        table = &Symtab0;
        inlined = 0;
        global = true;
    }
    ConditionalLock lock(global_symtab_lock, global);
    if ((tls_0.state.module->flags & 0x1000) && func)
        tls_0.state.block = func->blocks;
    while (tagSYMBOL *sym = readsym(map, inlined, func == 0, 0)) {
        tagSYMBOL *entered; unsigned linkage;
        switch (sym->KindOf()) {
        case 0xd:                                       // a block begins
            if (tls_0.state.module->flags & 0x1000) {
                tls_0.state.block->next = (BlockSymbols *)getmem(0, sizeof(BlockSymbols));
                tls_0.state.block = tls_0.state.block->next;
                tls_0.state.block->symbols = 0;
                tls_0.state.block->kind = sym->blockKind;
            }
            if (tls_0.state.scope) {
                tls_0.state.scope->next = (ScopeSymbols *)PoolAlloc(sizeof(ScopeSymbols));
                tls_0.state.scope->next->previous = tls_0.state.scope;
                tls_0.state.scope = tls_0.state.scope->next;
            }
            continue;
        case 0x12:
        case 0x18:
        case 0x19:
        case 0x1b:
        case 0x20:
            continue;
        case 1:                                         // a variable
            if (sym->KindOf() == 1 && !sym->segment && IsShared(sym) &&
                (sym->StorageOf() == 1 || sym->StorageOf() == 4) && sym->LinkageOf() != 4) {
                if (sym->flags & 0x480)
                    sym->linkage = 2;
                else
                    sym->linkage = 6;
            }
            sym->field_3f_4 = 0;
            if (sym->TypeOf() == 13)
                NormalizeVector<&tagSYMBOL::size>(sym);
            if (sym->LinkageOf() == LINK_AUTO && !tls_0.state.managed &&
                (sym->size > 8 || sym->size <= 0 || (sym->size & (sym->size - 1)))) {
                // An aggregate argument that does not fit a register comes as a pointer.
                if (sym->flags & 0x40000000) {
                    if (tls_0.state.sizedSymbols) {
                        SizedSymbol *entry = (SizedSymbol *)getmem(0, sizeof(SizedSymbol));
                        entry->next = tls_0.state.sizedSymbols;
                        tls_0.state.sizedSymbols = entry;
                    } else
                        tls_0.state.sizedSymbols = (SizedSymbol *)getmem(0, sizeof(SizedSymbol));
                    tls_0.state.sizedSymbols->size = sym->size;
                    tls_0.state.sizedSymbols->symbol = sym;
                }
                sym->size = 8;
                sym->type = 3;
                sym->flags |= 8;
            }
            if (inlined && !(sym->KindOf() == 1 && (sym->LinkageOf() == LINK_AUTO || sym->LinkageOf() == LINK_1))) {
                entered = symtablook(&Symtab0, sym->key);
                if (!entered)
                    entered = putsym(&Symtab0, sym, PUT_DEFAULT);
            } else
                entered = putsym(table, sym, PUT_DEFAULT);
            if (entered->StorageOf() != 4 && entered->StorageOf() != 2 &&
                (entered->LinkageOf() == 2 || entered->LinkageOf() == 4 || entered->LinkageOf() == 6 || entered->LinkageOf() == 5) &&
                !(entered->flags & 0x480) && (entered->flags & 0x60) != 0x20 &&
                (!(entered->flags & 0x200000) || !(entered->flags & 0x1000000)) &&
                !(entered->KindOf() == 1 && (entered->flags & 0x4000)))
                to_be_emitted(entered, entered->IsPermanent());
            SsrSegmap(entered, !func && Ltcg.value && !NoCodeGenPass.value);
            linkage = entered->LinkageOf();
            if (linkage == LINK_1 && !entered->IsAlignFixed() && AlignmentInfo.value)
                SetAlignCode(entered, AlignmentLog<0>(MdmSizeBasedAlignment(entered->size, 1 << entered->alignCode)));
            if (entered->KindOf() == 1 && (entered->flags & 0x4000)) {
                if (sym == entered)
                    SsrAddToDynamicInit(entered);
            } else if (linkage != LINK_AUTO && (linkage == 6 || !(entered->flags & 0x480))) {
                if (linkage != 6 && func)
                    datalloc(entered);
            } else if (linkage == LINK_AUTO)
                AlignParam(entered);
            break;
        case 4:                                         // a function
            if (sym->TypeOf() == 13)
                NormalizeVector<&tagSYMBOL::returnSize>(sym);
            entered = putsym(table, sym, PUT_DEFAULT);
            if (sym != entered)
                break;
            if (tls_0.state.phase == 2 && !Ltcg.value)
                PogoSetFunctionSegment(entered);
            SsrSegmap(entered, Ltcg.value);
            if (PogoMasterFlag.value && entered->IsDefined() && entered->IsImported())
                PogoCgTrackImportEntry(entered);
            if (entered->KindOf() == 4 && entered->IsDefined() && !entered->IsImported()) {
                if (!(g_103fa9f4 & 1)) {
                    g_103fa9f4 |= 1;
                    g_10304040 = 0;
                }
                if (Ltcg.value || !g_10304040 || OrderOf(*g_10304040) > entered->order)
                    g_10304040 = &Eentry_list.value;
                if (!Ltcg.value)
                    while (*g_10304040 && OrderOf(*g_10304040) < entered->order)
                        g_10304040 = &(*g_10304040)->nextEntry;
                tagSYMBOL **link = &entered->nextEntry;
                tagSYMBOL *next = *link = *g_10304040;
                entered->previousEntry = g_10304040;
                if (next)
                    next->previousEntry = link;
                *g_10304040 = entered;
            }
            if (entered->IsDefined()) {
                switch (tls_0.state.module->linkMode) {
                case 0:
                    entered->functionFlags &= ~0x40;
                    break;
                case 1:
                    if (!(entered->functionFlags & 0x2080))
                        entered->functionFlags &= ~0x40;
                    break;
                case -1:
                case 2:
                    break;
                default:
                    __assume(0);
                }
            }
            if ((tls_0.state.module->managedFlags & 2) && (entered->flags & 0x200000)) {
                switch (SpecialOf(entered->info)) {
                case 8:
                    WvmSsrCallUnwindDtor.value = entered;
                    entered->info->special = 6;
                    break;
                case 9:
                    WvmSsrCallUnwindDelDtor.value = entered;
                    entered->info->special = 6;
                    break;
                case 16:
                    WvmSsrCallUnwindVecDtor.value = entered;
                    entered->info->special = 6;
                    break;
                }
            }
            if ((tls_0.state.module->managedFlags & 2) && !(tls_0.state.module->managedFlags & 1) && entered->defined &&
                !(entered->info && entered->info->special >= 0 && entered->info->special <= 5) && !entered->imported)
                CiEmitM2NandN2Mentries(entered);
            break;
        case 9:                                         // a segment
            seginit(sym);
            if (sym->segmentKind == 0 || sym->segmentKind == 0x1b || sym->segmentKind == 0x20 || sym->segmentKind == 0x1f)
                sym->segmentAlign = Seg_align.value;
            entered = symadd(sym, 0);
            break;
        case 3:
        case 5:
        case 7:
        case 8:
        case 0xb:
            entered = putsym(table, sym, PUT_DEFAULT);
            break;
        default:
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x3fe);
        }
        BlockSymbols *block = tls_0.state.block;
        if (block && (tls_0.state.module->flags & 0x1000) && !entered->listed) {
            entered->listed = 1;
            SymbolList *entry = NewEntry(entered); entry->next = block->symbols; block->symbols = entry;
        }
        if (tls_0.state.scope) {
            switch (entered->KindOf()) {
            case 1:
            case 7:
            case 8:
            case 0xb:
                { SymbolList *entry = NewEntry(entered); entry->next = tls_0.state.scope->symbols; tls_0.state.scope->symbols = entry; }
                break;
            }
        }
    }
}
