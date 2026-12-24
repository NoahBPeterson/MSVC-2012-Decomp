#include "sym.h"

void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvFree(tagBV *);
char *getmem(unsigned pool, unsigned size);

// WPA treats a missing vector as a conservative "all bits" answer.
// @ 0x1016a530 exact
int WpaSbvTestBit(tagBV *bv, unsigned long bit)
{
    return bv ? SbvTestBit(bv, bit) : 1;
}

// @ 0x101a26b0 exact
void WpaSbvOrDestructive(tagBV **dest, tagBV *src)
{
    if (*dest) {
        if (src)
            SbvOr(*dest, src);
        else {
            SbvFree(*dest);
            *dest = 0;
        }
    }
}

// @ 0x1013bdf0 exact
void WpaSbvMinusDestructive(tagBV **dest, tagBV *src)
{
    if (*dest) {
        if (src)
            SbvMinus(*dest, src);
        else {
            SbvFree(*dest);
            *dest = 0;
        }
    }
}

struct tagBESYMLIST {
    tagBESYMLIST *next;
    tagSYM *sym;
};

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};

struct tagPOSSYMLIST {
    tagPOSSYMLIST *next;
    tagSYM *sym;
    unsigned char position;
};

// @ 0x101a7c40 exact
tagBESYMLIST *WpaAddSymToList(tagBESYMLIST *list, tagSYM *sym, int pool)
{
    tagBESYMLIST *item = (tagBESYMLIST *)getmem(pool, sizeof(tagBESYMLIST));
    item->next = list;
    item->sym = sym;
    return item;
}

// @ 0x101a3270 forced 0,3,4,1,2,5,6,7
int WpaSymIsListMember(tagBESYMLIST *list, tagSYM *sym)
{
    for (; list; list = list->next)
        if (list->sym == sym)
            return 1;
    return 0;
}

// @ 0x101b3ef0 forced 0,3,4,6,7,1,2/5
int WpaSymbolIsListMember(tagSYMLIST *list, tagSYMBOL *symbol)
{
    for (; list; list = list->next)
        if (list->symbol == symbol)
            return 1;
    return 0;
}

// @ 0x101b2ef0 forced 0,3,4,1,5,7,2,6
int WpaSymIsPosSymListMember(tagPOSSYMLIST *list, tagSYM *sym, unsigned char *position)
{
    for (; list; list = list->next) {
        if (list->sym == sym) {
            *position = list->position;
            return 1;
        }
    }
    return 0;
}
