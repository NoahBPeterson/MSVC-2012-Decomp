// Unwind metadata (unwindmd.obj).
#include "unwind.h"
#include "context.h"

// @ 0x10254490 exact
tagWRAPRGN *__fastcall UWFindEmittedParent(tagWRAPRGN *r)
{
    r = r->parent;
    while (r) {
        if (!(r->flags & 8))
            return r;
        r = r->parent;
    }
    return 0;
}

// @ 0x10254500 exact
int __fastcall UWGetTupleOffset(Tuple *t)
{
    tagFUNCLOC *loc = UWGetFuncLoc(t);
    return loc->field_4 - *(unsigned char *)&t->field_24;
}

// @ 0x10254220 exact
template <class T> T *__fastcall MscRevList(T *list)
{
    if (!list)
        return 0;
    T *prev = 0;
    do {
        T *next = list->next;
        list->next = prev;
        prev = list;
        list = next;
    } while (list);
    return prev;
}
template tagUWLIST *__fastcall MscRevList<tagUWLIST>(tagUWLIST *);

// @ 0x102544e0 exact
int __fastcall UWGetSegNum(tagSEGDSCR *s)
{
    return s - tlsContext.tls_119f8;
}

// @ 0x102544b0 exact
Tuple *__fastcall UWGetNextEpilogStart(Tuple *t, Tuple *end)
{
    Tuple *r = t;
    while (r) {
        if (r->kind == 0x16 && r->opcode == 0x597)
            return r;
        if (r == end)
            r = 0;
        else
            r = r->next;
    }
    return r;
}
