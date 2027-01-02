#include "lur.h"

// @ 0x101d2f30 exact
int __fastcall LurLoopWithOneBackEdge(tagLOOP *loop)
{
    int n = 0;
    ChainNode *p = (ChainNode *)*(char **)((char *)loop->latch + 0x20);
    p = (ChainNode *)*(char **)((char *)p + 0x18);
    p = (ChainNode *)*(char **)((char *)p + 0x30);
    p = (ChainNode *)*(char **)((char *)p + 0x24);
    p = (ChainNode *)*(char **)((char *)p + 0x37);
    p = (ChainNode *)*(char **)((char *)p + 0x30);
    while (p) {
        p = (ChainNode *)*(char **)((char *)p + 4);
        ++n;
    }
    if (n <= 1)
        return 1;
    return 0;
}

