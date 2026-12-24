// Vectoriser: writes the number of elements of the chosen vector width into the loop's recorded instructions.
class Tuple;

// The parts of the library's list that the loop below uses. The original inlined all of them but `!=`, which it calls:
// that one is only declared here.
namespace std {
template <class T> struct _List_simple_types { typedef T value_type; };
template <class Types> class _List_val {
public:
    struct _Node {
        _Node *_Next;
        _Node *_Prev;
        typename Types::value_type _Myval;
    };
    _Node *_Myhead;
    unsigned _Mysize;
};
template <class List> class _List_const_iterator {
public:
    typename List::_Node *_Ptr;
    __forceinline _List_const_iterator(typename List::_Node *node) : _Ptr(node) {}
    bool operator!=(const _List_const_iterator &) const;
};
template <class List> class _List_iterator : public _List_const_iterator<List> {
public:
    __forceinline _List_iterator(typename List::_Node *node) : _List_const_iterator<List>(node) {}
    __forceinline Tuple *&operator*() const { return _Ptr->_Myval; }
    __forceinline _List_iterator &operator++() { _Ptr = _Ptr->_Next; return *this; }
    // Compares a copy, so that the walk itself can stay in a register, as in the original.
    __forceinline bool operator!=(const _List_const_iterator<List> &other) const
    {
        _List_const_iterator<List> here(_Ptr);
        return here != other;
    }
};
}
typedef std::_List_val<std::_List_simple_types<Tuple *> > TupleListVal;
struct TupleList : TupleListVal {
    typedef std::_List_iterator<TupleListVal> iterator;
    __forceinline iterator begin() { return iterator(_Myhead->_Next); }
    __forceinline iterator end() { return iterator(_Myhead); }
};

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct LoopInfo {
    char field_0[0xe0];
    TupleList *steps;               // 0xe0
};

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    char field_14[0x14];
    __int64 value;                  // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;
    int field_38;
    LoopInfo *loop;                 // 0x3c
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *ReplaceSrc(Tuple *instr, Tuple *old, Tuple *leaf);
};

int VECT_GetOperationWidth(Tuple *, unsigned, int);

// The constant operand of each recorded instruction is the size of its element; it becomes the operation's width.
// @ 0x101eab50 forced counts entry=1000 bi@17.0=0:0:0 fill; speed off; frame align pad; reg second ecx; corder _end$2707 < _here$2805; reg head eax
void sub_101eab50(Tuple *loop, int width)
{
    TupleListVal::_Node *head = loop->loop->steps->_Myhead;
    TupleList::iterator end(head);
    for (TupleList::iterator it(head->_Next); it != end; ++it) {
        Tuple *instr = *it;
        Tuple *size = instr->src;
        Tuple *second = size->next;
        if (size->kind != 7)
            size = second;
        __int64 value = size->value;
        Tuple::ReplaceSrc(instr, size,
                          Tuple::MakeIntConst(size->type, VECT_GetOperationWidth(loop, (unsigned)value, width / 8)));
    }
}
