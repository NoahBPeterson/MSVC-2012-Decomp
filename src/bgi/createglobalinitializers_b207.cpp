// Creates the initializer section with the address and the size of every guarded global.
// build: ltcg /Ob1
#define TLS_START 0xd0
#define TLS_STATE tls_d0
#include <intrin.h>
#include <stdio.h>
#include "bgi_checks_b207.h"
enum INIT_TYPE { INIT_0, INIT_1, INIT_2 };
enum PutSymFlags { PUTSYM_0 };
class SymbolEmission {
public:
    static void AppendToModuleEmitList(tagSYMBOL *, tagMOD *);
};
#pragma pack(push, 1)
struct GuardedSymbol { char field_0[0x5d]; unsigned short references; };
#pragma pack(pop)
extern tagSYMTAB Symtab0;
extern AccessControlled<long, ValidateNoWorkerWrite> g_103e7988;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7974;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e798c;
char *getmem(unsigned, unsigned);
tagSYMBOL *CreateInitializerSymbol(char *, tagSYMBOL *, long, unsigned char);
initil *new_init(INIT_TYPE);
initil **InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
initil *put_init(initil *, tagSYMBOL *);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
unsigned short InterlockedSaturatedAdd16(unsigned short volatile *, unsigned short);
extern "C" unsigned char _interlockedbittestandset(long volatile *, long);
#pragma intrinsic(_interlockedbittestandset)
__declspec(noinline) unsigned long SSMarkWasUsed(tagSYMBOL *sym)
{
    return !_interlockedbittestandset((long *)&sym->field_36, 0);
}

// The __assume keeps the address a separate value (`lea` after `inc edx`); without it c2 writes `add` before it.
static __forceinline unsigned short *References(tagSYMBOL *sym) { unsigned short *p = &((GuardedSymbol *)sym)->references; __assume(sym != 0); return p; }
static __forceinline void AddReference(tagSYMBOL *sym) { InterlockedSaturatedAdd16(References(sym), 1); }

// @ 0x101c6950 forced shrinkwrap off; reg t275 edx; reg t291 ecx
void CreateGlobalInitializers(_tag_NSYMLIST *list)
{
    if (!list->count || CheckMode() < 0x8000000 || CheckMode() > 0x18000000)
        return;
    int number = _InterlockedIncrement(&g_103e7988.value) - 1;
    char *name = getmem(4, 0x25);
    sprintf_s(name, 0x25, "%s_%u", "__guard_globals", number);
    tagSYMBOL *sym = CreateInitializerSymbol(name, g_103e7974.value, list->count * g_103e798c.value, (unsigned char)g_103e798c.value);
    initil *init = new_init(INIT_0);
    tagSYMLIST *l = list->head;
    *(int *)((char *)init + 0x10) = sym->field_24[1];
    initil **at = &init->next;
    for (; l; l = l->next) {
        l->sym->flags |= 0x100;
        AddReference(l->sym);
        int size = SSGetBESym(l->sym) ? SSGetBESym(l->sym)->first->size : l->sym->size;
        at = InitCreateSymbolicSubrec(at, l->sym, 0, 8, INIT_2);
        *at = new_init(INIT_1);
        (*at)->count = 1;
        (*at)->field_c = 8;
        (*at)->field_8 = 2;
        (*at)->value = size;
        at = &(*at)->next;
    }
    put_init(init, sym);
    putsym(&Symtab0, sym, PUTSYM_0);
    tagMOD *mod = sym->mod;
    SSMarkWasUsed(sym);
    SymbolEmission::AppendToModuleEmitList(sym, mod);
}
