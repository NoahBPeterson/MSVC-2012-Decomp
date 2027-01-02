// build: ltcg /Ob1 /Oi
#include "managed.h"
#include <string.h>
enum tagMEMPOOL { symbolPool = 4 };
enum PutSymFlags { noFlags = 0 };
struct tagSYMTAB;
extern tagSYMTAB Symtab0;
tagSYMBOL *dupsym(tagSYMBOL *, tagMEMPOOL);
void SsrSegmap(tagSYMBOL *, int);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
int to_be_emitted(tagSYMBOL *);
char *getmem(unsigned, unsigned);

char *pstrconcatdup(const char *left, const char *right, int);

// @ 0x101b24d0 forced 0,1,3,2; frame align pad; conv ?pstrconcatdup@@YIPADPBD0H@Z dead=2
void WvmMdMakeUnmanagedThunkNativeEntry(tagSYMBOL *sym)
{
    if (!sym->nativeEntry) {
        tagSYMBOL *entry = dupsym(sym, symbolPool);
        entry->flags_36 &= ~3;
        entry->index = 0;
        entry->typeFlags = (entry->typeFlags & 0xfffd7e9f) | 0x80;
        SsrSegmap(entry, 0);
        SSSetKey(entry, newkey());
        entry->name = pstrconcatdup("", entry->name + 6, symbolPool);
        sym->nativeEntry = putsym(&Symtab0, entry, noFlags);
        if (sym->flags_36 & 1)
            to_be_emitted(sym->nativeEntry);
    }
}
