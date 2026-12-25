// build: ltcg /Ob1
// A work list represented by one bit per call graph node.
struct tagBV {
    unsigned __int64 *words;
};

extern const unsigned __int64 BIT_masks[];
void FbvClrBit(tagBV *, unsigned long);
void FbvSetBit(tagBV *, unsigned long);
unsigned char FbvIsEmpty(tagBV *);

struct tagCALLGRAPHNODE {
    char field_0[0x8c];
    unsigned index : 31;
    unsigned : 1;
    char field_90[0x23];
    unsigned char flags;
};

class CallGraph {
public:
    int field_0;
    tagCALLGRAPHNODE **nodes;
    bool IsEntryPoint(tagCALLGRAPHNODE *node) const;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;

namespace InterProceduralSolver {

class UniqueCallGraphNodeList {
public:
    tagBV *members;
    unsigned limit;
    struct iterator {
        UniqueCallGraphNodeList *list;
        unsigned index;
        iterator(UniqueCallGraphNodeList *owner, unsigned position)
            : list(owner), index(position) {}
        bool operator==(const iterator &other) const;
        bool operator!=(const iterator &other) const;
        void operator++(int);
        void operator--(int);
        tagCALLGRAPHNODE *pop();
    };
    iterator begin();
    iterator rbegin();
    bool IsEmpty();
};

// @ 0x10137ee0 forced 0,1,3,4,2
bool UniqueCallGraphNodeList::iterator::operator==(const iterator &other) const
{
    return list == other.list && index == other.index;
}

// @ 0x10137ec0 exact
bool UniqueCallGraphNodeList::iterator::operator!=(const iterator &other) const
{
    return !(*this == other);
}

// @ 0x10138720 exact
void UniqueCallGraphNodeList::iterator::operator++(int)
{
    for (++index; index < list->limit; ++index) {
        if (list->members->words[index >> 6] & BIT_masks[index & 63])
            break;
    }
}

// @ 0x10139d10 exact
void UniqueCallGraphNodeList::iterator::operator--(int)
{
    for (--index; index; --index) {
        if (list->members->words[index >> 6] & BIT_masks[index & 63])
            break;
    }
}

// @ 0x101378d0 exact
UniqueCallGraphNodeList::iterator UniqueCallGraphNodeList::begin()
{
    iterator it(this, 0);
    it++;
    return it;
}

// @ 0x1013a7c0 exact
UniqueCallGraphNodeList::iterator UniqueCallGraphNodeList::rbegin()
{
    iterator it(this, limit);
    it--;
    return it;
}

// @ 0x10137f00 exact
tagCALLGRAPHNODE *UniqueCallGraphNodeList::iterator::pop()
{
    FbvClrBit(list->members, index);
    CallGraph *graph = CallGraphInstance.value;
    __assume(graph != 0);   // Invented: with it, the graph is loaded into the original's register.
    return graph->nodes[index];
}

// @ 0x10137960 exact
bool UniqueCallGraphNodeList::IsEmpty()
{
    return bool(FbvIsEmpty(members));
}

class CallGraphPass {
    CallGraph *graph;
    char field_4[8];
    UniqueCallGraphNodeList bottomUp;
public:
    bool IsEntryPoint(tagCALLGRAPHNODE *node) const;
    void AppendToBottomUpWorkList(tagCALLGRAPHNODE *node);
};

// @ 0x101383f0 forced 0,2,3,1
bool CallGraphPass::IsEntryPoint(tagCALLGRAPHNODE *node) const
{
    if (node->flags & 8)
        return false;
    return graph->IsEntryPoint(node);
}

// @ 0x101b1390 exact
void CallGraphPass::AppendToBottomUpWorkList(tagCALLGRAPHNODE *node)
{
    FbvSetBit(bottomUp.members, node->index);
}

}
