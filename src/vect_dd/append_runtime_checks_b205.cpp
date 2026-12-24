// build: ltcg /Ob1 /EHs-c-
// vect_dd.obj: writes the run-time overlap checks in front of a loop, one pair of address ranges at a time.

// The parts of the C++ library's containers that the function uses. They are written out here because the small
// members have to be __forceinline: a build with profile counts inlines no other kind. The bodies of the larger
// members are stand-ins: the link reads from them that the address of an argument is not kept.
template <int Pool, class T> class UTCPoolAllocator;
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class T> struct less;
template <class T> struct _Simple_types;
template <class T> struct _List_simple_types;
template <class T> struct _Tree_simple_types;
template <class Types> class _Vector_val;
template <class Types> class _List_val;
template <class Types> class _Tree_val;

template <class T> class _Vector_val<_Simple_types<T> > { public: typedef T *Pointer; };
template <class T> class _List_val<_List_simple_types<T> > {
public:
    struct Node { Node *_Next, *_Prev; T _Myval; };
    typedef Node *Pointer;
};
template <class T> class _Tree_val<_Tree_simple_types<T> > {
public:
    struct Node { Node *_Left, *_Parent, *_Right; char _Color, _Isnil; T _Myval; };
    typedef Node *Pointer;
};

// The original calls operator!=; the link shares one body between all of them.
template <class Val> class _Vector_const_iterator {
public:
    typename Val::Pointer _Ptr;
    __forceinline _Vector_const_iterator(typename Val::Pointer p) : _Ptr(p) {}
    __declspec(noinline) bool operator!=(const _Vector_const_iterator &other) const { return _Ptr != other._Ptr; }
};
template <class Val> class _List_const_iterator {
public:
    typename Val::Pointer _Ptr;
    __forceinline _List_const_iterator(typename Val::Pointer p) : _Ptr(p) {}
    __declspec(noinline) bool operator!=(const _List_const_iterator &other) const { return _Ptr != other._Ptr; }
};
template <class Val> class _Tree_const_iterator {
public:
    typename Val::Pointer _Ptr;
    __forceinline _Tree_const_iterator(typename Val::Pointer p) : _Ptr(p) {}
    __declspec(noinline) bool operator!=(const _Tree_const_iterator &other) const { return _Ptr != other._Ptr; }
};
template <class Val> class _Vector_iterator : public _Vector_const_iterator<Val> {
public:
    __forceinline _Vector_iterator(typename Val::Pointer p) : _Vector_const_iterator<Val>(p) {}
    __forceinline _Vector_iterator &operator++() { ++this->_Ptr; return *this; }
};
template <class Val> class _List_iterator : public _List_const_iterator<Val> {
public:
    __forceinline _List_iterator(typename Val::Pointer p) : _List_const_iterator<Val>(p) {}
    __forceinline _List_iterator &operator++() { this->_Ptr = this->_Ptr->_Next; return *this; }
};
template <class Val> class _Tree_iterator : public _Tree_const_iterator<Val> {
public:
    __forceinline _Tree_iterator(typename Val::Pointer p) : _Tree_const_iterator<Val>(p) {}
};

template <class T, class Alloc> class list {
public:
    typedef _List_iterator<_List_val<_List_simple_types<T> > > iterator;
    typename _List_val<_List_simple_types<T> >::Pointer _Myhead;
    __forceinline iterator begin() { return iterator(_Myhead->_Next); }
    __forceinline iterator end() { return iterator(_Myhead); }
};
template <class Key, class T, class Less, class Alloc, bool Multi> class _Tmap_traits {
public:
    typedef Key KeyType;
    typedef _Tree_val<_Tree_simple_types<pair<Key const, T> > > Val;
};
template <class Traits> class _Tree {
public:
    typedef _Tree_iterator<typename Traits::Val> iterator;
    typename Traits::Val::Pointer _Myhead;
    __forceinline iterator end() { return iterator(_Myhead); }
    __declspec(noinline) iterator find(typename Traits::KeyType const &key)
    {
        typename Traits::Val::Pointer node = _Myhead->_Parent;
        while (!node->_Isnil && node->_Myval.first != key)
            node = node->_Myval.first < key ? node->_Right : node->_Left;
        return iterator(node);
    }
protected:
    typename Traits::Val::Pointer _Insert(typename Traits::KeyType key);
};
template <class Key, class T, class Less, class Alloc> class map : public _Tree<_Tmap_traits<Key, T, Less, Alloc, false> > {
public:
    __declspec(noinline) T &operator[](Key const &key)
    {
        iterator found = this->find(key);
        if (found._Ptr == this->_Myhead)
            found._Ptr = this->_Insert(key);
        return found._Ptr->_Myval.second;
    }
};
template <class T, class Alloc> class vector {
public:
    typedef _Vector_iterator<_Vector_val<_Simple_types<T> > > iterator;
    T *_Myfirst, *_Mylast, *_Myend;
    __forceinline vector() { _Myfirst = 0; _Mylast = 0; _Myend = 0; }
    __forceinline ~vector() { _Tidy(); }
    __forceinline iterator begin() { return iterator(_Myfirst); }
    __forceinline iterator end() { return iterator(_Mylast); }
    __declspec(noinline) void push_back(T const &value)
    {
        if (_Mylast == _Myend)
            _Reserve(1);
        *_Mylast++ = value;
    }
protected:
    void _Reserve(unsigned count);
    void _Tidy();
};
}

