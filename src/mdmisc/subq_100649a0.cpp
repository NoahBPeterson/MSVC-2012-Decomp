// build: /Zc:wchar_t-
// @ 0x100649a0 forced 0,1,2,3,4,5,23,24,25,26,15,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,50,51,53,54,55,56,57,58,62,64,65,68,69,70,72,73,75,74,16,19,21,22,17,49,20,59,60,61,6,7,10,11,12,52,66,67,28,30/8,9,27,13,14~,18,29,63,71; speed off; shrinkwrap off; counts fill entry=1000 L2#1=1/0 @0=0; prio _state$1 29; prio t849 24; prio t839 34; prio _func$1 36
// datalloc: give a data symbol its home (frame, parameter area or segment); returns its size.
#include <stddef.h>
#include <intrin.h>

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };

struct tagSYMBOL;
struct tagFUNC;
struct tagMOD;
struct tagCALLGRAPHNODE;
class MTDependencyGraph { public: char field_0[8]; bool field_8; };

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    int offset;              // 0x18
    int size;                // 0x1c
    unsigned flags;          // 0x20
    char field_24[4];
    unsigned hash;           // 0x28
    char field_2c[8];
    unsigned char kind;      // 0x34
    char field_35[6];
    unsigned attributes;     // 0x3b
    unsigned char storage;   // 0x3f
    unsigned char field_40;  // 0x40: alignment in bits 4-7
    char field_41[0x17];
    void *info;              // 0x58
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *symbol;       // 0x00
    char field_4[0x64];
    tagSYMBOL *pad;          // 0x68
    char field_6c[0x78];
    unsigned flags;          // 0xe4
};

struct tagMOD {
    char field_0[0x396];
    unsigned char flags;     // 0x396
};

// The front-end symbol map entry.
struct MapEntry {
    MapEntry *next;          // 0x00
    tagSYMBOL *sym;          // 0x04
    void *beSym;             // 0x08
    unsigned char field_c;   // 0x0c: bit 1 isBottomUpSafe
    char field_d[3];
};

struct FESYMMAP {
    MapEntry *buckets[0x400];
};

// The thread block at offset 8 (fields here are relative to it).
struct TLS8 {
    char field_0[0x6e4];
    int field_6e4;                        // 0x6e4
    char field_6e8[0x848 - 0x6e8];
    tagMOD *module;                       // 0x848
    int field_84c;
    FESYMMAP symbols;                     // 0x850
    char field_1850[0xdcc8 - 0x1850];
    tagFUNC *func;                        // 0xdcc8
    char field_dccc[0xdcf8 - 0xdccc];
    int field_dd00;                       // 0xdcf8
    char field_dcfc[0xdd1c - 0xdcfc];
    tagSYMBOL *field_dd24;                 // 0xdd1c
};
extern __declspec(thread) char tls_0[];
extern __declspec(thread) TLS8 tls_8;
extern int tls_index;

static __forceinline TLS8 *State()
{
    TLS8 *state = (TLS8 *)(tls_0 + 8);
    __assume(state != 0);
    return state;
}

struct AllotTls {
    char gap_dd14[0xdd14];
    long temp_base;                       // 0xdd14
    long allocParams;                     // 0xdd18
    char gap_11698[0x11698 - 0xdd1c];
    long default_align;                   // 0x11698
};
static __forceinline AllotTls *Allot() { return (AllotTls *)tls_0; }

extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;

// Not declared noreturn: after a failed assert the original goes on with the test of storage
// class 5, which the calls of AddFlagged behind the asserts give.
extern void __fastcall assert(const unsigned short *, int);
extern void __declspec(noreturn) __cdecl fatal(int code, ...);

void __fastcall GSMakeArrayPad(tagFUNC *);
void __fastcall MscAddToSegment(tagSYMBOL *);

// ---------------------------------------------------------------------------
// allotemp / align_base, inlined by the original.
static __forceinline long align_base(long size, long mode, long align)
{
    if (mode == 2) {
        if (align > 1)
            return (size + 1) & ~1;
    } else if (mode == 1) {
        return size;
    }
    return (size + align - 1) & ~(align - 1);
}

static __forceinline long allotemp(long size, long align)
{
    long a = align;
    long aligned = size;
    if (!a)
        a = Allot()->default_align;
    else
        aligned = (size - 1 + a) & ~(a - 1);
    long result = align_base(Allot()->temp_base, aligned, a);
    long end = result + aligned;
    Allot()->temp_base = end;
    if (end > 0x7a120000)
        fatal(0x7e, L"2G");
    return result;
}

// ---------------------------------------------------------------------------
// GSMakeArrayPadIfNeeded / GSBufferCandidate, inlined by the original.
struct FunctionInfo {
    int field_0;
    tagSYMBOL *symbol;                    // 0x04
    char field_8[0x82];
    unsigned char bottomUp;               // 0x8a: bit 3 says that the function never returns

    bool CanReadRealValue();
    __forceinline bool IsNoReturn() const { return (bottomUp >> 3) & 1; }
    bool get_ipIsNoReturn();
};

