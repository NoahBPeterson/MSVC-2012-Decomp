// build: ltcg
// @ 0x100f6220 forced 0,4,5,6,8,9,16,17,18,24,27,19,20,21,22,23,10,11,12,13,14,7,15,1,3,26,25,2; frame align pad
// coffemit.obj: BTree<10, tagCOFF_PHYSSECT>::Foreach - the next item of the walk under way
// in index order, or the start of a walk when `restart`.
#include <string.h>
struct tagCOFF_PHYSSECT;
struct tagCOFF_VIRTSECT;
struct tagSYMKEYLIST;
struct tagTUPLIST;
char *getmem(unsigned, unsigned);

template <class T> void MscListUnlink(T *item, T **head);
template <class T> void MscListFreeList(T *list, T **freeList);

template <int Pool, class T> class BTree {
    struct Node {
        unsigned base;
        union {
            Node *children[1];
            T *items[1];
        };
    };
    Node *root;                                 // 0x00
    unsigned count;                             // 0x04
    unsigned shift;                             // 0x08
    unsigned height;                            // 0x0c
    unsigned innerSize;                         // 0x10
    unsigned leafSize;                          // 0x14
    unsigned innerBits;                         // 0x18
    unsigned leafBits;                          // 0x1c
public:
    unsigned used;                              // 0x20
    struct BNodeStack {
        BNodeStack *next;                       // 0x00
        Node *node;                             // 0x04
        unsigned index;                         // 0x08
    };
private:
    BNodeStack *stack;                          // 0x24
    BNodeStack *freeList;                       // 0x28
    unsigned level;                             // 0x2c
public:
    T *Foreach(bool restart);
};

// The original call sites leave the pool argument alone: the ltcg link drops
// it once it sees that the body ignores it (same convention as mod/nameadd.cpp).
template <class T> __declspec(noinline) T *MscListNew(int, T **freeList)
{
    T *node;
    if (freeList && *freeList) {
        node = *freeList;
        *freeList = node->next;
        memset(node, 0, sizeof(T));
    } else {
        node = (T *)getmem(10, sizeof(T));
    }
    return node;
}

template <class T>
static __forceinline void Push(T *item, T **list)
{
    item->next = *list;
    *list = item;
}

template <int Pool, class T>
T *BTree<Pool, T>::Foreach(bool restart)
{
    if (restart) {
        if (stack) {
            MscListFreeList((tagSYMKEYLIST *)stack, (tagSYMKEYLIST **)&freeList);
            stack = 0;
        }
        BNodeStack *entry = MscListNew(Pool, &freeList);
        entry->node = root;
        entry->next = 0;
        stack = entry;
        level = height;
        return 0;
    }
    unsigned depth = level;
    for (;;) {
        BNodeStack *top = stack;
        Node *node = top->node;
        unsigned at = top->index;
        unsigned size = depth > 1 ? innerSize : leafSize;
        if (depth > 1) {
            for (; at < size; at++) {
                Node *child = node->children[at];
                if (child) {
                    BNodeStack *entry = MscListNew(Pool, &freeList);
                    entry->node = child;
                    Push(entry, &stack);
                    depth--;
                    break;
                }
            }
        } else {
            for (; at < size; at++) {
                T *item = node->items[at];
                if (item) {
                    level = 1;
                    top->index = at + 1;
                    return item;
                }
            }
        }
        if (at == size) {
            BNodeStack *entry = stack;
            MscListUnlink((tagTUPLIST *)entry, (tagTUPLIST **)&stack);
            Push(entry, &freeList);
            if (!stack) {
                level = 0;
                return 0;
            }
            depth++;
            stack->index++;
        }
    }
}

template tagCOFF_PHYSSECT *BTree<10, tagCOFF_PHYSSECT>::Foreach(bool);
template tagCOFF_VIRTSECT *BTree<10, tagCOFF_VIRTSECT>::Foreach(bool);       // the linker keeps one copy of the two
