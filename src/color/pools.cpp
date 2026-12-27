// Free lists of the old allocator's small objects.
#include "color.h"
#include "context.h"

// @ 0x101b74f0 exact
tagDEFLIST *__fastcall ColGetNewDefList()
{
    tagDEFLIST *p = tlsContext.freeDefLists;
    if (!p)
        return (tagDEFLIST *)getmem(8, 8);
    tlsContext.freeDefLists = p->next;
    return p;
}

// @ 0x101b8fa0 exact
tagGLOBLIST *__fastcall GetGlobListNode()
{
    tagGLOBLIST *p = tlsContext.freeGlobLists;
    if (!p)
        return (tagGLOBLIST *)getmem(8, 8);
    tlsContext.freeGlobLists = p->next;
    return p;
}

// @ 0x101b74c0 exact
tagCOBLOCKLIST *__fastcall ColGetNewBlockList()
{
    tagCOBLOCKLIST *p = tlsContext.freeBlockLists;
    if (!p)
        return (tagCOBLOCKLIST *)getmem(8, 20);
    tlsContext.freeBlockLists = p->next;
    return p;
}

// @ 0x101b8fd0 exact
tagCOMPONENT *__fastcall GetNewComponent()
{
    tagCOMPONENT *p = tlsContext.components;
    if (!p)
        return (tagCOMPONENT *)getmem(8, 12);
    tlsContext.components = p->next;
    p->field_4 = 0;
    return p;
}

// @ 0x101bae50 exact
tagSYM *__fastcall RemoveFromList(tagSYM *sym, tagSYM *list)
{
    tagSYM *prev = sym->prevList;
    if (!prev) {
        if (list == sym) {
            list = sym->nextList;
            if (list)
                list->prevList = 0;
        }
    } else {
        prev->nextList = sym->nextList;
        if (sym->nextList)
            sym->nextList->prevList = sym->prevList;
    }
    return list;
}

// @ 0x101b7430 exact
void __fastcall ColFreeDefLists(tagDEFLIST *list)
{
    tagDEFLIST *last = list;
    tagDEFLIST *p = last->next;
    while (p) {
        last = last->next;
        p = last->next;
    }
    last->next = tlsContext.freeDefLists;
    tlsContext.freeDefLists = list;
}

// @ 0x101b8f70 exact
void __fastcall FreeGlobList(tagGLOBLIST *list)
{
    tagGLOBLIST *last = list;
    tagGLOBLIST *p = last->next;
    while (p) {
        last = last->next;
        p = last->next;
    }
    last->next = tlsContext.freeGlobLists;
    tlsContext.freeGlobLists = list;
}
