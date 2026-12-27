// build: /O2
// ModPutL2Ssr: gives a symbol its key in the L2 symbol table, unless the table has the symbol already.
#include <string.h>
#pragma intrinsic(memset)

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
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> GlobTypedefList;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> g_103e81b4;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81ac;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81a8;

extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedDecrement)

// The front end's symbols by key.
class FESYMMAP {
public:
    struct MapEntry {
        MapEntry *next;                 // 0x00
        tagSYMBOL *symbol;              // 0x04
    };
    MapEntry *buckets[0x400];
    // The assertion is a guess: without it the registers differ.
    static __forceinline unsigned Slot(unsigned long key) { unsigned slot = key & 0x3ff; __assume(slot < 0x400); return slot; }
    // The entry of a symbol whose key is `key`, taken out of its bucket when `remove` says so.
    __forceinline MapEntry *GetEntry(tagSYMBOL *symbol, unsigned long key, bool remove)
    {
        MapEntry **bucket = &buckets[Slot(key)];
        MapEntry *last = 0;
        MapEntry *entry;
        for (entry = *bucket; entry; entry = entry->next) {
            if (entry->symbol == symbol) {
                if (remove) {
                    if (!last)
                        *bucket = entry->next;
                    else
                        last->next = entry->next;
                }
                break;
            }
            last = entry;
        }
        return entry;
    }
    // Moves a symbol's entry to the bucket of its new key.
    __forceinline int TransferEntry(tagSYMBOL *symbol, unsigned long old, unsigned long key)
    {
        unsigned from = Slot(old);
        unsigned to = Slot(key);
        bool moves;
        if (from == to)
            moves = false;
        else
            moves = true;
        MapEntry *entry = GetEntry(symbol, old, moves);
        if (entry && moves) {
            entry->next = buckets[to];
            buckets[to] = entry;
        }
        return entry != 0;
    }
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
enum tagMEMPOOL;
char *pstrdup(const char *s, tagMEMPOOL pool);

// Fields read through accessors with an assertion: the original reads them again at each use, and shifts the scope out.
static __forceinline int KindOf(tagSYMBOL *sym) { int kind = sym->kind; __assume(sym != 0); return kind; }
static __forceinline unsigned ScopeOf(tagSYMBOL *sym) { unsigned scope = sym->scope; __assume(sym != 0); return scope; }

// The hash of a name; when that is 0, the name's first character.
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
        hash = first;
    return hash;
}

// As in dont_merge.cpp, with the accessors.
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

// Enters a symbol into the L2 table by name, unless it is never merged with another.
static __forceinline void ModAddSsrInNameSymtab(tagSYMBOL *sym, unsigned long hash)
{
    if (ModDontMergeSymbol(sym))
        return;
    ThreadState *state = &tls_8;
    tagHASHBUCKET *entry = MscListNew(4, &state->freeBuckets);
    entry->hash = hash;
    unsigned bucket = (hash ^ (hash >> 16)) % 0x33d91;
    entry->symbol = sym;
    entry->next = L2NameSymtab.buckets[bucket];
    L2NameSymtab.buckets[bucket] = entry;
}

// Remembers a function or variable of the module being read.
static __forceinline void ModAddToSsrList(tagSYMBOL *sym)
{
    if (sym->module == g_103e81b4.value && (sym->kind == 4 || sym->kind == 1)) {
        tagSYMLIST *entry = MscListNew(0x11, &g_103e81ac.value);
        entry->symbol = sym;
        entry->next = g_103e81a8.value;
        g_103e81a8.value = entry;
    }
}

// Gives a symbol another key, and moves its entry in the front end's map along.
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

// @ 0x10120c40 forced 0,1,2,3,5,6,7,8,9,10,40,17,18,19,20,21,22,23,24,25,26,27,71,29,30,31,32,33,34,35,36,37,38,39,13,14,15,16,41,42,43,44,45,46,47,48,49,11,12,50,64,65,66,53,54,55,51,52,4,72,28/56,57,68,69,70,59,60,61,62,63,58,67; lines docs/forced/10120c40.txt
tagSYMBOL *ModPutL2Ssr(tagSYMBOL *sym)
{
    unsigned long hash = ModHashName(sym->name);
    tagSYMBOL *found = ModFindL2Ssr(sym, hash, 1);
    if (found)
        return found;
    if (KindOf(sym) == 0xb || KindOf(sym) == 8)
        sym->name = pstrdup(sym->name, (tagMEMPOOL)4);
    ModAddSsrInNameSymtab(sym, hash);
    if (sym->kind == 0xb) {
        sym->nextL2 = GlobTypedefList.value;
        GlobTypedefList.value = sym;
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
    if (tls_850 == g_103e81b4.value)
        ModAddToSsrList(sym);
    return sym;
}