class Tuple;
struct tagSYMBOL;
struct tagPROBEINFO;
struct tagFUNC;

enum TyBaseType { TY_SIGNED = 1, TY_POINTER = 2 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum POGOBRANCHTYPE { PogoBranchDefault, PogoBranchTaken, PogoBranchNotTaken, PogoBranchOther };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;                                  // bits 0..11 the size in bytes, 12..16 the base type
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align = TY_ALIGN_DEFAULT) { Init(base, size, align); }
    __forceinline explicit TupleType(unsigned b) : bits(b) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

// The third argument is not used, so the whole-program link passes whatever ecx holds.
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}

// A second caller, so that the link does not take the base type for a constant.
__declspec(noinline) void SetSignedType(TupleType *type, unsigned short size) { *type = TupleType(TY_SIGNED, size); }

// Its body is here because the link sees that it changes neither type: the original keeps both in registers.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

struct tagBLOCK {
    char field_0[0xd0];
    __int64 count;                                  // 0xd0
};

struct tagPROBEINFO {
    char field_0[0x16];
    unsigned short flags;                           // 0x16
    char field_18[8];
    __int64 taken;                                  // 0x20
    __int64 count;                                  // 0x28
};

struct LoopInfo;
class Tuple {
public:
    typedef void (*Inserter)(Tuple *, Tuple *);
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;
    unsigned operandFlags;                          // 0x1c
    int field_20, field_24, field_28, field_2c;
    Tuple *src, *dst;                               // 0x30, 0x34
    int field_38;
    LoopInfo *loop;                                 // 0x3c

    static Tuple *FindPrevOpcode(Tuple *, unsigned long);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Inserter, Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Inserter, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Inserter, Tuple *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, Inserter, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Inserter, Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static void InsertBefore(Tuple *, Tuple *);
    static tagBLOCK *FindBlock(Tuple *);
};

struct LoopInfo {
    Tuple *lower;
    char field_4[0x10];
    Tuple *upper;                                   // 0x14
    char field_18[8];
    Tuple *iv;                                      // 0x20
    char field_24[0x15];
    unsigned char condition;                        // 0x39
    char field_3a[0x1e];
    Tuple *start;                                   // 0x58
    char field_5c[0x66];
    bool hasRuntimeChecks;                          // 0xc2
};

struct Coefficient {
    Coefficient *next;
    Tuple *iv;
    Tuple *addend;
    Tuple *symbol;                                  // 0x0c
    Tuple *factor;
    Tuple *invariant;
    unsigned char field_18;
    signed char symbolSign;                         // 0x19
};

struct SortedReference {
    int field_0, field_4;
    Tuple *reference;                               // 0x08
};

struct tagDDSortedReferences {
    SortedReference *first;
    Tuple *base;                                    // 0x04
};

typedef std::pair<tagDDSortedReferences *, tagDDSortedReferences *> DDRefPair;
typedef std::list<DDRefPair, UTCPoolAllocator<33, DDRefPair> > DDRefList;
typedef std::pair<int, int> OffsetRange;
typedef std::map<tagDDSortedReferences *, OffsetRange, std::less<tagDDSortedReferences *>,
                 UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, OffsetRange> > > DDRefRangeMap;
typedef std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
                 UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> > > DDRefCoeffMap;

struct DDRuntimeChecks {
    DDRefList *pairs;
    DDRefRangeMap *ranges;
    DDRefCoeffMap *coefficients;
};

typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;

