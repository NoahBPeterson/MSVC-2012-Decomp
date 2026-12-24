// build: ltcg
// Before the vectoriser commits a loop: finds the scalar definitions outside the loop that its instructions read, and
// makes a vector temporary for each.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM;
struct tagBLOCK;
enum tagMEMPOOL { MEMPOOL_0 };
enum { TUPLE_IS_INSTR = 1 };            // Tuple::flags

// Tuple and TupleType as in loopinfo.h, but with members that are inlined in rare blocks too.
class TupleType {
public:
    unsigned bits;                      // bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(const volatile TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                     // 0x10
    int field_14;                       // the number of an SSA definition, above two flag bits
    Tuple *prev;                        // of an operand: its definition; of a definition: its instruction
    unsigned operandFlags;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;                        // 0x24
    union { tagBLOCK *block; tagSYM *reg; };
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    struct PromoteLoop *loop;           // 0x3c: of a loop's tuple

    static Tuple *MakeTmpVar(TupleType type);
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *start;                       // 0x1c
    Tuple *end;                         // 0x20
};

struct tagFUNC;
struct tagBV;
enum ISA_AVAILABILITY { ISA_NONE };

// Two bodies from vect/address.cpp: the caller keeps values in ecx and edx over the call.
__declspec(noinline) bool VECT_IsMemoryOperation(Tuple *t)
{
    if (t->opcode == 0x512)
        return true;
    if (t->opcode == 0x510 && t->dst->kind == 6)
        return true;
    return false;
}

__declspec(noinline) bool VECT_IsAddressInstruction(Tuple *t)
{
    if (VECT_IsMemoryOperation(t))
        return false;
    if (t->field_14)
        return true;
    return false;
}

class VectorOpcodeTable {
public:
    bool exists(unsigned long key, TupleType type, int width, ISA_AVAILABILITY &isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;
extern const unsigned long RegAttrib[];

bool VECT_ScalarIsInvariantUserVar(Tuple *leaf, Tuple *loop);
bool VECT_CgMdUseSetIntrinsic(Tuple *instr, Tuple *leaf);
TupleType VECT_CgVectorizeType(TupleType type, int width, TupleType *element);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);

struct tagBV {
    void *head;
    unsigned char pool;
};

// The parts of <xtree> that the public names need: vect/promote_callback_b163.cpp has the same ones.
template<int Pool, class T> class UTCPoolAllocator {};
namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
    __forceinline pair(const A &a, const B &b) : first(a), second(b) {}
};
template<class T> struct less {};
template<class T> struct _Simple_types {};
template<class T> class _String_val {};
template<class Val> class _String_const_iterator {
public:
    void *node;
    bool operator==(const _String_const_iterator &) const;
};
template<class V> struct _Tree_simple_types {};
template<class T> class _Tree_val {};
template<class Tree> class _Tree_iterator : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    __forceinline _Tree_iterator(void *n) { node = n; }
};
template<class K, class T, class P, class A, bool M> class _Tmap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
};
template<class Traits> class _Tree {
public:
    typedef _Tree_iterator<_Tree_val<_Tree_simple_types<typename Traits::value_type> > > iterator;
    void *head;
    __forceinline iterator end() { return iterator(head); }
    iterator find(const typename Traits::key_type &key);
    template<class V> pair<iterator, bool> insert(V &&value);
};
template<class K, class T, class P, class A> class map : public _Tree<_Tmap_traits<K, T, P, A, false> > {};
}
typedef std::pair<Tuple *, Tuple *> TuplePair;
typedef std::pair<int, TuplePair> NumberedPair;
typedef std::map<int, TuplePair, std::less<int>, UTCPoolAllocator<33, NumberedPair> > PromoteMap;
template<int Pool, class T> T *Allocate();

__declspec(thread) struct ThreadBlock {
    char field_0[0xf5c8];
    PromoteMap *byVersion;          // 0xf5c8
    PromoteMap *forSet;             // 0xf5cc
    tagBV *promoted;                // 0xf5d0
} tls_0;

struct PromoteLoop {
    char field_0[0x20];
    Tuple *iv;                      // 0x20
    Tuple *first;
    int field_28;
    Tuple *last;                    // 0x2c
    char field_30[0x30];
    tagBV *field_60;
    tagBV *field_64;
};

struct SymbolInfo {
    char field_0[0x20];
    int number;
};

struct tagSYM {
    char field_0[8];
    unsigned char regClass;         // 0x08
    char field_9[3];
    SymbolInfo *root;               // 0x0c
    char field_10[8];
    Tuple *def;                     // 0x18
    int field_1c;
    int number;                     // 0x20
};

#define READ_THEN_CHECK(name, field) \
    template<class T> static __forceinline auto name(T *p) -> decltype(p->field) \
    { \
        auto value = p->field; \
        __assume(p != 0); \
        return value; \
    }
READ_THEN_CHECK(KindOf, kind)
READ_THEN_CHECK(DefinitionOf, def)
READ_THEN_CHECK(LoopOf, loop)

// The instruction of a definition.
static __forceinline Tuple *InstructionOf(Tuple *definition)
{
    Tuple *instruction = definition->prev;
    __assume(definition != 0);
    return instruction;
}

