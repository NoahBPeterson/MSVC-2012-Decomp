#include "symtab.h"
#include "context.h"

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};

enum tagSSR_TYPE {
    SSR_1 = 1, SSR_2 = 2, SSR_4 = 4, SSR_14 = 14, SSR_16 = 16
};

class ValidateNoWorkerWrite;
extern AccessControlled<tagIMPORT *, ValidateNoWorkerWrite> g_103ea490; // active aliases
extern AccessControlled<tagIMPORT *, ValidateNoWorkerWrite> g_103ea494; // recycled aliases
template<class T> T *MscListNew(int, T **);
void InitFindGlobalReadySymsHelper(tagSYMBOL *);
void sub_1005efc0(void *, tagSYMBOL *);
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));
short shread(tagILMAP *);

// @ 0x10156320 exact
int FESYMMAP::GetIsLocalWpaNoConst(tagSYMBOL *sym)
{
    int result = 0;
    MapEntry *entry = GetEntry(sym, false, false);
    if (entry)
        result = entry->isLocalWpaNoConst;
    return result;
}

// @ 0x10116a20 forced 0,1,2,8,9,5,6,7,3,4
tagSSR_TYPE SsrGetKind(tagSYMBOL *sym)
{
    tagSSR_TYPE kind = (tagSSR_TYPE)sym->field_34;
    if (kind == SSR_4) {
        if (sym->flags_3b & 0x8000)
            return SSR_14;
        if (sym->flags_3b & 0x10000)
            return SSR_16;
    } else if (kind == SSR_1 && (sym->storageFlags & 0x20)) {
        return SSR_2;
    }
    return kind;
}

// @ 0x101acb40 exact
tagSYMBOL *remove_import(tagSYMBOL *alias)
{
    tagIMPORT **link = &g_103ea490.value;
    tagIMPORT *p = *link;
    while (p) {
        tagIMPORT *next = p->next;
        if (p->importsym == alias) {
            *link = next;
            tagSYMBOL *sym = p->sym;
            p->next = g_103ea494.value;
            g_103ea494.value = p;
            return sym;
        }
        // Test the successor before advancing both pointers, as in the linked loop.
        if (!next)
            break;
        link = &p->next;
        p = next;
    }
    return 0;
}

// @ 0x100f4910 exact
void SsrAddToDynamicInit(tagSYMBOL *sym)
{
    tagSYMLIST *item = MscListNew(31, &tlsContext.freeSymLists);
    item->sym = sym;
    item->next = ((tagGLOBALSTATE *)tlsContext.module)->dynamicInit;
    ((tagGLOBALSTATE *)tlsContext.module)->dynamicInit = item;
}

// @ 0x100fd780 exact
void InitFindGlobalReadySyms()
{
    tagGLOBALSTATE *saved = (tagGLOBALSTATE *)tlsContext.module;
    walk_syms_with_context(0, (void *)InitFindGlobalReadySymsHelper, sub_1005efc0);
    tlsContext.module = (tagMOD *)saved;
}

// The record's own fields start after the symbol's 0x68 bytes; the shared tagSYMBOL is larger than that, so it does not derive.
struct Symbol024 {
    char field_0[0x68];
    char data[8];
    short length;
};

// @ 0x10130050 exact
void read_024(tagILMAP *map, tagSYMBOL *sym, int)
{
    Symbol024 *record = (Symbol024 *)sym;
    record->length = shread(map);
    char *out = record->data;
    for (int i = 0; i < record->length; ++i) {
        char byte = *map->cur++;      // the read position: cur at +0 in the shared tagILMAP
        *out++ = byte;
    }
}

// @ 0x1005efc0 exact
void sub_1005efc0(void *fn, tagSYMBOL *sym)
{
    ((void (__fastcall *)(tagSYMBOL *))fn)(sym);
}
