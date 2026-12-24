// build: ltcg /O2
// Reads the next expression tree from the front end's intermediate language (node.obj).
#include <deque>
#include <vector>
#include "pool.h"

struct tagFUNC;
struct tagNODE;
struct tagSYM;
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
// The thread's state from 0xc8 on, where this file's link puts it: pool 28 of the MEMALLO that starts at 8.
struct ThreadState {
    char field_c8[0x238 - 0xc8];
    pool_header pool28;
};
extern __declspec(thread) ThreadState tls_c8;

extern const int g_103e81d4;        // the type of a node without one
extern const unsigned short Expdat_nodeattrib[];
__declspec(noreturn) void __cdecl fatal(int, ...);
tagNODE *__fastcall getattrib(tagILMAP *il, p1opcodes_e op, tagFUNC *func, tagNODE *node);
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)

#define NODE_CPP L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\node.cpp"

// getmem with a constant size, as the original has it inline.
template <unsigned Size>
static __forceinline char *GetMem28()
{
    pool_header *h = &tls_c8.pool28;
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
    if (0xff8 - Size < h->left) {
        b->next = h->blocks->next;
        h->blocks->next = b;
        h->spareLeft = b->size - Size;
        memset(data, 0, b->size & ~3u);
        h->spare = data + Size;
        return data;
    }
    b->next = h->blocks;
    h->spare = h->next;
    h->spareLeft = h->left;
    h->blocks = b;
    h->next = data;
    h->left = b->size - Size;
    memset(data, 0, b->size & ~3u);
    h->next += Size;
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

// The constructor call of a path that never ran: the pool allocator's own function, out of line.
template <class T> struct UTCPoolAllocatorBase {
    void construct(T *const p, const T &value) const;
};

// The library's functions once more: the profile had them inlined on the paths that ran and called on the others.
struct TreeStack : TreeVector {
    __forceinline void Construct(tagILTREE **p, tagILTREE *const &tree) 
    {
        if (p != 0)         // placement new's test
            *p = tree;
    }
    __forceinline void ReallocateInline(size_type count)
    {
        tagILTREE **data = (tagILTREE **)getmem(28, count * sizeof(tagILTREE *));
        tagILTREE **to = data;
        for (tagILTREE **from = this->_Myfirst, **last = this->_Mylast; from != last; ++from, ++to)
            Construct(to, *from);
        size_type size = this->_Mylast - this->_Myfirst;
        this->_Orphan_all();
        this->_Myend = data + count;
        this->_Mylast = data + size;
        this->_Myfirst = data;
    }
    __forceinline void ReserveInline()
    {
        if ((size_type)(this->_Myend - this->_Mylast) < 1) {
            size_type size = this->_Mylast - this->_Myfirst;
            if (0x3fffffff - size < 1)
                this->_Xlen();
            ++size;
            size_type capacity = this->_Myend - this->_Myfirst;
            capacity = 0x3fffffff - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < size)
                capacity = size;
            ReallocateInline(capacity);
        }
    }
    // case 2 has the last _Reserve inlined, case 1 a call
    template <bool Hot> __forceinline void PushInline(tagILTREE *const &tree)
    {
        if (&tree < this->_Mylast && this->_Myfirst <= &tree) {
            size_type i = &tree - this->_Myfirst;
            if (this->_Mylast == this->_Myend)
                this->_Reserve(1);
            ((const UTCPoolAllocatorBase<tagILTREE *> *)this)->construct(this->_Mylast, this->_Myfirst[i]);
        } else {
            if (this->_Mylast == this->_Myend) {
                if (Hot)
                    ReserveInline();
                else
                    this->_Reserve(1);
            }
            Construct(this->_Mylast, tree);
        }
        ++this->_Mylast;
    }
    // By value: each push has its own copy in memory.
    __forceinline void Push(tagILTREE *tree) { this->push_back(tree); }
    template <bool Hot> __forceinline void PushHot(tagILTREE *tree) { PushInline<Hot>(tree); }
    __forceinline void PopInline()
    {
        if (this->_Myfirst != this->_Mylast)
            --this->_Mylast;
    }
    __forceinline tagILTREE *Pop()
    {
        tagILTREE *tree = this->_Mylast[-1];
        PopInline();
        return tree;
    }
    // the pop of a path that never ran
    __forceinline void PopCold()
    {
        if (!this->empty())
            --this->_Mylast;
    }
};

