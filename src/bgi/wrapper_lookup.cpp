// build: /EHs-c-
#include "fesymbol.h"
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};
struct _tag_StringHashTable;
extern _tag_StringHashTable g_103e7994;
void *StringHashGet(_tag_StringHashTable *, const char *);
void StringHashPut(_tag_StringHashTable *, const char *, void *);
#pragma pack(push, 1)
#pragma pack(pop)
enum tagMEMPOOL { SymbolPool = 4 };
enum tagSSR_TYPE { WrapperType = 4 };
char *pstrdup(const char *, tagMEMPOOL);
tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
tagSYMBOL *symadd(tagSYMBOL *, int);
int to_be_emitted(tagSYMBOL *, int);

// @ 0x101c6c50 forced frame align on; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
tagSYMBOL *GetWrapper(const char *name)
{
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    tagSYMBOL *sym = (tagSYMBOL *)StringHashGet(&g_103e7994, name);
    if (!sym) {
        char *copy = pstrdup(name, SymbolPool);
        sym = newsym(WrapperType, SymbolPool);
        SSSetKey(sym, newkey());
        sym->flags3b = (sym->flags3b & 0xfffffe87) | 0x87;
        sym->name = copy;
        sym = symadd(sym, 0);
        to_be_emitted(sym, (sym->flags36 >> 5) & 1);
        StringHashPut(&g_103e7994, copy, sym);
    }
    return sym;
}
