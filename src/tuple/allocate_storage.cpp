#include <string.h>
#include "context.h"
enum tagMEMPOOL { Heap = 0, Pool1b = 0x1b };
class Tuple {
    static void *operator new(unsigned, tagMEMPOOL);
    void *vtable;
    Tuple *next;
    char field_8[6];
    unsigned char heap : 1;
    unsigned char field_f;
    __forceinline void SetHeap(int value) { __assume(value <= 1); heap = value; }
};
char *getmem(unsigned, unsigned);

// @ 0x100db760 forced counts entry=1000 fill; cse L4#6 off; cse L4#5 off; order 2 6 < 7
void *Tuple::operator new(unsigned size, tagMEMPOOL pool)
{
    Tuple *t = tlsContext.freeTuples[size];
    if (t) {
        tlsContext.freeTuples[size] = t->next;
        memset(t, 0, size);
    } else {
        t = (Tuple *)getmem(pool, size);
        if (pool == Pool1b)
            t->field_f |= 0x80;
    }
    t->SetHeap(pool == Heap);
    return t;
}