static __forceinline tagBLOCK *BlockOf(Tuple *label) { return label->block; }

// The block after `block` in a loop; an inner loop's tuple at the end of the block leads to the block behind it.
static __forceinline tagBLOCK *NextBlock(tagBLOCK *block)
{
    if (block->end->prev->kind == 0x1f)
        return BlockOf(block->end->prev->next);
    return block->next;
}

// Is an operand of this kind one of these? 6: a symbol or register.
static __forceinline int IsKindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool HasDefinition(Tuple *leaf, unsigned char kind)
{
    return IsKindIn(kind, 6) && DefinitionOf(leaf->sym);
}

// Each use loads the member again.
static __forceinline Tuple *InstructionAgain(Tuple *definition) { return *(Tuple *volatile *)&definition->prev; }

static __forceinline bool IsInductionVariable(Tuple *leaf)
{
    Tuple *setter;
    return IsKindIn(KindOf(leaf), 6) && !HasDefinition(leaf, KindOf(leaf)) && (setter = leaf->prev) != 0 && InstructionAgain(setter) &&
           KindOf(InstructionOf(setter)) == 0x1f && setter == LoopOf(InstructionAgain(setter))->iv;
}

static __forceinline bool IsSpecialRegister(Tuple *leaf, unsigned char kind)
{
    return kind == 1 && leaf->reg && leaf->reg->regClass == 1 && (RegAttrib[leaf->reg->number] & 4);
}

static __forceinline bool IsWide(TupleType &type) { return type.BaseType() == 6 || type.BaseType() == 7; }

// @ 0x101749d0 forced 0,1,4,5,11,6,7,8,10,2,3~,12,13,14,15,16,17,18,24,25,26,27,28,20,21,22,23,29,30,31,32,39,40,41,44,45,46,47,48,49,50,51,19,56,57,52,58,54,55,42,43,53,9/33,34,35,36,37,38; speed off; conv ?exists@VectorOpcodeTable@@QBE_NKVTupleType@@HAAW4ISA_AVAILABILITY@@@Z dead=0; recalc k6#1 off; prio _map$1 last; reg t939 ecx; reg s1075 eax; frame align pad; counts entry=1000 @53=1 @54=9 @29=1 @30=99 @37=1 @38=3 @117=9 @118=1 @61=1 @62=99 fill
void VECT_ScalarPromote_BeforeCommit(tagFUNC *, Tuple *loop, int width, ISA_AVAILABILITY &isa)
{
    tls_0.byVersion = Allocate<33, PromoteMap>();
    tls_0.forSet = Allocate<33, PromoteMap>();
    tagBV *set = BvAllocPbv((tagMEMPOOL)33);
    set->pool = 33;
    tls_0.promoted = set;
    _ReadWriteBarrier();                // the store comes before the reads below

    PromoteLoop *info = LoopOf(loop);
    tagBLOCK *end = BlockOf(info->last);
    for (tagBLOCK *block = BlockOf(info->first); block != end; block = NextBlock(block)) {
        for (Tuple *t = block->start->next; t != block->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR) || t->opcode == 0x529 || VECT_IsAddressInstruction(t))
                continue;
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                if (KindOf(leaf) != 2)
                    continue;
                // Each test gets the kind from a load of its own, as accessors do it; c2 merges them only after it has
                // looked for common shifts. They stand before the reads of InstructionAgain, which would part them.
                unsigned char kindOfDefined = KindOf(leaf), kindOfSymbol = KindOf(leaf);
                unsigned char kindOfOther = KindOf(leaf), kindOfRegister = KindOf(leaf);
                if (IsInductionVariable(leaf) || HasDefinition(leaf, kindOfDefined))
                    continue;
                if (!IsKindIn(kindOfSymbol, 6) && !IsKindIn(kindOfOther, 0x60))
                    continue;
                if (IsSpecialRegister(leaf, kindOfRegister))
                    continue;
                Tuple *def = leaf->prev;
                if (!def || !(def->field_14 & ~3) || !def->prev)
                    continue;
                if (!vectorOpcodeTable.exists(0x56b, leaf->type, width, isa))
                    continue;
                TupleType type = leaf->type;
                if (IsWide(type) || IsWide(def->type))
                    continue;
                bool invariant = VECT_ScalarIsInvariantUserVar(leaf, loop);
                tagSYM *sym = leaf->sym;
                PromoteLoop *sets = LoopOf(loop);
                bool inFirst = SbvTestBit(sets->field_60, sym->root->number) != 0;
                bool inSecond = SbvTestBit(sets->field_64, sym->root->number) != 0;
                if (!invariant && (inFirst || inSecond))
                    continue;
                unsigned version = (unsigned)def->field_14 >> 2;
                int key = version;                // what find() is given the address of
                PromoteMap *map = VECT_CgMdUseSetIntrinsic(t, leaf) ? tls_0.forSet : tls_0.byVersion;
                if (map->find(key) == map->end()) {
                    TupleType vector = VECT_CgVectorizeType((const volatile TupleType &)type, width, 0);
                    Tuple *value = Tuple::MakeTmpVar(vector);
                    map->insert(NumberedPair(version, TuplePair(def, value)));
                    SbvSetBit(tls_0.promoted, version);
                }
            }
        }
    }
}
