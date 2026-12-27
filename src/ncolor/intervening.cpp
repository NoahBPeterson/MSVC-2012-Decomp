// For a wrapped interval (a >= b), a definition before b or after a qualifies.
// Only definitions in b's block count. Neither endpoint is included.
#include "context.h"
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned num;                                   // 0x4
};

// @ 0x100ca070 forced 0,10,11,1,2,9,13,14,3,4,5,6,12,7,8~
int NColInterveningDef(unsigned a, unsigned b, tagNCOLTUPNUMLIST *list)
{
    unsigned block = tlsContext.blockOf[b];
    for (; list; list = list->next) {
        unsigned num = list->num;
        if (num == a || tlsContext.blockOf[num] != block)
            continue;
        if (num < b ? (a < num || a >= b) : (a >= b && a < num))
            return 1;
    }
    return 0;
}
