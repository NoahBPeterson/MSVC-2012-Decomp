// List-cell helpers in the loop unroller (lur.obj).
#include "tuple.h"
#include <stddef.h>

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

char *__fastcall getmem(unsigned pool, unsigned size);

struct tagCONS_CELL {
    Tuple *first;        // 0x0
    Tuple *copied;       // 0x4
    tagCONS_CELL *next;  // 0x8
};

// @ 0x101ac260 exact
void __fastcall LurListPush(Tuple *a, Tuple *b, tagCONS_CELL **list)
{
    tagCONS_CELL *cell = (tagCONS_CELL *)getmem(0x16, 0xc);
    if (b)
        cell->copied = Tuple::Copy(b, MEMPOOL_DEFAULT);
    cell->first = a;
    cell->next = *list;
    *list = cell;
}