// The accessors return a copy that is known not to be 0, which keeps the original's separate loads.
static __forceinline tagSYMBOL *SymbolOf(tagFUNC *func)
{
    tagSYMBOL *sym = func->symbol;
    __assume(sym != 0);
    return sym;
}
static __forceinline tagFUNC *CurrentFunc(TLS8 *state)
{
    tagFUNC *func = state->func;
    __assume(func != 0);
    return func;
}
static __forceinline unsigned KindOf(tagSYMBOL *sym)
{
    unsigned kind = sym->kind;
    __assume(kind < 0x100);
    return kind;
}
static __forceinline unsigned HasFlag(tagSYMBOL *sym, unsigned flag)
{
    unsigned bit = sym->flags & flag;
    __assume(bit == 0 || bit == flag);
    return bit;
}
static __forceinline unsigned HasInfo(tagSYMBOL *sym)
{
    unsigned bit = (sym->attributes >> 15) & 1;
    __assume(bit <= 1);
    return bit;
}

static __forceinline int GSBufferCandidate(tagFUNC *func, tagSYMBOL *sym)
{
    if ((func->symbol->flags & 0x10000000) || !(sym->flags & 0x4000000))
        return 0;
    return (func->flags & 8) || sym->size > 4;
}

static __forceinline void GSMakeArrayPadIfNeeded(tagSYMBOL *sym, unsigned kind)
{
    TLS8 *state = State();
    if (kind != 1 || !(state->module->flags & 1))
        return;
    tagFUNC *func = state->func;
    if (func->pad)
        return;
    tagFUNC *current = State()->func;
    if (!(current->flags & 0x80000)) {
        if (SymbolOf(current)->flags & 0x80)
            return;
        if (KindOf(SymbolOf(func)) == 4 && HasInfo(SymbolOf(func))
            && ((FunctionInfo *)SymbolOf(func)->info)->get_ipIsNoReturn())
            return;
    }
    if (!(tls_8.func->symbol->flags & 0x400) && GSBufferCandidate(func, sym))
        GSMakeArrayPad(func);
}

// ---------------------------------------------------------------------------
static __forceinline MapEntry *Lookup(TLS8 *state, tagSYMBOL *sym)
{
    MapEntry *entry = state->symbols.buckets[sym->hash & 0x3ff];
    if (!entry)
        return 0;
    do {
        if (entry->sym == sym)
            break;
        entry = entry->next;
    } while (entry);
    return entry;
}

static __forceinline bool IsThreaded(MTDependencyGraph *graph)
{
    bool threaded = graph->field_8;
    __assume(graph != 0);
    return threaded;
}

static __forceinline int IsSafe(MapEntry *entry)
{
    return entry ? (entry->field_c >> 1) & 1 : 0;
}

__forceinline bool FunctionInfo::CanReadRealValue()
{
    TLS8 *state = (TLS8 *)(tls_0 + 8);
    if (!CGnodes.value || State()->field_dd00)
        return false;
    tagSYMBOL *sym = symbol;
    if (!state || !state->field_6e4 || (IsThreaded(g_MTDependencyGraph.value) && (State()->field_dd24->flags & 0x400000)))
        return true;
    MapEntry *entry = Lookup(state, sym);
    return IsSafe(entry) ? true : false;
}

__forceinline bool FunctionInfo::get_ipIsNoReturn()
{
    return CanReadRealValue() ? IsNoReturn() : false;
}

static __forceinline int AlignPad(int size, int align)
{
    int r = size % align;
    return r == 0 ? 0 : align - r;
}

// The barriers make the flags be read from memory each time, as the original does.
static __forceinline void SetHasHome(tagSYMBOL *sym)
{
    _ReadWriteBarrier();
    sym->flags |= 0x800;
}

static __forceinline void AddFlagged(tagSYMBOL *sym)
{
    if (sym->flags & 0x20)
        MscAddToSegment(sym);
}

long __fastcall datalloc(tagSYMBOL *sym)
{
    if (KindOf(sym) != 1 || (sym->flags & 0x800))
        return 0;
    unsigned kind = KindOf(sym);
    _ReadWriteBarrier();
    unsigned char storage = sym->storage;
    int size = sym->size;
    switch ((storage >> 1) & 7) {
    case 1:
        GSMakeArrayPadIfNeeded(sym, kind);
        sym->offset = allotemp(size, 1 << (sym->field_40 >> 4));
        break;
    case 2:
    case 4: {
        unsigned attributes = sym->attributes;
        switch ((attributes >> 5) & 0xf) {
        case 1:
        case 4:
            MscAddToSegment(sym);
            break;
        case 2:
            break;
        case 3:
            if (sym->flags & 0x200) {
                sym->attributes = (attributes & 0xfffffe3f) | 0x20;
                MscAddToSegment(sym);
            } else {
                sym->storage = (storage & 0xf5) | 4;
            }
            break;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\mdmisc.c", 0x20e);
            AddFlagged(sym);
            break;
        }
        break;
    }
    case 3:
        if (Allot()->allocParams == 8 && (tls_8.field_dd24->flags & 2))
            Allot()->allocParams = 0xc;
        size = sym->size;
        {
            int over = size % 8;
            sym->offset = Allot()->allocParams;
            size += over ? 8 - over : 0;
        }
        Allot()->allocParams += size;
        break;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\mdmisc.c", 0x22c);
        // Falls through, as the original does.
    case 5:
        AddFlagged(sym);
        break;
    case 6:
        switch ((sym->attributes >> 5) & 0xf) {
        case 1:
        case 4:
            MscAddToSegment(sym);
            break;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\mdmisc.c", 0x1eb);
            AddFlagged(sym);
            break;
        }
        break;
    case 7:
        MscAddToSegment(sym);
        break;
    }
    SetHasHome(sym);
    return size;
}
