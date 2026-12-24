// build: /O2
// ModPutL2Ssr: gives a symbol its key in the L2 symbol table, unless the table has the symbol already.
#include <string.h>
#pragma intrinsic(memset)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYMBOL;
struct tagMOD;

struct initil {
    int field_0[4];
    unsigned long owner;                // 0x10
};

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *nextL2;                  // 0x00
    char *name;                         // 0x04
    tagMOD *module;                     // 0x08
    int field_c[5];
    unsigned flags;                     // 0x20
    int field_24;
    unsigned long key;                  // 0x28
    int field_2c[2];
    unsigned char kind;                 // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                       // 0x37
    unsigned typeKind : 5;              // 0x3b
    unsigned scope : 4;
    unsigned : 23;
    char field_3f[0x4b - 0x3f];
    unsigned char storageClass;         // 0x4b
    signed char segment;                // 0x4c
    char field_4d[5];
    unsigned field_52;                  // 0x52
    char field_56[0x70 - 0x56];
};
#pragma pack(pop)

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
struct tagHASHBUCKET {
    tagHASHBUCKET *next;
    unsigned long hash;
    tagSYMBOL *symbol;
};
struct tagL2SYMTAB { tagSYMBOL *buckets[0x4000]; };
struct tagL2NAMESYMTAB { tagHASHBUCKET *buckets[0x33d91]; };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
template<class T> class InterlockedCounter { public: volatile T value; };

extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern InterlockedCounter<unsigned long> L2Key;
extern InterlockedCounter<unsigned long> Key;
extern tagL2SYMTAB L2Symtab;
extern tagL2NAMESYMTAB L2NameSymtab;
extern tagSYMBOL *GlobTypedefList;
extern tagMOD *g_103e81b4;
extern tagSYMLIST *g_103e81ac;
extern tagSYMLIST *g_103e81a8;

extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedDecrement)

static __forceinline unsigned BucketOf(unsigned long key)
{
    unsigned bucket = key & 0x3ff;
    __assume(bucket < 0x400);
    return bucket;
}

// The front end's map from keys to symbols.
class FESYMMAP {
public:
    struct MapEntry {
        MapEntry *next;
        tagSYMBOL *symbol;
    };
    MapEntry *buckets[0x400];
    __forceinline MapEntry *GetEntry(tagSYMBOL *sym, unsigned long own, bool remove);
    __forceinline void TransferEntry(tagSYMBOL *sym, unsigned long own, unsigned long key);
};

// The thread's state from offset 8 on.
struct ThreadState {
    char field_0[0x444];
    tagHASHBUCKET *freeBuckets;         // 0x444
};

extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) FESYMMAP tls_858;
extern __declspec(thread) tagSYMBOL tls_5924;

__declspec(noreturn) void assert(const unsigned short *, int);
tagSYMBOL *ModFindL2Ssr(tagSYMBOL *sym, unsigned long hash, int flags);
char *getmem(unsigned pool, unsigned size);
char *pstrdup(const char *s, unsigned pool);

// Fields read through accessors with an assertion: the original reads them again at each use.
static __forceinline int KindOf(tagSYMBOL *sym) { int kind = sym->kind; __assume(sym != 0); return kind; }
static __forceinline unsigned ScopeOf(tagSYMBOL *sym) { unsigned scope = sym->scope; __assume(sym != 0); return scope; }

static __forceinline unsigned long ModHashName(const char *name)
{
    unsigned long hash = 0;
    if (!name)
        return hash;
    char first = *name;
    while (*name) {
        hash = (hash << 9) ^ ((hash >> 14) & 0x3fe00) ^ (unsigned long)*name;
        name++;
    }
    if (hash == 0)
        return first;
    return hash;
}

static __forceinline int ModDontMergeSymbol(tagSYMBOL *s)
{
    if (!s->name)
        return 1;
    switch (KindOf(s)) {
    case 1:
        if (ScopeOf(s) == 4)
            return 1;
        if ((s->flags & 0x200000) && (s->flags & 0x1000000))
            return 1;
        break;
    case 3:
        return 1;
    case 4:
        if (ScopeOf(s) == 3)
            return 1;
        break;
    case 9:
        switch (s->segment) {
        case 0: case 9: case 14: case 16: case 18: case 19: case 20:
        case 26: case 27: case 32:
            return 1;
        }
        if (((s->field_52 & 0xa00) && s->segment == 4) || s->storageClass == 7)
            return 1;
    }
    return 0;
}

