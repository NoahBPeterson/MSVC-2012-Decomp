// p2symtab.obj: the symbol table's name lookup by string.
// build: /Oi

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

// The four bytes of flags at 0x3b, read field by field.
struct SymbolFlags3b {
    unsigned : 5;
    unsigned symclass : 4;      // bits 5-8
    unsigned : 23;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;            // 0x00
    char *name;                 // 0x04
    char field_8[4];            // 0x08
    tagSYMBOL *field_c;         // 0x0c
    char field_10[0x10];        // 0x10
    unsigned flags;             // 0x20
    char field_24[4];           // 0x24
    unsigned long hash;         // 0x28
    char field_2c[8];           // 0x2c
    unsigned char field_34;     // 0x34
    unsigned char field_35;     // 0x35
    unsigned char flags36;      // 0x36
    char field_37[4];           // 0x37
    union {
        unsigned flags_3b;      // 0x3b
        SymbolFlags3b flags3b;
    };
    char field_3f[4];           // 0x3f
    unsigned long field_43;     // 0x43
};
#pragma pack(pop)

struct tagSYMTAB {
    tagSYMBOL *buckets[0x400];
};

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };
enum PutSymFlags { PUT_DEFAULT = 0 };

extern tagSYMTAB Symtab0;
extern tagSYMBOL *g_103ea220[0x80];
extern const unsigned short g_10018870[];

unsigned long __fastcall ModHashName(const char *name);
char *__fastcall pstrdup(const char *text, tagMEMPOOL pool);
tagSYMBOL *__fastcall newnametabwithname(char *name, tagSYMTAB *table, unsigned kind,
                                         long size, unsigned short type, tagMEMPOOL pool,
                                         int storage, unsigned long flags,
                                         unsigned char alignment, int insert, int);
tagSYMBOL *putsym(tagSYMTAB *table, tagSYMBOL *sym, PutSymFlags flags);
int __fastcall to_be_emitted(tagSYMBOL *sym, int secondary);
__declspec(noreturn) void assert(const unsigned short *expr, int line);
extern "C" int __cdecl strcmp(const char *, const char *);

static __forceinline unsigned SymClass(tagSYMBOL *sym)
{
    unsigned symclass = sym->flags3b.symclass;
    __assume(sym != 0);
    return symclass;
}

// @ 0x1019cce0 forced 0,1,2,3,4,5,6,7,8,9,10,17,18,16,11,13,15,21,19,12/20,14; frame align on; counts entry=1000 bi@9.0=0:0:0 fill; speed off
tagSYMBOL *__fastcall libname(char *name, unsigned kind, long size, int flag)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    unsigned hash = ModHashName(name) & 0x7f;
    unsigned bucket = hash;
    while (g_103ea220[bucket]) {
        if (strcmp(g_103ea220[bucket]->name, name) == 0) {
            tagSYMBOL *found = g_103ea220[bucket];
            if (flag)
                to_be_emitted(found, (found->flags36 >> 5) & 1);
            lock->Release();
            return found;
        }
        bucket = (bucket + 1) & 0x7f;
        if (bucket == hash)
            assert(g_10018870, 0x172a);
    }
    tagSYMBOL *sym = newnametabwithname(pstrdup(name, (tagMEMPOOL)4), &Symtab0, kind, size, 2,
                                        (tagMEMPOOL)4, 2, 0, 0, 0, 1);
    sym->field_35 = 0x59;
    if (SymClass(sym) != 2)
        sym->flags |= 0x2000;
    sym = putsym(&Symtab0, sym, PUT_DEFAULT);
    g_103ea220[bucket] = sym;
    if (flag)
        to_be_emitted(sym, (sym->flags36 >> 5) & 1);
    lock->Release();
    return sym;
}

// ---------------------------------------------------------------------------
// sdsu.obj: removing a definition whose result nothing reads.
#include "tuple.h"

// A symbol as the SDSU code reads it.
struct tagSYM {
    char field_0[8];            // 0x00
    unsigned char field_8;      // 0x08
    char field_9[3];
    tagSYM *field_c;            // 0x0c
    char field_10[8];           // 0x10
    Tuple *definition;         // 0x18
    char field_1c[4];
    unsigned long field_20;    // 0x20
    unsigned long field_24;    // 0x24
    unsigned long field_28;    // 0x28
};

