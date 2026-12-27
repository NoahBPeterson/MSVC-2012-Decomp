// @ 0x10120960 forced 0,2,3,5,10,25,11,12,17,19,20,22,23,24,4,18,21,13,15,16,6,8,9,14,7/1
// coffemit.obj: BTree<10, tagCOFF_SYM>::Add - store item at index, growing the tree as needed.
// The 2005 compiler has the same function (BtreeAdd in misc.c), used as the guide; the field
// names are the ones of BTree in coffemit.h (root, count, field_8 = shift, height, leafSize,
// nodeSize, leafBits, nodeBits, limit).
#include "coffemit.h"
#include "pool.h"

struct tagCOFF_SYM;
struct tagSTRINGTABLEITEM;

// A node above the leaves (height > 1) has leafSize slots and covers leafBits, a leaf nodeSize and nodeBits:
// the header's names are the wrong way round.
template<int Pool, class T>
void BTree<Pool, T>::Add(unsigned index, T *item)
{
    if (index >= count)
        count = index + 1;
    unsigned h = height;
    unsigned shift = field_8;
    unsigned *node = (unsigned *)root;
    unsigned slots = h > 1 ? leafSize : nodeSize;
    unsigned idx;
    for (;;) {
        idx = (index - node[0]) >> shift;
        if (idx >= slots) {
            // the root is full: add a level above it
            unsigned *top = (unsigned *)getmem(Pool, leafSize * 4 + 4);
            top[0] = node[0];
            top[1] = (unsigned)node;
            field_8 += h > 1 ? leafBits : nodeBits;
            height++;
            shift = field_8;
            h = height;
            root = top;
            node = top;
            slots = leafSize;
        } else {
            if (h <= 1)
                break;
            unsigned *below = node + 1;
            __assume(below != 0);       // keeps the two steps of the address apart
            unsigned *slot = below + idx;
            if (*slot)
                node = (unsigned *)*slot;
            else {
                unsigned *child = (unsigned *)getmem(Pool, (h > 2 ? leafSize : nodeSize) * 4 + 4);
                child[0] = (idx << shift) + node[0];
                *slot = (unsigned)child;
                node = child;
            }
            h--;
            slots = h > 1 ? leafSize : nodeSize;
            shift -= h > 1 ? leafBits : nodeBits;
        }
    }
    node[idx + 1] = (unsigned)item;
    ++limit;
}

template void BTree<10, tagCOFF_SYM>::Add(unsigned, tagCOFF_SYM *);
template void BTree<10, tagSTRINGTABLEITEM>::Add(unsigned, tagSTRINGTABLEITEM *);     // the linker keeps one copy of the two
