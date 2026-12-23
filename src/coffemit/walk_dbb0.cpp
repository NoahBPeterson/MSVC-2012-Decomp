// Writes every symbol of the table, in index order.
struct tagCOFF_SYM;
void SymbolWrite(tagCOFF_SYM *);
template <class T> T *MscListNew(int pool, T **freeList);
template <class T> void MscListUnlink(T *item, T **head);
template <class T> void MscListFreeList(T *list, T **freeList);
struct tagTUPLIST;
template <int Pool, class T> class BTree {
    struct Node {
        unsigned base;
        union {
            Node *children[1];
            T *items[1];
        };
    };
    Node *root;
    unsigned count;
    unsigned shift;
    unsigned height;
    unsigned innerSize, leafSize;
    unsigned innerBits, leafBits;
public:
    unsigned used;
    struct BNodeStack {
        BNodeStack *next;
        Node *node;
        unsigned index;
    };
private:
    BNodeStack *stack;
    BNodeStack *freeList;
    unsigned level;
    __forceinline T *Next();
public:
    T *Foreach(bool restart);
    void Walk(void (*visit)(T *));
};
template <class T>
static __forceinline void Push(T *item, T **list)
{
    item->next = *list;
    *list = item;
}
// The next item of the walk that is under way, in index order.
template <int Pool, class T>
__forceinline T *BTree<Pool, T>::Next()
{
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
template <int Pool, class T>
void BTree<Pool, T>::Walk(void (*)(T *))
{
    Foreach(true);
    while (T *item = Next())
        SymbolWrite(item);
}
// @ 0x1011dbb0 forced 0,1,2,3,5,6,13,14,15,22,24,25,16,17,12,18,19,20,21,7,8,9,10,11,4,23,26; conv ??$MscListNew@UBNodeStack@?$BTree@$09UtagCOFF_SYM@@@@@@YIPAUBNodeStack@?$BTree@$09UtagCOFF_SYM@@@@HPAPAU01@@Z dead=0; frame align pad
template void BTree<10, tagCOFF_SYM>::Walk(void (*)(tagCOFF_SYM *));