class DataDependence {
public:
    static bool DD_AppendRuntimeChecks(tagFUNC *, Tuple *, Tuple *, DDRuntimeChecks *);
};

tagSYMBOL *newlabel();
tagBLOCK *VNF_InsertStmtBlock(tagFUNC *, tagBLOCK *, Tuple *);
tagPROBEINFO *PogoSetBranchInfo(Tuple *, POGOBRANCHTYPE, unsigned);
void PogoSetBranchProb(Tuple *);

// The thread's block. It is defined here so that the file's own link puts it at 0.
struct CompilerState {
    char field_0[0x10734];
    int pogoMode;                                   // 2: the profile is being used
};
struct ThreadBlock {
    char field_0[8];
    CompilerState state;
};
__declspec(thread) ThreadBlock tls_0;

// The original reads the condition for each comparison; the marker's `cse` line keeps the two reads apart.
static __forceinline bool IsCondition(LoopInfo *info, unsigned char c)
{
    __assume(info != 0);
    return info->condition == c;
}

static __forceinline Tuple *UseOperand(Tuple *leaf)
{
    Tuple *use = Tuple::UseLeaf(leaf);
    use->operandFlags &= ~0x40;
    return use;
}

static __forceinline Tuple *Converted(Tuple *leaf, TupleType type)
{
    return Tuple::ChangeLeafType(UseOperand(leaf), type);
}

// result = base + (index -/+ offset +/- symbol) * size, as instructions before `where`.
static __forceinline Tuple *MakeAddress(unsigned long opcode, Tuple *index, Tuple *offset, Tuple *symbol, bool negative,
                                        Tuple *size, Tuple *base, const TupleType &indexType,
                                        const TupleType &pointerType, Tuple *where)
{
    Tuple *result = Tuple::MakeTmpVar(pointerType);
    Tuple *t = Tuple::MakeTmpBinary(opcode, indexType, index, offset, Tuple::InsertBefore, where);
    if (symbol)
        t = Tuple::MakeTmpBinary(negative ? 0x52d : 0x52c, indexType, t->dst, symbol, Tuple::InsertBefore, where);
    if (!TupleType::EquivType(t->type, pointerType))
        t = Tuple::MakeTmpUnary(0x514, pointerType, t->dst, Tuple::InsertBefore, where);
    t = Tuple::MakeTmpBinary(0x52e, pointerType, size, t->dst, Tuple::InsertBefore, where);
    Tuple::MakeBinary(0x52c, pointerType, result, base, t->dst, Tuple::InsertBefore, where);
    return result;
}

