// build: ltcg /O2 /Ob2 /EHs-c-
// RdrEntry (reader.obj): reads the ENTRY node of a function: makes the entry tuple with its list of parameters, among
// them the hidden one for a value returned in memory.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYMTAB;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    int attributes;                                     // 0x20
    char field_24[0x3b - 0x24];
    unsigned baseType : 5;                              // 0x3b
    unsigned field_3b : 27;
    char field_3f[5];
    unsigned long size;                                 // 0x44
    char field_48[0x63 - 0x48];
    unsigned char field_63;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    tagSYMBOL *returnParameter;                         // 0x04, the address the caller wants the value at
    int field_8[4];
    tagSYMTAB *symtab;                                  // 0x18
};
struct tagILMAP;
enum tagMEMPOOL { MP_HEAP = 0 };
enum RDRFUNCTYPE { RDR_NORMAL = 0 };                    // else the returned value's address is on the stack

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYMBOL *symbol;                                  // 0x04
    unsigned char kind;                                 // 0x08
    unsigned char flags;                                // 0x09
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char allocationFlags;                      // 0x0e, 1: from the heap
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    int operandFlags;                                   // 0x1c, 0x40: a parameter
    unsigned short line;                                // 0x20
    unsigned short field_22;

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static void Free(Tuple *);
    static void FreeList(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void UnlinkSrc(Tuple *, Tuple *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
private:
    static void *operator new(unsigned size, tagMEMPOOL pool);
    static void operator delete(void *, tagMEMPOOL) {}
};
class OpTuple : public Tuple {
public:
    int field_24[3];
    Tuple *src;                                         // 0x30
};
class SymTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym;                                        // 0x24
    int field_28;
    __forceinline SymTuple() : Tuple(2) {}
};
class EntryTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_24;
    tagFUNC *function;                                  // 0x28
    Tuple *parameters;                                  // 0x2c
    int field_30;
    __forceinline EntryTuple() : Tuple(0x17) {}
};
struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *head;                                        // 0x04, a block; the tuples come after it
    Tuple *tail;                                        // 0x08
    int field_c;
    Tuple *list;                                        // 0x10
};
enum { NODE_END_OF_PARAMETERS = 0x4c };
struct tagNODE {
    int op;                                             // 0x00
    int field_4[9];
    tagSYMBOL *symbol;                                  // 0x28
};
struct tagILTREE : tagNODE {};

unsigned long MapOpcode(unsigned long);
char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma function(memset)
int MscHasStructParam(int attributes, TupleType type, unsigned long size);
Tuple *RdrGetEntrySymbol(tagTUPSTACK **);
tagTUPSTACK *RdrNewTupStack();
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
extern const unsigned long SymExtractOpcode[];

