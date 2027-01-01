// Clear per-loop IV information, clearing the opposite flag on the affected symbols.
#include "tuple.h"

struct tagLOOP;
#include "loop.h"
void __fastcall LurNullOutIvInformation(tagLOOP *loop);

struct IvNode {
    Tuple *symHolder;                               // 0x0
    char pad_4[4];                                  // 0x4
    char pad_8[0x40];                               // 0x8
    int field_48;                                   // 0x48
};

// @ 0x10178f90 forced 0,11,1,2,3,5,6,7,8,9,10,4
void __fastcall LurNullOutIvInformation(tagLOOP *loop)
{
    if (!loop)
        return;
    IvNode *iv = (IvNode *)loop->ivs_void;
    if (!iv)
        return;
    do {
        LurNullOutIvInformation(loop->inner);
        Tuple *own = (Tuple *)iv->field_48;
        if (own)
            *(unsigned short *)((char *)*(Tuple **)((char *)own + 0x24) + 0x3a) &= 0xfffe;
        for (IvNode *p = (IvNode *)loop->secondary; p; p = *(IvNode **)((char *)p + 0x14)) {
            Tuple *sym = *(Tuple **)((char *)p);
            Tuple *holder = *(Tuple **)((char *)sym + 0x24);
            *(unsigned short *)((char *)holder + 0x3a) &= 0xfffe;
        }
        loop = loop->next;
    } while (loop);
}