template<class T> static __forceinline T *MscListNew(int pool, T **freeList)
{
    T *node;
    if (freeList && *freeList) {
        node = *freeList;
        *freeList = node->next;
        memset(node, 0, sizeof(T));
    } else {
        node = (T *)getmem(pool, sizeof(T));
    }
    return node;
}

static __forceinline void ModAddSsrInNameSymtab(tagSYMBOL *sym, unsigned long hash)
{
    if (ModDontMergeSymbol(sym))
        return;
    ThreadState *state = &tls_8;
    __assume(state != 0);
    tagHASHBUCKET *entry = MscListNew(4, &state->freeBuckets);
    entry->hash = hash;
    unsigned bucket = (hash ^ (hash >> 16)) % 0x33d91;
    entry->symbol = sym;
    entry->next = L2NameSymtab.buckets[bucket];
    L2NameSymtab.buckets[bucket] = entry;
}

static __forceinline void ModAddToSsrList(tagSYMBOL *sym)
{
    if (sym->module == g_103e81b4 && (sym->kind == 4 || sym->kind == 1)) {
        tagSYMLIST *entry = MscListNew(0x11, &g_103e81ac);
        entry->symbol = sym;
        entry->next = g_103e81a8;
        g_103e81a8 = entry;
    }
}

// The entry of a symbol, taken out of its bucket when `remove` says so.
__forceinline FESYMMAP::MapEntry *FESYMMAP::GetEntry(tagSYMBOL *sym, unsigned long own, bool remove)
{
    MapEntry **bucket = &buckets[BucketOf(own)];
    MapEntry *entry = *bucket;
    MapEntry *previous = 0;
    while (entry) {
        if (entry->symbol == sym)
            break;
        previous = entry;
        entry = entry->next;
    }
    if (entry && remove) {
        MapEntry *next = entry->next;
        MapEntry **link;
        if (previous) {
            link = &previous->next;
            _ReadWriteBarrier();
        } else {
            link = bucket;
        }
        *link = next;
    }
    return entry;
}

__forceinline void FESYMMAP::TransferEntry(tagSYMBOL *sym, unsigned long own, unsigned long key)
{
    unsigned from = BucketOf(own);
    unsigned to = BucketOf(key);
    bool moves;
    if (from == to)
        moves = false;
    else
{
        _ReadWriteBarrier();             // keeps the branch: without it c2 makes a setne of the two values
        moves = true;
    }
    MapEntry *entry = GetEntry(sym, own, moves);
    if (entry && moves) {
        entry->next = buckets[to];
        buckets[to] = entry;
    }
}

static __forceinline void SetKey(tagSYMBOL *sym, unsigned long key)
{
    unsigned long own = sym->key;
    if (own != key) {
        if (own && key && sym != &tls_5924) {
            tls_858.TransferEntry(sym, own, key);
            if ((sym->flags & 0x480) && sym->init)
                sym->init->owner = key;
            if (!Ltcg.value || key < L2Key.value)
                sym->field_36 &= ~0x10;
        }
        sym->key = key;
    }
}

// @ 0x10120c40 open 77% layout: with `counts entry=1000 fill; reg _sym$1 edi; reg t726 ecx; prio _next$1 first; reg _next$1 eax; reg _moves$1 al; cse L18#5 off` all but 17 of 273 instructions agree, block order left out (with `link` written as `link = bucket; if (previous) link = &previous->next;`, which is a point lower in the plain build); left: the switch over the kind tests 9 first (its own counts: switch@L... of ModDontMergeSymbol, line not found), `link` in ebx without a store, a copied return, and the block order with the cold piece
tagSYMBOL *ModPutL2Ssr(tagSYMBOL *sym)
{
    unsigned long hash = ModHashName(sym->name);
    tagSYMBOL *found = ModFindL2Ssr(sym, hash, 1);
    if (found)
        return found;
    if (KindOf(sym) == 0xb || KindOf(sym) == 8)
        sym->name = pstrdup(sym->name, 4);
    ModAddSsrInNameSymtab(sym, hash);
    if (sym->kind == 0xb) {
        sym->nextL2 = GlobTypedefList;
        GlobTypedefList = sym;
        sym->module = tls_850;
        return sym;
    }
    unsigned long key = _InterlockedDecrement((volatile long *)&L2Key.value);
    if (key <= Key.value)
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\mod.c", 0x204);
    SetKey(sym, key);
    unsigned bucket = (key ^ (key >> 16)) & 0x3fff;
    sym->nextL2 = L2Symtab.buckets[bucket];
    L2Symtab.buckets[bucket] = sym;
    if (tls_850 == g_103e81b4)
        ModAddToSsrList(sym);
    return sym;
}
