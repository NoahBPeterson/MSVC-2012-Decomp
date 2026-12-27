#include <string.h>
#include "context.h"

// Run the late size optimiser over every block of a function.

struct Item {
    char filler[8];                 // 0..7
    unsigned char kind;             // 8
    char filler_9[0x2b];            // 9..0x33
    char data[0x30];                // 0x34
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0
    Item *end;                      // 4
    char filler_8[4];               // 8..0xb
    Item items[1];                  // 0xc
};

struct tagBESYMTAB {
    char filler[0x10];              // 0..0xf
    tagBLOCK *blocks;               // 0x10
};

struct tagFUNC {
    char filler[8];                 // 0..7
    void *list;                     // 8
};

extern void __fastcall SizeOptBlock(tagBLOCK *);

// @ 0x10143160 forced 0,1,2,6,3,5,4,7,8,9,10,11,12
void __fastcall SizeOpt(tagFUNC *func)
{
    tagBLOCK *b = tlsContext.symtab->blocks;
    while (b) {
        Item *p = b->items;
        if (p < b->end) {
            do {
                if (p->kind != 0x10)
                    memset(p->data, 0, 0x30);
                p = (Item *)((char *)p + 0x64);
            } while (p < b->end);
        }
        b = b->next;
    }
    struct Node { Node *next; };
    for (Node *p = *(Node **)func->list; p; p = p->next)
        SizeOptBlock((tagBLOCK *)p);
}
