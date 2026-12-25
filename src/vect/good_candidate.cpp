// Vectoriser: decide whether a loop is a good vectorisation candidate.
// build: ltcg
#include "vect.h"
#include "flowblocks.h"
#include "accessors.h"
#include "pool.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

// The map from symbol number to access, as far as this file uses it: names and declarations are the library's.
// The original link kept one operator!= for the iterators of all containers.
namespace std {
template<class T> struct less;
template<class T, class V> struct _Tree_node;
template<class T> struct _Tree_simple_types { typedef _Tree_node<T, void *> *NodePtr; };
template<class V> class _Tree_val {
public:
    typename V::NodePtr head;
    unsigned size;
};
template<class M> class _Tree_const_iterator {
public:
    void *node;
    __forceinline _Tree_const_iterator(void *p) : node(p) {}
    bool operator!=(const _Tree_const_iterator &other) const;
};
template<class M> class _Tree_iterator : public _Tree_const_iterator<M> {
public:
    __forceinline _Tree_iterator(void *p) : _Tree_const_iterator<M>(p) {}
};
template<class K, class T, class P, class A, bool Multi> class _Tmap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
};
template<class Traits> class _Tree : public _Tree_val<_Tree_simple_types<typename Traits::value_type> > {
public:
    typedef _Tree_iterator<_Tree_val<_Tree_simple_types<typename Traits::value_type> > > iterator;
    iterator find(const typename Traits::key_type &key);
    __forceinline iterator end() { return iterator(this->head); }
};
}

typedef std::pair<Tuple *, Tuple *> TuplePair;
typedef std::_Tree<std::_Tmap_traits<int, TuplePair, std::less<int>,
                                     UTCPoolAllocator<33, std::pair<int, TuplePair> >, false> > AccessMap;

// TupleType as an argument by value; the copy is in line in the original.
class TypeArg {
    unsigned bits;
public:
    explicit __forceinline TypeArg(unsigned type) : bits(type) {}
    __forceinline TypeArg(const TypeArg &other) : bits(other.bits) {}
};

// The reasons a loop is turned down. The numbers are the original's, the names are guesses.
enum LUR_ANALYSIS_RESULT {
    LOOP_HAS_CALL = 0x42,
    LOOP_ACCESS_FLAGGED = 0x44,
    LOOP_ACCESS_NO_SUBSCRIPT = 0x45,
    LOOP_ACCESS_NOT_VECTORIZABLE = 0x48,
    LOOP_IS_EMPTY = 0x49,
    LOOP_ONLY_FILLS = 0x4b,
    LOOP_STEP_NOT_ONE = 0x4c,
    LOOP_NOT_COUNTED = 0x4d,
    LOOP_TOO_SHORT = 0x4e,
    LOOP_IV_TOO_NARROW = 0x50,
    LOOP_IV_IS_FLOAT = 0x52,
    LOOP_REJECTED = 0x56,
    LOOP_BAD_STATEMENT = 0x3b,
    LOOP_OPTION_OFF = 0x58,
    LOOP_WIDE_IV = 0x5b
};

class VectorizerDiagnosticManager {
public:
    void QueueVectorizationDiagnostic(Tuple *loop, LUR_ANALYSIS_RESULT reason);
};

struct GlobalOptions {
    char pad_0[0x398];
    unsigned flags;                             // 0x398
};

struct ThreadState {
    char pad_a0[0x850 - 0xa0];
    GlobalOptions *options;                     // 0x0850
    char pad_854[0xf5b0 - 0x854];
    VectorizerDiagnosticManager *diagnostics;   // 0xf5b0
    char pad_f5b4[0x10];
    AccessMap *accesses;                        // 0xf5c4
};
extern __declspec(thread) ThreadState tls_a0;

struct tagSYM {
    char pad_0[0x18];
    Tuple *def;                                 // 0x18
    char pad_1c[4];
    int id;                                     // 0x20
};

// The record of a loop, where this function reads it.
struct LoopRecord {
    Tuple *lower;                               // 0x00
    Tuple *upper;                               // 0x04
    char pad_8[0x14];
    Tuple *stride;                              // 0x1c
    Tuple *iv;                                  // 0x20
    Tuple *firstMarker;                         // 0x24
    int field_28;
    Tuple *endMarker;                           // 0x2c
    char pad_30[8];
    bool counted;                               // 0x38
    unsigned char condition;                    // 0x39
    char pad_3a[0x14];
    bool rejected;                              // 0x4e
    char pad_4f[0x51];
    TupleType type;                             // 0xa0
    char pad_a4[0xf];
    bool field_b3;                              // 0xb3
    char pad_b4[0x30];
    bool exactMultiple;                         // 0xe4
};