struct NodeQueue : NodeDeque {
    __forceinline void PushFrontInline(tagNODE *node)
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
        if (place != 0)
            *place = node;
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
        if (atEnd) {
            node = 0;
        } else {
            tagILMAP *map = il;
            unsigned char *next = map->cur + 1;
            unsigned char op = next[-1];
            map->cur = next;
            if (op == P1OP_NONE)
                fatal(1, NODE_CPP, 0x82);
            if (op == P1OP_END) {
                node = 0;
                atEnd = true;
            } else {
                node->field_c = 0;
                node->type = g_103e81d4;
                node = getattrib(il, (p1opcodes_e)op, func, node);
            }
        }
        return node;
    }
    tagILTREE *RdrReadNextILExpression();
};

// @ 0x101285c0 open 87% regalloc: with frame align on, _Growmap and _Reserve dead=1 (their names have IAEXI, not QAEXI), counts on this function (vflags@1=2 v@1=6:910 and little for the other cases gives the test of case 2 before the jump table; L67#2=1/5 keeps this in esi) and on each inlined helper (keys as @ID), about 65 instructions differ besides the block order: ours shares the address of tree->node between its store and the load at the end of the loop (accessors, barriers, volatile do not stop it), and the registers in the inlined _Reserve
tagILTREE *ILReader::RdrReadNextILExpression()
{
    tagNODE *node;
    do {
        node = ReadNode();
        nodes.PushFrontInline(node);
        tagILTREE *tree = (tagILTREE *)GetMem28<0x18>();
        tree->node = node;
        node->tree = tree;
        int op = node->op;
        tree->op = op;
        if (op == 0x3c)
            stack.PopCold();
        if (tree->op == 0x3d)
            stack.PopCold();
        switch (Expdat_nodeattrib[tree->op] & 3) {      // the number of operands; 3: a call
        case 0: {
            tagILTREE *right = stack.Pop();
            tree->right = right;
            right->parent = tree;
            tagILTREE *left = stack.Pop();
            tree->left = left;
            left->parent = tree;
            stack.Push(tree);
            break;
        }
        case 1: {
            tagILTREE *left = stack.Pop();
            tree->left = left;
            left->parent = tree;
            stack.PushHot<false>(tree);
            break;
        }
        case 2:
            stack.PushHot<true>(tree);
            break;
        case 3: {
            tagILTREE *callee = stack.Pop();
            tree->left = callee;
            callee->parent = tree;
            // the arguments stand between a mark and the end of the call
            tagILTREE *mark = (tagILTREE *)getmem(28, sizeof(tagILTREE));
            mark->op = 0x57;
            stack.Push(mark);
            tagILTREE *end = RdrReadNextILExpression();
            if (end->op != 0x4c)
                fatal(1, NODE_CPP, 0xe5);
            stack.Push(end);
            for (;;) {
                tagILTREE *arg = stack.Pop();
                if (!arg)
                    fatal(1, NODE_CPP, 0xfa);
                arg->parent = tree;
                if (arg->op == 0x57)
                    break;
                tagILTREE *cell = (tagILTREE *)getmem(28, sizeof(tagILTREE));
                cell->right = arg;
                cell->left = tree->right;
                tree->right = cell;
            }
            stack.Push(tree);
            break;
        }
        default:
            fatal(1, NODE_CPP, 0xff);
        }
        node = tree->node;
    } while (node->op != 0x4b && !(Expdat_nodeattrib[node->op] & 0x1000));
    return stack.Pop();
}
