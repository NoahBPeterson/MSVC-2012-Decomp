// Whether a tuple is in a list of tuples a loop modifies.
#include "tuplist.h"
#include "tuple.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x1004b150 forced 0,6,7,1,2,3,5,4,8,9,10
int __fastcall LurTupInModifiedList(tagTUPLIST *list, Tuple *t, int cmp)
{
    while (list) {
        Tuple *elem = list->tuple;
        if (cmp) {
            if (!Tuple::CmpLeafs(elem, t))
                return 1;
        } else {
            if (ItfPartialInterf(elem, t))
                return 1;
        }
        list = list->next;
    }
    return 0;
}
