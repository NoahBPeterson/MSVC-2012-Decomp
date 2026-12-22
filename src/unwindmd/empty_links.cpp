#include "unwind.h"

// Empty regions pass their unwind codes on to each child.
// @ 0x10190ba0 forced 0,1,2,18,19,15,17,7,16,3,14,4,6,5,8,9,10,11,12,13; counts entry=1000 bi@1.0=0:0:0 bi@17.0=0:0:0 fill; speed off; shrinkwrap off; frame align pad
void UWHandleEmptyLinks(tagWRAPLST *list)
{
    for (; list; list = list->next) {
        tagWRAPRGN *region = list->region;
        if (region->start > region->end || !region->start) {
            for (tagWRAPLST *child = region->children; child; child = child->next) {
                tagUWLIST *code = region->codes;
                tagUWLIST **tail = &child->region->codes;
                while (*tail)
                    tail = &(*tail)->next;
                for (; code; code = code->next) {
                    tagUWLIST *copy = (tagUWLIST *)getmem(0, sizeof(tagUWLIST));
                    *tail = copy;
                    *copy = *code;
                    tail = &copy->next;
                    *tail = 0;
                }
                child->region->slots += region->slots;
            }
            region->flags |= 8;
        }
        if (region->children)
            UWHandleEmptyLinks(region->children);
    }
}