// The parts of <vector> and <deque> it uses, by hand: every one of them is inlined here, as the profile of the original
// decided. An iterator knows its container through the container's proxy block.
template<int Pool, class T> class UTCPoolAllocator {};
namespace std {
class __declspec(dllimport) _Lockit {
public:
    explicit _Lockit(int kind);
    ~_Lockit();
private:
    int lock;
};
template<class T, class A> class vector {
    T *first, *last, *end;
public:
    void clear();                                       // the original calls it
};
struct ContainerBase;
struct ContainerProxy {
    const ContainerBase *container;
    void *firstIterator;
};
struct ContainerBase {
    ContainerProxy *proxy;
};
struct IteratorBase {
    ContainerProxy *proxy;
    void *nextIterator;
    __forceinline IteratorBase() : proxy(0), nextIterator(0) {}
    __forceinline IteratorBase(const IteratorBase &other) : proxy(0), nextIterator(0) { *this = other; }
    __forceinline IteratorBase &operator=(const IteratorBase &other)
    {
        if (proxy == other.proxy) {
        } else if (other.proxy) {
            Adopt(other.proxy->container);
        } else {
            _Lockit lock(3);
            proxy = 0;
        }
        return *this;
    }
    __forceinline void Adopt(const ContainerBase *container)
    {
        if (!container) {
            _Lockit lock(3);
            proxy = 0;
        } else {
            proxy = container->proxy;
        }
    }
    __forceinline const ContainerBase *Container() const { return proxy ? proxy->container : 0; }
};
template<class T, class A> class deque : public ContainerBase {
    enum { BLOCK = 4 };
    T **map;
    unsigned mapSize, offset, size;                     // the map's size is a power of two
    struct Iterator : IteratorBase {
        unsigned offset;
        __forceinline Iterator(unsigned at, const ContainerBase *owner) { Adopt(owner); offset = at; }
        __forceinline Iterator(const Iterator &other) : IteratorBase(other), offset(other.offset) {}
        __forceinline Iterator operator-(int count) const
        {
            Iterator moved = *this;
            return moved -= count;
        }
        __forceinline Iterator &operator-=(int count) { offset -= count; return *this; }
        __forceinline T &operator*() const
        {
            const deque *owner = (const deque *)Container();
            unsigned at = offset;
            unsigned mask = owner->mapSize - 1;
            _ReadWriteBarrier();                        // this and the __assume: the mask is the first operand of the &
            unsigned block = at / BLOCK;
            __assume(block < 0x40000000);
            block = mask & block;
            return owner->map[block][at % BLOCK];
        }
    };
public:
    __forceinline bool empty() const { return size == 0; }
    __forceinline T &back() { return *(Iterator(size + offset, this) - 1); }
    __forceinline void pop_back()
    {
        if (!empty() && --size == 0)
            offset = 0;
    }
};
}
class ILReader {
    std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> > bytes;  // 0x00
    std::deque<tagILTREE *, UTCPoolAllocator<8, tagILTREE *> > unread;      // 0x0c, expressions put back
    tagILTREE *RdrReadNextILExpression();
public:
    __forceinline tagILTREE *Next()
    {
        if (unread.empty()) {
            bytes.clear();
            RdrReadNextILExpression();
        }
        tagILTREE *node = unread.back();
        unread.pop_back();
        return node;
    }
};
struct ReaderState {                                    // names count from the start of the thread's block
    char field_8[0x7cc - 8];
    Tuple *freeEntryTuples;                             // 0x7cc
    char field_7d0[0xdca0 - 0x7d0];
    unsigned pointerType;                               // 0xdca0, a TupleType
    char field_dca4[0xdcbc - 0xdca4];
    unsigned short line;                                // 0xdcbc
    char field_dcbe[0x108dc - 0xdcbe];
    ILReader *reader;                                   // 0x108dc
    char field_108e0[8];
    tagTUPSTACK *freeStacks;                            // 0x108e8
};
struct ThreadState {
    char field_0[8];
    ReaderState state;
};
__declspec(thread) ThreadState tls_0;

// Bodies the link needs to see: p2type (in short) does not read its last two arguments.
__declspec(noinline) TupleType p2type(unsigned base, unsigned long size, unsigned short, unsigned short)
{
    TupleType type;
    type.bits = (size & 0xfff) | base << 12;
    return type;
}
// Invented: a second caller.
unsigned TypeBits(unsigned base, unsigned long size) { return p2type(base, size, 1, 1).bits; }

