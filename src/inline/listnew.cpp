// Taking a list node from the free list, or allocating a new one.
#include "symlist.h"
char *__fastcall getmem(unsigned pool, unsigned size);

struct Tuple;
struct tagTUPLIST { tagTUPLIST *next; Tuple *tuple; };

// @ 0x1007b7b0 forced 0,1,3,4,2
template<class T>
T *__fastcall MscListNew(int pool, T **freeList)
{
    T *node;
    if (freeList && (node = *freeList) != 0) {
        *freeList = node->next;
        node->next = 0;
        node->tuple = 0;
    } else {
        node = (T *)getmem(pool, 8);
    }
    return node;
}

template tagSYMLIST *__fastcall MscListNew<tagSYMLIST>(int, tagSYMLIST **);
template tagTUPLIST *__fastcall MscListNew<tagTUPLIST>(int, tagTUPLIST **);
