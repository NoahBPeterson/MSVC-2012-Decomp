// Merge a sorted list of tup numbers into another, copying each node as it is inserted.
#include "ncolranges.h"

char *getmem(unsigned pool, unsigned size);

// @ 0x10187560 forced 0,1,5,6,2,3,4,7,8,9
void NColMergeLists(tagNCOLTUPNUMLIST **head, tagNCOLTUPNUMLIST *b)
{
    if (!b)
        return;
    while (*head) {
        if (b->position <= (*head)->position) {
            tagNCOLTUPNUMLIST *n = (tagNCOLTUPNUMLIST *)getmem(8, sizeof(tagNCOLTUPNUMLIST));
            n->position = b->position;
            n->next = *head;
            *head = n;
            b = b->next;
            if (!b)
                return;
        }
        head = &(*head)->next;
    }
    while (b) {
        tagNCOLTUPNUMLIST *n = (tagNCOLTUPNUMLIST *)getmem(8, sizeof(tagNCOLTUPNUMLIST));
        n->position = b->position;
        n->next = *head;
        *head = n;
        head = &n->next;
        b = b->next;
    }
}
