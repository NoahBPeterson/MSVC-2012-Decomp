// build: ltcg /Ob1
#include "tuple.h"

struct tagGOPTLIST {
    tagGOPTLIST *next;
    Tuple *node;
};

// @ 0x10160c40 forced 0,3,4,1,2,6,7,5
unsigned char GoptIsOnList(tagGOPTLIST *list, Tuple *node)
{
    for (; list; list = list->next)
        if (list->node == node)
            return 1;
    return 0;
}

tagGOPTLIST *GoptListPush(tagGOPTLIST *, void *);

// @ 0x10160c20 exact
tagGOPTLIST *GoptListAddUnique(tagGOPTLIST *list, Tuple *node)
{
    if (!GoptIsOnList(list, node))
        list = GoptListPush(list, node);
    return list;
}

// @ 0x101af1c0 exact
unsigned char GoptMarkNodesDontUse4CSE(Tuple *node, int *)
{
    const unsigned char dontUse = 0x12;
    if (node->cseState != dontUse) {
        node->cseState = dontUse;
        return 0;
    }
    return 1;
}

// @ 0x1015f4d0 exact
int GoptListCount(tagGOPTLIST *list)
{
    int count = 0;
    for (; list; list = list->next)
        ++count;
    return count;
}