// @ 0x101681f0 forced 0,1,2,37,38,52,3,39,40,4,41,42,5,7,9,10,11,12,13,14,15,17,18,19,21,22,23,25,26,27,29,30,31,32,36,53,54/6,8,43,44,55,45,46,56,16,20,24,28,33,34,47,48,49,50,57,51,35; counts entry=1000 fill bi@25.0=0:0:0 bi@401.0=0:0:0; speed off; cse L14#2 off; order 1 3 < 2
bool DataDependence::DD_AppendRuntimeChecks(tagFUNC *func, Tuple *loop, Tuple *scalarLoop, DDRuntimeChecks *checks)
{
    bool added = false;
    TupleVector branches;
    Tuple *where = Tuple::FindPrevOpcode(loop->loop->start, 0x535);
    // The copy keeps `it` itself in a register: only a copy's address goes to operator!=.
    for (DDRefList::iterator it = checks->pairs->begin(), end = checks->pairs->end(); DDRefList::iterator(it) != end;
         ++it) {
        DDRefPair pair = it._Ptr->_Myval;
        tagDDSortedReferences *a = pair.first;
        tagDDSortedReferences *b = pair.second;
        Tuple *lower = Tuple::Copy(loop->loop->lower, MEMPOOL_DEFAULT);
        Tuple *upper = Tuple::Copy(loop->loop->upper, MEMPOOL_DEFAULT);
        LoopInfo *info = loop->loop;
        if (!IsCondition(info, 5) && !IsCondition(info, 6)) {
            TupleType type(upper->type.bits);
            Tuple *last = Tuple::MakeTmpVar(type);
            upper = Tuple::MakeBinary(0x52d, type, last, upper, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore,
                                      where)->dst;
        }
        Tuple *baseA = pair.first->base;
        Tuple *baseB = pair.second->base;
        int sizeA = pair.first->first->reference->type.Size();
        int sizeB = pair.second->first->reference->type.Size();
        int lowA = (*checks->ranges)[a].first;
        int highA = (*checks->ranges)[a].second;
        int lowB = (*checks->ranges)[b].first;
        int highB = (*checks->ranges)[b].second;

        Tuple *symbolA = 0;
        bool negativeA = false;
        DDRefCoeffMap *coefficients = checks->coefficients;
        DDRefCoeffMap::iterator foundA = coefficients->find(a);
        if (foundA != coefficients->end()) {
            Coefficient *c = foundA._Ptr->_Myval.second;
            symbolA = c->symbol;
            if (c->symbolSign == -1)
                negativeA = true;
        }
        Tuple *symbolB = 0;
        bool negativeB = false;
        DDRefCoeffMap::iterator foundB = coefficients->find(b);
        if (foundB != coefficients->end()) {
            Coefficient *c = foundB._Ptr->_Myval.second;
            symbolB = c->symbol;
            if (c->symbolSign == -1)
                negativeB = true;
        }

        TupleType indexType(loop->loop->iv->type.bits);
        TupleType pointerType(TY_POINTER, baseA->type.Size());
        Tuple *lowConstA = Tuple::MakeIntConst(indexType, lowA);
        Tuple *highConstA = Tuple::MakeIntConst(indexType, highA);
        Tuple *lowConstB = Tuple::MakeIntConst(indexType, lowB);
        Tuple *highConstB = Tuple::MakeIntConst(indexType, highB);
        Tuple *sizeConstA = Tuple::MakeIntConst(pointerType, sizeA);
        Tuple *sizeConstB = Tuple::MakeIntConst(pointerType, sizeB);

        if (!TupleType::EquivType(lower->type, indexType))
            lower = Converted(lower, indexType);
        if (!TupleType::EquivType(upper->type, indexType))
            upper = Converted(upper, indexType);
        if (!TupleType::EquivType(baseA->type, pointerType))
            baseA = Converted(baseA, pointerType);
        if (!TupleType::EquivType(baseB->type, pointerType))
            baseB = Converted(baseB, pointerType);
        if (symbolA && !TupleType::EquivType(symbolA->type, indexType))
            symbolA = Converted(symbolA, indexType);
        if (symbolB && !TupleType::EquivType(symbolB->type, indexType))
            symbolB = Converted(symbolB, indexType);

        Tuple *firstA = MakeAddress(0x52d, lower, highConstA, symbolA, negativeA, sizeConstA, baseA, indexType,
                                    pointerType, where);
        Tuple *lastA = MakeAddress(0x52c, upper, lowConstA, symbolA, negativeA, sizeConstA, baseA, indexType,
                                   pointerType, where);
        Tuple *firstB = MakeAddress(0x52d, lower, highConstB, symbolB, negativeB, sizeConstB, baseB, indexType,
                                    pointerType, where);
        Tuple *lastB = MakeAddress(0x52c, upper, lowConstB, symbolB, negativeB, sizeConstB, baseB, indexType,
                                   pointerType, where);

        // A starts after B's end: no overlap. Otherwise A has to end before B starts, or the scalar loop runs.
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple *compare = Tuple::MakeTmpCompare(0x53d, pointerType, firstA, lastB, Tuple::InsertBefore, where);
        branches.push_back(Tuple::MakeBranch(0x546, 4, label, compare->dst, compare, Tuple::InsertBefore, where));
        compare = Tuple::MakeTmpCompare(0x53d, pointerType, lastA, firstB, Tuple::InsertBefore, where);
        branches.push_back(Tuple::MakeBranch(0x546, 6, scalarLoop, compare->dst, compare, Tuple::InsertBefore, where));
        Tuple::InsertBefore(where, label);
        tagBLOCK *block = VNF_InsertStmtBlock(func, Tuple::FindBlock(label), label);
        VNF_InsertStmtBlock(func, block, label->next);
        added = true;
    }
    CompilerState *state = &tls_0.state;
    __assume(state != 0);
    if (state->pogoMode == 2) {
        for (TupleVector::iterator it = branches.begin(), last = branches.end(); it != last; ++it) {
            Tuple *branch = *it._Ptr;
            tagPROBEINFO *info = PogoSetBranchInfo(branch, PogoBranchOther, 0);
            tagBLOCK *block = Tuple::FindBlock(loop);
            info->count = block->count;
            info->flags |= 0x10;
            info->taken = info->count > 0 ? 1 : 0;
            PogoSetBranchProb(branch);
        }
    }
    loop->loop->hasRuntimeChecks = added;
    return added;
}
