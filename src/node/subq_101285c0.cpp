// build: ltcg /O2
// Reads the next expression tree from the front end's intermediate language (node.obj).
// The reader keeps two library containers, a vector as a stack of trees and a deque of the nodes read. The original has
// their functions inline on the paths that ran while the compiler was profiled and calls them on the others. A forced
// profile (docs/forced/101285c0.txt) reaches only __forceinline copies, so the inlined ones are written out below.
#include <deque>
#include <vector>
#include "pool.h"

struct tagFUNC;
struct tagNODE;
enum p1opcodes_e { P1OP_END = 0x4d, P1OP_NONE = 0xff };

struct tagILMAP {
    unsigned char *cur;
};

// A node of the tree. A list of arguments is a chain of nodes of operation 0 in `right`.
struct tagILTREE {
    int op;                         // 0x00
    tagILTREE *parent;              // 0x04
    tagNODE *node;                  // 0x08
    tagILTREE *left;                // 0x0c
    tagILTREE *right;               // 0x10
};

struct tagNODE {
    int op;                         // 0x00
    int type;                       // 0x04
    int size;                       // 0x08
    unsigned short field_c;         // 0x0c
    char field_e[0x26];
    tagILTREE *tree;                // 0x34
};

struct pool {
    pool *next;
    unsigned size;
};
struct pool_header {
    pool *blocks;
    char *next;
    unsigned left;
    char *spare;
    unsigned spareLeft;
};
struct MEMALLO {
    pool_header pools[47];
    static pool *__fastcall GetPool();
};
// The start of the thread's block: the memory pools stand at 8.
struct ThreadBlock {
    int field_0[2];
    MEMALLO memory;
};
__declspec(thread) ThreadBlock tls_0;

extern const int g_103e81d4;        // the type of a node without one
extern const unsigned short Expdat_nodeattrib[];
__declspec(noreturn) void __cdecl fatal(int, ...);
tagNODE *__fastcall getattrib(tagILMAP *il, p1opcodes_e op, tagFUNC *func, tagNODE *node);
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)

#define NODE_CPP L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\node.cpp"

// getmem (0x10128440) for pool 28 and a constant size, as the original has it inline.
template <unsigned Size>
static __forceinline char *GetMem28()
{
    pool_header *h = &tls_0.memory.pools[28];
    if (Size <= h->spareLeft) {
        char *p = h->spare;
        h->spare = p + Size;
        h->spareLeft -= Size;
        return p;
    }
    if (Size <= h->left) {
        char *p = h->next;
        h->next = p + Size;
        h->left -= Size;
        return p;
    }
    pool *b = MEMALLO::GetPool();
    char *data = (char *)(b + 1);
    if (0xff8 - Size >= h->left) {
        // the new block has more room left than the current one: it becomes the current one
        b->next = h->blocks;
        h->blocks = b;
        h->spareLeft = h->left;
        h->spare = h->next;
        h->next = data;
        h->left = b->size - Size;
        memset(data, 0, b->size & ~3u);
        h->next += Size;
        return data;
    }
    b->next = h->blocks->next;
    h->blocks->next = b;
    h->spareLeft = b->size - Size;
    memset(data, 0, b->size & ~3u);
    h->spare = data + Size;
    return data;
}

typedef std::vector<tagILTREE *, UTCPoolAllocator<28, tagILTREE *> > TreeVector;
typedef std::deque<tagNODE *, UTCPoolAllocator<28, tagNODE *> > NodeDeque;

// The original keeps these calls out of line.
template<> void NodeDeque::_Growmap(size_type _Count);
template<> void TreeVector::_Reserve(size_type _Count);
template<> bool TreeVector::empty() const;
template<> void TreeVector::push_back(tagILTREE *const &_Val);
template<> __declspec(noreturn) void TreeVector::_Xlen() const;

// The part of the pool allocator without the pool's number. The original calls this construct on two paths that never
// ran and passes no `this`: the link saw that the body does not use it.
template <class T> struct UTCPoolAllocatorBase {
    __forceinline UTCPoolAllocatorBase() {}
    template <class U> __declspec(noinline) void construct(T *const p, U &&value) const { new ((void *)p) T(std::forward<U>(value)); }
};