struct AccessInfo {
    char pad_0[0xc];
    Tuple *stored;                              // 0x0c
    char pad_10[0x20];
    bool contiguous;                            // 0x30
};

extern const TupleType g_103f38ac, g_103f38b0, g_103f38b4;

__int64 __fastcall sub_100ae740(__int64 value, TypeArg type);                   // Tuple::FixIval
bool __fastcall VECT_IsMemoryOperation(Tuple *t);
bool __fastcall VECT_KilledInLoop(Tuple *loop, Tuple *t);
bool __fastcall VECT_VectorizeMemoryAccess(Tuple *t, Tuple *loop, bool *contiguous);
bool __fastcall VNF_IsAllowableStmtFormIntrinsic(Tuple *t);

CHECKED_READ(kind)
CHECKED_READ(accesses)

struct SizedType {
    unsigned short size : 12;
};
struct ConstLeaf {
    char pad_0[0x28];
    __int64 value;                              // 0x28
};

static __forceinline LoopRecord *RecordOf(Tuple *loop) { return (LoopRecord *)loop->field_3c; }
static __forceinline AccessInfo *AccessOf(Tuple *t)
{
    AccessInfo *info = (AccessInfo *)t->field_14;
    _ReadWriteBarrier();
    return info;
}
static __forceinline tagBLOCK *BlockOf(Tuple *marker) { return (tagBLOCK *)marker->field_28; }
static __forceinline __int64 ConstValue(Tuple *t) { return ((ConstLeaf *)t)->value; }
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline bool IsConst(Tuple *t) { return KindOf(t) == 7; }
// The original reads these fields again at every use.
static __forceinline unsigned BaseOf(LoopRecord *info)
{
    _ReadWriteBarrier();
    return info->type.bits & 0x1f000;
}
static __forceinline Tuple *LowerOf(LoopRecord *info) { _ReadWriteBarrier(); return info->lower; }
static __forceinline Tuple *UpperOf(LoopRecord *info) { _ReadWriteBarrier(); return info->upper; }
static __forceinline Tuple *StrideOf(LoopRecord *info) { _ReadWriteBarrier(); return info->stride; }
static __forceinline unsigned char ConditionOf(LoopRecord *info) { _ReadWriteBarrier(); return info->condition; }
static __forceinline unsigned short SizeOf(LoopRecord *info)
{
    _ReadWriteBarrier();
    return *(unsigned short *)&info->type & 0xfff;
}
static __forceinline int InMask(int bit, int mask)
{
    mask &= bit;
    if (!mask)
        return 0;
    return mask;
}

// Two callees with their bodies (from fgopt/equivtype.cpp and vect/address.cpp): the link sees that the first stores
// nothing (the loop's record stays in a register over the calls) and that the second leaves edx alone (`last` does).
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}
__declspec(noinline) bool __fastcall VECT_IsMemoryOperation(Tuple *t)
{
    if (t->opcode == 0x512)
        return true;
    if (t->opcode == 0x510 && t->dst->kind == 6)
        return true;
    return false;
}
static __forceinline bool Report(Tuple *loop, LUR_ANALYSIS_RESULT reason)
{
    tls_a0.diagnostics->QueueVectorizationDiagnostic(loop, reason);
    return false;
}

