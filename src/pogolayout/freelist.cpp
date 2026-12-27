// Pogo layout's pool of free arcs: a singly linked free list.
#include "access.h"
struct tagCOMPARC {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    tagCOMPARC *next;                               // 0x10
};

extern AccessControlled<tagCOMPARC *, ValidateNoWorkerWrite> g_103fa224;     // head of the free list

// @ 0x10212620 exact
void __fastcall PogoLayoutFreeArc(tagCOMPARC *arc)
{
    arc->next = g_103fa224.value;
    g_103fa224.value = arc;
}
