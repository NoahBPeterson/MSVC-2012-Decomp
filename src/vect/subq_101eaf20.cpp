// Vectoriser: after a parallel loop body was split off into a function of its own, give that function its symbols.
// The iterator comparison has its body here; every other callee is only declared.
// build: ltcg
template <int Pool, class T> class UTCPoolAllocator;     // the compiler's pool allocator

namespace std {
template <class T> struct _Simple_types {};
template <class Val> class _String_val : public _Simple_types<char> {};

// The base of the list iterators: a pointer to a node, and the comparisons (one body for all of them in the program).
template <class Val> class _String_const_iterator {
public:
    // The body is here because the original knows that it changes neither iterator.
    __declspec(noinline) bool operator!=(const _String_const_iterator &other) const { return _Ptr != other._Ptr; }
    void *_Ptr;                                         // 0x00
};

// The list, as far as this function uses it.
template <class T, class A> class list {
public:
    struct _Node {
        _Node *_Next;                                   // 0x00
        _Node *_Prev;                                   // 0x04
        T _Myval;                                       // 0x08
    };
    class iterator : public _String_const_iterator<_String_val<_Simple_types<char> > > {
    public:
        __forceinline iterator(_Node *node) { _Ptr = node; }
        __forceinline T &operator*() const { return static_cast<_Node *>(_Ptr)->_Myval; }
        __forceinline iterator &operator++() { _Ptr = static_cast<_Node *>(_Ptr)->_Next; return *this; }
    };
    __forceinline iterator begin() { return iterator(_Myhead->_Next); }
    __forceinline iterator end() { return iterator(_Myhead); }
    _Node *_Myhead;                                     // 0x00: the node end() points at
    unsigned _Mysize;                                   // 0x04
};
}

struct SymAux {
    char pad_0[4];
    void *field_4;
};

// A symbol of the program.
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x28];
    unsigned long key;                                  // 0x28, its number in the bit vectors
    char pad_2c[0x36 - 0x2c];
    unsigned char field_36;                             // 0x36
    char pad_37[0x62 - 0x37];
    unsigned short field_62;                            // 0x62, of a function: the number of its parameters
    char pad_64[0xb2 - 0x64];
    SymAux *field_b2;                                   // 0xb2
};
#pragma pack(pop)

// A symbol as the optimizer holds it.
struct tagSYM {
    char pad_0[4];
    tagSYMBOL *symbol;                                  // 0x04
    char pad_8[0x40 - 8];
    tagSYM *field_40;                                   // 0x40
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[2];
    int pad_10;
    int pad_14;
    int pad_18;
    unsigned operandFlags;
    unsigned short pad_20;
    unsigned short symbolTag;
    int pad_24;
    tagSYMBOL *symbol;                                  // 0x28, of a 0x59e tuple
    Tuple *parameters;
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *MakeSymSimple(tagSYM *sym);
};

struct tagBV {
    void *nodes;
};

struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0;
    unsigned bits1;
};

struct tagSYMTAB;

struct TagBlock {
    char pad_0[0x1c];
    Tuple *marker;
};

struct TagFlowGraph {
    TagBlock *first;
    TagBlock *last;
};

struct tagSYMLIST {
    tagSYMLIST *next;                                   // 0x00
    tagSYMBOL *symbol;                                  // 0x04
};

struct SymListOuter {
    char pad_0[4];
    tagSYMLIST *field_4;
    char pad_8[4];
    SymListOuter *field_c;
};

struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    TagFlowGraph *graph;
    char pad_c[0xc];
    tagSYMTAB *symbols;
    char pad_1c[0x28 - 0x1c];
    SymListOuter *field_28;
};

struct GlobalFlags {
    char pad_0[0x394];
    unsigned field_394;
};

struct TlsBlock {
    char pad_a0[0x850 - 0xa0];
    GlobalFlags *field_850;
    char pad_854[0x11534 - 0x854];
    void *field_11534;                                  // the symbol table new symbols go to
};
extern __declspec(thread) TlsBlock tls_a0;

typedef std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> > SymList;

unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFree(tagBV *bv);
tagSYMLIST *__fastcall SsrRemoveFromSymList(tagSYMBOL *symbol, tagSYMLIST **list);
tagSYMBOL *__fastcall symtablook(tagSYMTAB *tab, unsigned long key);
void __fastcall symmove(tagSYMBOL *symbol, tagSYMTAB *from, tagSYMTAB *to);
void __fastcall SymFree(tagSYM *sym);
void __fastcall VNF_SimpleDeadStores(tagFUNC *func);

// @ 0x101eaf20 forced speed off; counts entry=0 bi@117.0=0:0:0 bi@153.0=0:0:0 fill; frame align pad; reg t514 ecx
void __fastcall Vectorize_PAR_OutlineAfterSplitSym(tagFUNC *func1, tagFUNC *func2, tagSYM *symA, tagSYM *symB,
                                                   SymList &list, tagBV *bv)
{
    tagSYM *equivB = symB->field_40;
    tagSYM *equivA = symA->field_40;
    void *savedSymtab = tls_a0.field_11534;
    tls_a0.field_11534 = func2->symbol->field_b2->field_4;

    Tuple *entry = Tuple::FindNext(func2->graph->first->marker, 0x17);
    Tuple *leafB = Tuple::MakeSymSimple(equivB);
    leafB->next = entry->parameters;
    entry->parameters = leafB;
    leafB->operandFlags |= 0x40;
    Tuple *leafA = Tuple::MakeSymSimple(equivA);
    leafA->next = entry->parameters;
    entry->parameters = leafA;
    leafA->operandFlags |= 0x40;

    func2->symbol->field_62 += 2;
    VNF_SimpleDeadStores(func2);

    tagSBVNEXTPOS pos;
    tagBV *next = bv;
    unsigned long bit;
    while ((bit = SbvNextEx(next, &pos)) != (unsigned long)-1) {
        tagSYMBOL *symbol = symtablook(func1->symbols, bit);
        symmove(symbol, func1->symbols, func2->symbols);
        next = 0;
    }

    if ((tls_a0.field_850->field_394 & 0x1000) != 0 && bv->nodes && func1->field_28) {
        for (SymListOuter *outer = func1->field_28; outer; outer = outer->field_c) {
            tagSYMLIST *cur = outer->field_4;
            while (cur) {
                tagSYMBOL *symbol = cur->symbol;
                cur = cur->next;
                if (!(symbol->field_36 & 0x20) && SbvTestBit(bv, symbol->key))
                    SsrRemoveFromSymList(symbol, &outer->field_4);
            }
        }
    }

    SbvFree(bv);
    for (Tuple *t = func2->graph->first->marker; t; t = t->next) {
        if (t->opcode == 0x59e && func1)
            symmove(t->symbol, func1->symbols, func2->symbols);
        if (t->flags & 1)
            t->symbolTag = 0;
    }

    symmove(equivA->symbol, func1->symbols, func2->symbols);
    symmove(equivB->symbol, func1->symbols, func2->symbols);
    for (SymList::iterator it = list.begin(), end = list.end(); it != end; ++it)
        symmove((*it)->symbol, func1->symbols, func2->symbols);

    tls_a0.field_11534 = savedSymtab;
    SymFree(symB);
    SymFree(symA);
    for (SymList::iterator it = list.begin(), end = list.end(); it != end; ++it)
        SymFree(*it);
}