static __forceinline int HasStructParam(tagSYMBOL *symbol)
{
    unsigned long size = symbol->size;
    unsigned base = symbol->baseType;
    int attributes = symbol->attributes;
    return MscHasStructParam(attributes, p2type(base, size, 0, 0), size);
}
// RdrTupStackPop, inlined: the only tuple of the top entry, whose own memory goes to the free list.
static __forceinline Tuple *Pop(tagTUPSTACK **stack)
{
    tagTUPSTACK *top = *stack;
    Tuple *tuple = top->head->next;
    if (tuple)
        tuple->prev = 0;
    Tuple *list = top->list;
    *stack = top->next;
    if (list)
        Tuple::FreeList(list);
    top->head->next = 0;
    top->tail = top->head;
    top->next = tls_0.state.freeStacks;
    tls_0.state.freeStacks = top;
    return tuple;
}
// The real one is in entry_symbol.cpp: the link sees that it does not keep the address it is given.
__declspec(noinline) Tuple *RdrGetEntrySymbol(tagTUPSTACK **stack)
{
    Tuple *entry = Pop(stack);
    if (entry->kind >= 12) {
        Tuple *src = ((OpTuple *)entry)->src;
        Tuple::UnlinkSrc(entry, src);
        Tuple::Free(entry->next);
        Tuple::Free(entry);
        entry = src;
    }
    return entry;
}
static __forceinline Tuple *MakeEntry(tagFUNC *func)
{
    Tuple *p = tls_0.state.freeEntryTuples;
    if (!p) {
        p = (Tuple *)getmem(MP_HEAP, sizeof(EntryTuple));
    } else {
        tls_0.state.freeEntryTuples = p->next;
        memset(p, 0, sizeof(EntryTuple));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    EntryTuple *t = (EntryTuple *)p;
    t->EntryTuple::EntryTuple();
    t->opcode = 0x592;
    t->function = func;
    unsigned line = tls_0.state.line;
    __assume(t != 0);
    t->line = line;
    return t;
}
__forceinline Tuple *Tuple::MakeSym(unsigned long op, TupleType type, tagSYM *sym)
{
    SymTuple *t = new (MP_HEAP) SymTuple;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->sym = sym;
    return t;
}
static __forceinline Tuple *MakeParameter(tagSYMBOL *symbol)
{
    tagSYM *sym = SymMakeUserVar(symbol);
    return Tuple::MakeSym(SymExtractOpcode[sym->kind], sym->type, sym);
}
static __forceinline unsigned short SizeOf(unsigned type) { return type & 0xfff; }

// @ 0x100bed50 open 91% layout: with a profile (counts: the loops not rotated, rare branches away), frame align pad, swap 46 and the registers of the iterators forced, 94% and the frame is right; what is left then is the block order, the registers after the loop, and `returned = 0`, which the original makes in ecx and stores (ours stores the constant). RdrGetEntrySymbol has its body here so that a lock can share the slot of `stack`.
void RdrEntry(tagILMAP *, tagFUNC *func, tagTUPSTACK **pstack, tagNODE *, RDRFUNCTYPE kind)
{
    tagTUPSTACK *stack = *pstack;
    Tuple *returned;
    Tuple *symbol;
    if (kind) {
        returned = Pop(&stack);
        symbol = RdrGetEntrySymbol(&stack);
    } else {
        symbol = RdrGetEntrySymbol(&stack);
        returned = 0;
    }
    Tuple *made = MakeEntry(func);
    Tuple::Free(symbol);
    tagTUPSTACK *top = RdrNewTupStack();
    // RdrTupStackPush, inlined.
    Tuple *last = made;
    Tuple *tail = top->tail;
    Tuple *after = tail->next;
    tail->next = last;
    last->prev = tail;
    if (after) {
        Tuple *p = last;
        while (Tuple *next = p->next)
            p = next;
        p->next = after;
        after->prev = p;
    }
    for (;;) {
        _ReadWriteBarrier();
        Tuple *following = last->next;
        if (!following)
            break;
        last = following;
    }
    top->tail = last;
    top->next = stack;
    for (;;) {
        tagNODE *node = tls_0.state.reader->Next();
        if (!node || node->op == NODE_END_OF_PARAMETERS)
            break;
        EntryTuple *entry = (EntryTuple *)top->head->next;
        Tuple *parameter;
        if (entry->parameters) {
            parameter = MakeParameter(node->symbol);
            Tuple::InsertListAfter(parameter, entry->parameters, 0);
            entry->parameters = parameter;
        } else {
            entry->parameters = parameter = MakeParameter(node->symbol);
        }
        entry->parameters->operandFlags |= 0x40;
    }
    if (HasStructParam(func->symbol)) {
        tagSYMBOL *made = newnametab(func->symtab, 3, SizeOf(tls_0.state.pointerType), 3, MP_HEAP, 4, 0x100, 0);
        made->field_63 = 1;
        func->returnParameter = made;
        made->attributes &= ~0x2000;
        SymMakeUserVar(made);
    }
    if (returned) {
        EntryTuple *entry = (EntryTuple *)top->head->next;
        if (entry->parameters)
            Tuple::InsertListAfter(returned, entry->parameters, 0);
        entry->parameters = returned;
        returned->operandFlags |= 0x40;
        ((SymTuple *)returned)->sym->flags |= 1;
    }
    *pstack = top;
}
