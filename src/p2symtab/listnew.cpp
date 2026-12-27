// build: /Oi
#include <string.h>

struct tagSYMBOL;
struct import_st {
    import_st *next;
    tagSYMBOL *importSymbol, *symbol;
    enum { pool = 4 };
};
struct tagSSRMAP {
    tagSSRMAP *next;
    char field_4[8];
    enum { pool = 4 };
};
struct tagSYMKEYLIST {
    tagSYMKEYLIST *next;
    unsigned long key;
    enum { pool = 0 };
};
struct tagSYMLISTOFKEYS {
    tagSYMLISTOFKEYS *next;
    char field_4[8];
    enum { pool = 0 };
};
struct tagSYMINITLIST {
    tagSYMINITLIST *next;
    char field_4[8];
    enum { pool = 30 };
};

char *getmem(unsigned, unsigned);

// Each instantiation uses a constant pool in this build.
template<class T> T *MscListNew(int, T **freeList)
{
    T *node;
    if (freeList && *freeList) {
        node = *freeList;
        *freeList = node->next;
        memset(node, 0, sizeof(T));
    } else {
        node = (T *)getmem(T::pool, sizeof(T));
    }
    return node;
}

// @ 0x101a7770 forced 0,1,3,4,2
template import_st *MscListNew(int, import_st **);
template tagSSRMAP *MscListNew(int, tagSSRMAP **);          // the linker keeps one copy of the two
// @ 0x1019b140 forced 0,1,2,4,3; frame align pad
template tagSYMLISTOFKEYS *MscListNew(int, tagSYMLISTOFKEYS **);
// @ 0x10197690 forced 0,1,2,4,3
template tagSYMKEYLIST *MscListNew(int, tagSYMKEYLIST **);
// @ 0x101ac040 forced 0,1,3,4,2; frame align pad
template tagSYMINITLIST *MscListNew(int, tagSYMINITLIST **);