// The library's vector functions (<vector>), the inlined ones.
struct TreeStack : TreeVector {
    typedef UTCPoolAllocatorBase<tagILTREE *> Allocator;
    enum { MAX_SIZE = 0x3fffffff };     // max_size()

    __forceinline void Construct(tagILTREE **p, tagILTREE *const &value)
    {
        if (p != 0)         // placement new's test
            *p = value;
    }
    // _Umove
    __forceinline tagILTREE **MoveRange(tagILTREE **first, tagILTREE **last, tagILTREE **dest)
    {
        for (; first != last; ++dest, ++first)
            Construct(dest, *first);
        return dest;
    }
    __forceinline void ReallocateInline(size_type count)
    {
        tagILTREE **data = (tagILTREE **)getmem(28, count * sizeof(tagILTREE *));
        MoveRange(this->_Myfirst, this->_Mylast, data);
        size_type size = this->_Mylast - this->_Myfirst;
        this->_Orphan_all();
        this->_Myend = data + count;
        this->_Mylast = data + size;
        this->_Myfirst = data;
    }
    // by half, or to `count` at least
    __forceinline size_type GrowToInline(size_type count)
    {
        size_type capacity = this->_Myend - this->_Myfirst;
        capacity = MAX_SIZE - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
        if (capacity < count)
            capacity = count;
        return capacity;
    }
    __forceinline void ReserveInline(size_type count)
    {
        if ((size_type)(this->_Myend - this->_Mylast) < count) {
            if (MAX_SIZE - (size_type)(this->_Mylast - this->_Myfirst) < count)
                this->_Xlen();
            ReallocateInline(GrowToInline(this->_Mylast - this->_Myfirst + count));
        }
    }
    __forceinline bool Inside(tagILTREE *const *p) { return p < this->_Mylast && this->_Myfirst <= p; }
    // push_back with _Reserve called
    __forceinline void PushBackCall(tagILTREE *const &value)
    {
        if (Inside(&value)) {
            size_type i = &value - this->_Myfirst;
            if (this->_Mylast == this->_Myend)
                this->_Reserve(1);
            Allocator().construct(this->_Mylast, this->_Myfirst[i]);
            ++this->_Mylast;
        } else {
            if (this->_Mylast == this->_Myend)
                this->_Reserve(1);
            Construct(this->_Mylast, value);
            ++this->_Mylast;
        }
    }
    // push_back with the _Reserve of the path that ran in line
    __forceinline void PushBackInline(tagILTREE *const &value)
    {
        if (Inside(&value)) {
            size_type i = &value - this->_Myfirst;
            if (this->_Mylast == this->_Myend)
                this->_Reserve(1);
            Allocator().construct(this->_Mylast, this->_Myfirst[i]);
            ++this->_Mylast;
        } else {
            if (this->_Mylast == this->_Myend)
                ReserveInline(1);
            Construct(this->_Mylast, value);
            ++this->_Mylast;
        }
    }
    __forceinline void PopBack()
    {
        if (this->_Myfirst != this->_Mylast)
            --this->_Mylast;
    }
    // pop_back on a path that never ran: empty() is a call there
    __forceinline void PopBackCold()
    {
        if (!this->empty())
            --this->_Mylast;
    }
};

// The deque's push_front (<deque>): blocks of 4 nodes.
struct NodeQueue : NodeDeque {
    __forceinline void PushFront(tagNODE *const &value)
    {
        this->_Orphan_all();
        if (this->_Myoff % 4 == 0 && this->_Mapsize <= (this->_Mysize + 4) / 4)
            this->_Growmap(1);
        this->_Myoff &= this->_Mapsize * 4 - 1;
        size_type offset = this->_Myoff != 0 ? this->_Myoff : this->_Mapsize * 4;
        size_type block = (--offset / 4) & (this->_Mapsize - 1);
        if (this->_Map[block] == 0)
            this->_Map[block] = (tagNODE **)getmem(28, 4 * sizeof(tagNODE *));
        tagNODE **place = this->_Map[block] + offset % 4;
        if (place != 0)     // placement new's test
            *place = value;
        this->_Myoff = offset;
        ++this->_Mysize;
    }
};

