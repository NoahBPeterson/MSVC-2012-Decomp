#include "coffemit.h"

struct tagCOFF_SYM;
struct tagSTRINGTABLEITEM;
template<int Pool, class T>
T **BTree<Pool, T>::FindCore(unsigned index)
{
    struct Node {
        unsigned base;
        union {
            Node *children[1];
            T *items[1];
        };
    };
    unsigned shift = field_8;
    Node *node = (Node *)root;
    unsigned level = height;
    for (;;) {
        if (level <= 1)
            return &node->items[index - node->base];
        node = node->children[(index - node->base) >> shift];
        --level;
        shift -= level > 1 ? leafBits : nodeBits;
    }
}

// @ 0x1011b060 forced 0,5,6,1,3,4,2; reg index ebx
template tagCOFF_SYM **BTree<10, tagCOFF_SYM>::FindCore(unsigned);
// @ 0x100f5d80 forced 0,5,1,3,4,6,2; reg index ebx
template tagCOFF_PHYSSECT **BTree<10, tagCOFF_PHYSSECT>::FindCore(unsigned);
template tagSTRINGTABLEITEM **BTree<10, tagSTRINGTABLEITEM>::FindCore(unsigned);     // the linker keeps one copy of the two
