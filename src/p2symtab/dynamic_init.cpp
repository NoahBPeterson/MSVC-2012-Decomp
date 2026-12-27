// build: /Oi
#include <string.h>
#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x18];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind, field_35, flags_36;
    unsigned field_37, attributes;
};
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
struct tagMOD {
    tagMOD *next;
    char *name;
    char field_8[0x18];
    tagSYMLIST *initializers;
};
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
long datalloc(tagSYMBOL *);
int to_be_emitted(tagSYMBOL *, int);
char *getmem(unsigned, unsigned);
bool __stdcall ConvertDName(const char *, char *, unsigned);
extern const char *const g_1000165c[], *const g_10001a28[];

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x100f53b0 forced 0,7,8,1,5,2,3,4,6; frame align on
void SsrProcessDynamicInit()
{
    tagMOD *saved = tlsContext.module;
    // Keep the advance separate from initialization and reload the current module.
    tagMOD *module = ModListHead.value;
    tlsContext.module = module;
    while (module) {
        _ReadWriteBarrier();
        ((char *&)tlsContext.moduleName) = tlsContext.module->name;
        _ReadWriteBarrier();
        for (tagSYMLIST *p = tlsContext.module->initializers; p; p = p->next) {
            tagSYMBOL *sym = p->symbol;
            sym->flags &= ~0x4000;
            if (!(sym->flags & 0x80))
                datalloc(sym);
            to_be_emitted(sym, (sym->flags_36 >> 5) & 1);
        }
        module = tlsContext.module->next;
        tlsContext.module = module;
        _ReadWriteBarrier();
    }
    tlsContext.module = saved;
}

// @ 0x100cf590 forced 0,1,2,6,7,8,9,10,11,12,13,14,15,17,18,19,20,22,23,16,3,4,5,21
int is_entrypoint_helper(tagSYMBOL *sym, int mode)
{
    if (sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    char *name;
    if (sym->flags & 0x200000) {
        unsigned length = strlen(sym->name) + 1;
        name = getmem(8, length);
        if (!ConvertDName(sym->name, name, 0x8664))
            name = sym->name;
    } else
        name = sym->name;
    const char *const *names = mode ? g_1000165c : g_10001a28;
    for (int i = 0; names[i]; ++i)
        if (!strcmp(name, names[i]))
            return 1;
    return 0;
}