class ILReader {
    TreeStack stack;                // 0x00
    NodeQueue nodes;                // 0x0c
    tagFUNC *func;                  // 0x20
    bool atEnd;                     // 0x24
    tagILMAP *il;                   // 0x28

    __forceinline tagNODE *ReadNode()
    {
        tagNODE *node = (tagNODE *)GetMem28<sizeof(tagNODE)>();
        if (atEnd)
            return 0;
        unsigned char op = *il->cur++;
        if (op == P1OP_NONE)
            fatal(1, NODE_CPP, 0x82);
        if (op == P1OP_END) {
            atEnd = true;
            return 0;
        }
        node->field_c = 0;
        node->type = g_103e81d4;
        return getattrib(il, (p1opcodes_e)op, func, node);
    }
    // The tree is passed by value: each push has a copy of its own in memory, whose address the vector gets.
    __forceinline void Push(tagILTREE *tree) { stack.push_back(tree); }
    __forceinline void PushUnary(tagILTREE *tree) { stack.PushBackCall(tree); }
    __forceinline void PushLeaf(tagILTREE *tree) { stack.PushBackInline(tree); }
    __forceinline tagILTREE *Pop()
    {
        tagILTREE *tree = *(stack._Mylast - 1);
        stack.PopBack();
        return tree;
    }
    __forceinline void PopCold() { stack.PopBackCold(); }
    tagILTREE *RdrReadNextILExpression();
};

// @ 0x101285c0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,48,49,71,50,38,39,40,41,42,43,44,45,46,47,63,64,65,66,67,68,52,53,54,55,56,57,58,59,60,61,62,51,69,70,72,74,75,73,78,79,76,77/80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97; frame align on; counts entry=128461 fill L10=562162/0 L12=562162/0 switch@L14=0:16259,1:174458,2:348003,3:23442,default:0 vflags@1=2 v@1=2:16259,4:174458,6:348003,8:23442 L38=23442/0 @93=0 @94=75359 @95=0 @96=23442 L44=75359/23442 L51=23442/0 L59#1=0/562162 L59#2=433701/128461; prio _this$1 76; prio s2083 96; prio t1796 112; prio t1834 113; reg _data$1#1 ecx; lines docs/forced/101285c0.txt
tagILTREE *ILReader::RdrReadNextILExpression()
{
    tagILTREE *tree;
    do {
        tagNODE *node = ReadNode();
        nodes.PushFront(node);
        tree = (tagILTREE *)GetMem28<0x18>();      // sizeof(tagILTREE), rounded up to 8 as getmem does
        node->tree = tree;
        tree->node = node;
        tree->op = node->op;
        if (tree->op == 0x3c)       // these two drop the tree on top of the stack first
            PopCold();
        if (tree->op == 0x3d)
            PopCold();
        switch (Expdat_nodeattrib[tree->op] & 3) {      // the number of operands; 3 for a call
        case 0:
            tree->right = Pop();
            tree->right->parent = tree;
            tree->left = Pop();
            tree->left->parent = tree;
            Push(tree);
            break;
        case 1:
            tree->left = Pop();
            tree->left->parent = tree;
            PushUnary(tree);
            break;
        case 2:
            PushLeaf(tree);
            break;
        case 3: {
            tree->left = Pop();
            tree->left->parent = tree;
            // the arguments stand between a mark and the end of the call
            tagILTREE *mark = (tagILTREE *)getmem(28, sizeof(tagILTREE));
            mark->op = 0x57;
            Push(mark);
            tagILTREE *end = RdrReadNextILExpression();
            if (end->op != 0x4c)
                fatal(1, NODE_CPP, 0xe5);
            Push(end);
            tagILTREE *arg;
            for (arg = Pop(); arg != 0; arg = Pop()) {
                arg->parent = tree;
                if (arg->op == 0x57)
                    break;
                tagILTREE *cell = (tagILTREE *)getmem(28, sizeof(tagILTREE));
                cell->right = arg;
                cell->left = tree->right;
                tree->right = cell;
            }
            if (!arg)
                fatal(1, NODE_CPP, 0xfa);
            Push(tree);
            break;
        }
        default:
            fatal(1, NODE_CPP, 0xff);
        }
    } while (tree->node->op != 0x4b && !(Expdat_nodeattrib[tree->node->op] & 0x1000));
    return Pop();
}
