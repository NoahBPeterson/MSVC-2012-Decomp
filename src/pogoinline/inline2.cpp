// PGO inlining analysis (continued).
#include "fleet/pogoinline_s056.h"
#include "module.h"
#include <string.h>
#pragma intrinsic(memset)

// @ 0x10210ee0 exact
tagBLOCK *__fastcall PogoInlinePickFromWorklist(tagBLOCKLIST **list)
{
    tagBLOCKLIST *node = *list;
    if (node == 0)
        return 0;
    tagBLOCK *result = node->block;
    *list = node->next;
    node->next = g_103fa220.value;
    g_103fa220.value = node;
    return result;
}

// @ 0x1020f6e0 forced frame align pad
template <class T> T *__fastcall MscListNew(int size, T **freeList)
{
    T *p = 0;
    if (freeList && (p = *freeList) != 0) {
        *freeList = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (T *)getmem(0x14, 0xc);
    }
    return p;
}

template tagBLOCKLIST *__fastcall MscListNew<tagBLOCKLIST>(int, tagBLOCKLIST **);

// @ 0x10211400 exact
void __fastcall PogoInlinePtInlTest(tagSYMBOL *sym)
{
    void *db = sym->module->database;
    // The DLL's PogoDbLookupId takes the symbol id first and the database last.
    void *h = PogoDbLookupId((int)sym->name_04, 0xfffff, *(void **)db);
    if (h && !PogoDbReadPartialInlinees(h))
        SSSetEEAlwaysPartialInline(sym, 0);
}
