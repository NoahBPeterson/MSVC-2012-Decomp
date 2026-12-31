#include "symbol.h"
#include "tuple.h"


struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};

// @ 0x100f4aa0 exact
template<class T> T *MscListGetTail(T *list)
{
    T *tail = 0;
    for (; list; list = list->next)
        tail = list;
    return tail;
}
template tagSYMLIST *MscListGetTail(tagSYMLIST *);

// @ 0x101413d0 forced 0,5,6,1,2,3,4,8,9,7
tagSYM *MscFindGroup(tagSYM *sym, tagSYM *groups)
{
    for (; groups; groups = groups->nextGroup)
        for (tagSYM *member = groups; member; member = member->nextMember)
            if (member == sym)
                return groups;
    return 0;
}

// MscUnlinkAndFreeArgs (0x10152e60) is in unlinkandfreeargs_ltcg.cpp.