// @ 0x10163320 forced 0,9,10,12,15,17,18,19,20,22,24,29,30,32,33,34,36,52,53,54,55,56,76,92,78,94,79,80,96,105,81,4,5,6,1,7,8,106,97,37,38,39,40,41,42,43,44,45,46,91,86,87,88,90,58,59,65,66,67,68,98,48,60,61,62,82,49,50,72,73,83,63,14,69,70,71,95,51,74,99,100,101,108,109,84,107,89,102,103,104,110,111,93,77,113,114,57,112,25,28,11,3,13,31,16/2,26,27,21,23,35,64,75,47,85; speed off; counts entry=1000000000 fill L51=1/4 L53=1/9 L54=99/1 L57#1=1000/10 L59#1=1000/2 L59#2=100/1 v@7=1:10,0:5,2:1
bool __fastcall VECT_LoopIsGoodCandidate(Tuple *loop, int vectorBits)
{
    int accesses = 0;
    int others = 0;
    bool onlyFills = false;

    if (!loop)
        return false;
    LoopRecord *info = RecordOf(loop);
    if (info->rejected)
        return Report(loop, LOOP_REJECTED);
    if (!info->counted)
        return Report(loop, LOOP_NOT_COUNTED);
    if (!(tls_a0.options->flags & 0x8000))
        return Report(loop, LOOP_OPTION_OFF);
    // Compute the induction type address separately for each test, as in the original.
    if (TupleType::EquivType(RecordOf(loop)->type, g_103f38ac)
        || TupleType::EquivType(RecordOf(loop)->type, g_103f38b0)
        || TupleType::EquivType(RecordOf(loop)->type, g_103f38b4))
        return Report(loop, LOOP_IV_TOO_NARROW);
    if ((BaseOf(info) == 0xc000 && SizeOf(info) <= 0x10) || (BaseOf(info) == 0xd000 && SizeOf(info) <= 0x10)
        || (BaseOf(info) == 0xe000 && SizeOf(info) <= 0x10))
        return Report(loop, LOOP_IV_TOO_NARROW);
    if (BaseOf(info) == 0x6000 || BaseOf(info) == 0x7000)
        return Report(loop, LOOP_IV_IS_FLOAT);
    if (!IsConst(StrideOf(info)) || ConstValue(StrideOf(info)) != 1)
        return Report(loop, LOOP_STEP_NOT_ONE);
    if ((tls_a0.options->flags & 0x40) && SizeOf(info) > 4)
        return Report(loop, LOOP_WIDE_IV);

    if (IsConst(LowerOf(info)) && IsConst(UpperOf(info))) {
        _ReadWriteBarrier();
        __int64 lower = ConstValue(info->lower);
        __int64 upper = ConstValue(info->upper);
        TypeArg type(info->iv->type.bits);
        if (sub_100ae740(upper, type) < sub_100ae740(lower, type))
            return Report(loop, LOOP_TOO_SHORT);
        int count = (int)upper - (int)lower;
        info = RecordOf(loop);
        if (ConditionOf(info) == 5 || ConditionOf(info) == 6)
            count++;
        int lanes = vectorBits / 8 / (int)((SizedType *)&info->type)->size;
        bool whole = lanes > 0 && count % lanes == 0;
        if (count <= 0 || (count < 12 && !whole))
            return Report(loop, LOOP_TOO_SHORT);
        if (count < 12)
            info->exactMultiple = true;
    }

    tagBLOCK *next;
    tagBLOCK *end = BlockOf(RecordOf(loop)->endMarker);
    for (tagBLOCK *block = BlockOf(RecordOf(loop)->firstMarker); block != end; block = next) {
        Tuple *last = block->last;
        for (Tuple *t = block->marker->next; t != last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            unsigned char kind = t->kind;
            if (kind == 0xe)
                return Report(loop, LOOP_HAS_CALL);
            if (kind == 0x12 && !VNF_IsAllowableStmtFormIntrinsic(t))
                return Report(loop, LOOP_BAD_STATEMENT);
            // The original loads `kind` again here for a test that is gone: both ways did the same, and c2 merged them
            // after it had given out the registers. Which kind is a guess: the seven tried all give this, 0xe and 0x12 do not.
            bool memory;
            if (kind == 0x11)
                memory = VECT_IsMemoryOperation(t);
            else
                memory = VECT_IsMemoryOperation(t);
            if (!memory) {
                if (!t->field_14) {
                    unsigned base = (t->type.bits >> 12) & 0x1f;
                    if (base == 5) {
                        switch (t->opcode) {
                        case 0x52e:
                        case 0x534:
                            others++;
                        }
                    } else if (((1 << base) & 0x1e) && t->opcode == 0x52e) {
                        others++;
                    }
                }
                continue;
            }
            accesses++;
            if (t->opcode == 0x512 && InMask(1 << Read_kind(t->dst), 6) && t->dst->sym->def) {
                int id = t->dst->sym->id;
                if (Read_accesses(&tls_a0)->find(id) != Read_accesses(&tls_a0)->end())
                    continue;
            }
            AccessInfo *access = AccessOf(t);
            if (!access)
                return Report(loop, LOOP_ACCESS_NO_SUBSCRIPT);
            if (RecordOf(loop)->field_b3)
                return Report(loop, LOOP_ACCESS_FLAGGED);
            bool contiguous;
            if (!VECT_VectorizeMemoryAccess(t, loop, &contiguous))
                return Report(loop, LOOP_ACCESS_NOT_VECTORIZABLE);
            if (t->opcode == 0x510 && t->src->kind == 7) {
                AccessInfo *fill = AccessOf(t);
                if (!fill->contiguous && !VECT_KilledInLoop(loop, fill->stored))
                    onlyFills = true;
            }
        }
        if (last->prev->kind == 0x1f)
            next = BlockOf(last->prev->next);
        else
            next = block->next;
    }

    if (accesses == 0 && others == 0)
        return Report(loop, LOOP_IS_EMPTY);
    if (onlyFills && accesses == 1 && others == 0)
        return Report(loop, LOOP_ONLY_FILLS);
    return true;
}
