#pragma once
#include <string.h>

char *getmem(unsigned, unsigned);

// All three specializations use pool 30. Each recycled item starts with its link.
template<class T> T *MscListNew(int, T **freeList)
{
    T *item;
    if (freeList && *freeList) {
        item = *freeList;
        *freeList = *(T **)item;
        memset(item, 0, sizeof(T));
    } else {
        item = (T *)getmem(30, sizeof(T));
    }
    return item;
}
