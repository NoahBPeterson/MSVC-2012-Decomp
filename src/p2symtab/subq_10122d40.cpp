#include "context.h"
#include "fesymbol.h"
#include "symbol.h"

#pragma pack(push, 1)
struct tagSYMBOL;
struct tagSYMTAB;
struct initil {
    int kind;
    initil *next;
    union { unsigned format; unsigned long key; initil *link; };
    union {
        struct { unsigned short size; union { char bytes[1]; char *data; short word; int number; int pair[2]; }; };
        struct { int field_c; unsigned long owner; tagSYMBOL *symbol; unsigned flags; };
    };
};
#pragma pack(pop)

struct tagSYMTAB { tagSYMBOL *buckets[0x400]; };
enum tagMEMPOOL { POOL_0 = 0 };
enum tagSSR_TYPE { SSR_X = 1 };

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
template <class T> class InterlockedCounter { public: volatile T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern InterlockedCounter<unsigned long> Key;
extern InterlockedCounter<unsigned long> L2Key;
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
extern tagSYMTAB Symtab0;
class FESYMMAP {
public:
    char field_0[0x1000];
    int TransferEntry(tagSYMBOL *, unsigned long);
};

int ssr_sizeof(tagSSR_TYPE);
char *getmem(unsigned, unsigned);
enum PutSymFlags { PUTSYM_NONE = 0 };
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
void SsrSegmap(tagSYMBOL *, int);
long datalloc(tagSYMBOL *);
void SsrAlignParam(tagSYMBOL *);
struct SymbolEmission {
    static void __fastcall MarkAsCompilerGenerated(tagSYMBOL *);
};
extern "C" void *__cdecl memset(void *, int, unsigned);
__declspec(noreturn) void __cdecl fatal(int, ...);

static __forceinline unsigned long NewKey()
{
    unsigned long key;
    if (Key.value == 0 || (key = _InterlockedIncrement((volatile long *)&Key.value)) == 0)
        {
        fatal(0x37);
        __assume(0);
    }
    return key - 1;
}
static __forceinline void SetKey(tagSYMBOL *sym, unsigned long key)
{
    if (sym->key != key) {
        if (sym->key && key && sym != (tagSYMBOL *)&tlsContext.tls_5924) {
            (*(FESYMMAP *)tlsContext.symbolMap).TransferEntry(sym, key);
            if ((sym->flags & 0x480) && sym->init)
                sym->init->owner = key;
            if (!Ltcg.value || key < L2Key.value)
                sym->field_36_4 = 0;
        }
        sym->key = key;
    }
}

// The first released symbol of the temporary pool; the __assume keeps the test apart from the later read.
static __forceinline tagSYMBOL *FirstFree()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->freeSymbols[1];
}

static __forceinline unsigned char Sclass(tagSYMBOL *s) { return (s->field_3f >> 1) & 7; }
static __forceinline void SetSclass(tagSYMBOL *s, char c)
{
    int v = c;
    __assume(v >= -128);
    s->field_3f = ((v & 7) << 1) | (s->field_3f & 0xe1);
}

// Makes a symbol with the given name and type, and enters it into a table when `enter` is set.
// The __assume lines change nothing; they keep the values in variables, in the order the original has them.
// @ 0x10122d40 forced 0,1,2,3,6,7,8,9,10,20,21,23,24,25,26,27,28,29,31,33,38,39,40,41,42,43,4,5,34,35,37,32,30,36,22,44,45/11,12,13,14,15,16,17,18,19; recalcload t548 off; order 2 31 < 21
tagSYMBOL *__fastcall newnametabwithname(char *name, tagSYMTAB *tab, unsigned int basetype, long size,
    unsigned short sclass, enum tagMEMPOOL pool, int segclass, unsigned long flags, unsigned char align,
    int enter, int generated)
{
    int bytes = ssr_sizeof(SSR_X);
    int temporary = pool == 4 || pool == 5;
    tagSYMBOL *s;
    if (pool == 4 && FirstFree()) {
        s = tlsContext.freeSymbols[1];
        tlsContext.freeSymbols[1] = s->link;
        memset(s, 0, bytes);
    } else
        s = (tagSYMBOL *)getmem(pool, bytes);
    int base = (char)basetype;
    __assume(s != 0);
    CContext *state = &tlsContext;
    s->storage = 1;
    s->mod = state->module;
    s->name = name;
    SetSclass(s, (char)sclass);
    int seg = (char)segclass;
    __assume(seg >= -128);
    unsigned rest = s->field_3b & 0xfffffe00;
    __assume(rest != 1);
    s->field_36_5 = temporary;
    s->field_35 = 0x26;
    s->size = size;
    s->field_3b = (seg & 0xf) << 5 | (base & 0x1f) | rest;
    s->flags = flags | 0x2000;
    SetKey(s, NewKey());
    *(unsigned short *)((char *)s + 0x5d) = 1;
    if (generated)
        SymbolEmission::MarkAsCompilerGenerated(s);
    if (align == 0) {
        if (size >= 8)
            size = 8;
        unsigned left = size;
        int log = 0;
        while (left >>= 1)
            log++;
        s->align_40 = log;
    } else {
        s->aligned = 1;
        s->align_40 = align - 1;
    }
    if (sclass == 3)
        SsrAlignParam(s);
    else {
        SsrSegmap(s, 0);
        if (!(s->flags & 0x480) && s->storage == 1 && (Sclass(s) == 1 || Sclass(s) == 3))
            datalloc(s);
    }
    if (tab != &Symtab0 && sclass != 3) {
        tagSYM *node = (tagSYM *)getmem(0, 8);
        node->symbol = s;
        (tagSYM *&)node->type = state->tls_108c0;      // the link is the first word of the node
        state->tls_108c0 = node;
    }
    if (enter)
        s = putsym(tab, s, PUTSYM_NONE);
    return s;
}