extern TupleType g_103f336c;

int __fastcall SduCheckSafeToRemove(Tuple *a, Tuple *b);
Tuple *__fastcall SduRemoveNoEffect(Tuple *t, int flag);
int __fastcall remove_tmpreg(Tuple *t, Tuple *d);

// Returning the mask by value keeps the full-width `and eax, 6` (docs/codegen.md).
static __forceinline unsigned RegOrMemMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The public name of this helper has a second argument the original call sites leave out.
#pragma warning(disable: 4483)
extern "C" void __fastcall __identifier("?Remove@Tuple@@SIXPAV1@H@Z")(Tuple *t);

__forceinline void Remove(Tuple *t)
{
    __identifier("?Remove@Tuple@@SIXPAV1@H@Z")(t);
}

// ---------------------------------------------------------------------------
// gz.obj: emitting the symbols of the run-time checks.
#include <string.h>

struct tagFUNC {
    char field_0[0x18];
    tagSYMTAB *symbols;         // 0x18
};

struct initil {
    int kind;                  // 0x00
    initil *subrecord;         // 0x04
    initil *next;              // 0x08
    char field_c[4];
    unsigned long field_10;    // 0x10
};

enum INIT_TYPE { INIT_ZERO = 0 };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct SymbolEmission {
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

extern tagSYMTAB Symtab0;
extern char g_100163a4[];
extern __declspec(thread) char tls_0[];
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char *dst, unsigned size, const char *src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char *dst, unsigned size, const char *src);

char *__fastcall getmem(unsigned pool, unsigned size);
unsigned long __fastcall newkey();
tagSYMBOL *__fastcall libentry(const char *name, int type, unsigned long flags);
initil *__fastcall new_init(INIT_TYPE type);
initil **__fastcall InitCreateSymbolicSubrec(initil **pp, tagSYMBOL *sym, long off, char size, INIT_TYPE type);
initil *__fastcall put_init(initil *init, tagSYMBOL *sym);
void __fastcall SsrSegmap(tagSYMBOL *sym, int seg);
static __forceinline tagSYMBOL *putsym(tagSYMTAB *table, tagSYMBOL *sym) { return putsym(table, sym, PUT_DEFAULT); }

tagSYMBOL *__fastcall newcomdat(char *name, char *className, unsigned long key, int, int, tagSYMBOL *sym, int);

// @ 0x1018dec0 forced 0,1,2,3,4,5,6/7; frame align on; counts entry=1000 fill; speed off; conv ?newcomdat@@YIPAUtagSYMBOL@@PAD0KHHPAU1@H@Z dead=6; conv ?newcomdat@@YIPAUtagSYMBOL@@PAD0KHHPAU1@H@Z align
void __fastcall RtcEmitSymb(const char *name, char *className, tagSYMBOL *sym)
{
    tagSYMTAB *table;
    if (SymbolEmission::DeferSymbolEmission.value)
        table = &Symtab0;
    else
        table = (*(tagFUNC **)(tls_0 + 0xdcd0))->symbols;
    unsigned size = *(unsigned short *)(tls_0 + 0xdca0) & 0xfff;
    unsigned len = strlen(name) + strlen(className) + 1;
    char *buf = getmem(4, len);
    strcpy_s(buf, len, name);
    strcat_s(buf, len, className);
    tagSYMBOL *comdat = newcomdat(className, g_100163a4, newkey(), 4, 2, sym, 0);
    tagSYMBOL *entry = libentry(name, 0, 0);
    initil *init = new_init(INIT_ZERO);
    tagSYMBOL *nametab = newnametabwithname(buf, table, 3, size, 2,
        SymbolEmission::DeferSymbolEmission.value ? (tagMEMPOOL)4 : MEMPOOL_ZERO, 4, 0xa0, 0, 0, 1);
    comdat->field_43 = size;
    nametab->field_c = comdat;
    init->field_10 = nametab->hash;
    SsrSegmap(nametab, 0);
    InitCreateSymbolicSubrec(&init->subrecord, entry, 0, size, (INIT_TYPE)2);
    put_init(init, nametab);
    to_be_emitted(nametab, (nametab->flags36 >> 5) & 1);
    putsym(table, nametab);
    putsym(&Symtab0, comdat);
}
