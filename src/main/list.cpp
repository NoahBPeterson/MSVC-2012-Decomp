// Doubly-linked list helpers (forward link only in this translation).
#include "module.h"

template<class T> void __fastcall MscListUnlink(T *node, T **head, T *previous);
template<class T> void __fastcall MscListUnlink(T *node, T **head);

template<class T> void __fastcall MscListUnlink(T *node, T **head, T *previous)
{
    T *next = node->next;
    if (!previous)
        *head = next;
    else
        previous->next = next;
    node->next = 0;
}

template<class T> void __fastcall MscListUnlink(T *node, T **head)
{
    T *previous = 0;
    T *current = *head;
    while (current != node) {
        previous = current;
        current = current->next;
    }
    MscListUnlink(node, head, previous);
}

template void __fastcall MscListUnlink<tagMOD>(tagMOD *node, tagMOD **head, tagMOD *previous);
template void __fastcall MscListUnlink<tagMOD>(tagMOD *node, tagMOD **head);

// @ 0x101d42c0 exact
// @ 0x101d42e0 exact
