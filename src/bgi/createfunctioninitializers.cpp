// build: ltcg /Ob1
// Creates the initializer section that holds the addresses of the wrapped functions.
#include "fesymbol.h"
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};
#include <intrin.h>
#include <stdio.h>
enum INIT_TYPE { INIT_0 };
enum PutSymFlags { PUTSYM_0 };
struct tagSYMTAB;
struct initil {
    int field_0;
    initil *next;
    int field_8;
    int field_c;
    int field_10;
};
class SymbolEmission {
public:
    static void AppendToModuleEmitList(tagSYMBOL *, tagMOD *);
};
extern tagSYMTAB Symtab0;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7984;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7978;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7990;
char *getmem(unsigned, unsigned);
tagSYMBOL *CreateInitializerSymbol(char *, tagSYMBOL *, long, unsigned char);
initil *new_init(INIT_TYPE);
initil **InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
initil *put_init(initil *, tagSYMBOL *);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
extern "C" unsigned char _interlockedbittestandset(long volatile *, long);
#pragma intrinsic(_interlockedbittestandset)
__declspec(noinline) unsigned long SSMarkWasUsed(tagSYMBOL *sym)
{
    return !_interlockedbittestandset((long *)&sym->field_36, 0);
}
// @ 0x101c6890 forced frame align pad; reg t182 edx
void CreateFunctionInitializers(_tag_NSYMLIST *list)
{
    if (list->count) {
        int number = _InterlockedIncrement((long *)&g_103e7984.value) - 1;
        char *name = getmem(4, 0x27);
        sprintf_s(name, 0x27, "%s_%u", "__guard_functions", number);
        tagSYMBOL *sym = CreateInitializerSymbol(name, g_103e7978.value, list->count * g_103e7990.value, (unsigned char)g_103e7990.value);
        initil *init = new_init((INIT_TYPE)0);
        init->field_10 = sym->field_28_int;
        initil **at = &init->next;
        for (tagSYMLIST *l = list->head; l; l = l->next)
            at = InitCreateSymbolicSubrec(at, l->sym, 0, 8, (INIT_TYPE)2);
        put_init(init, sym);
        putsym(&Symtab0, sym, (PutSymFlags)0);
        SSMarkWasUsed(sym);
        SymbolEmission::AppendToModuleEmitList(sym, sym->mod);
    }
}
