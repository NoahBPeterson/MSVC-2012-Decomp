// fgopt.obj functions of 17.00.61030, reconstructed from the disassembly.
// build: ltcg /EHs-c-
#include <stddef.h>
#include <map>
#include <vector>
#include "pool.h"

struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; unsigned short group; };   // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44

    static Tuple *__fastcall FindPrevOpcode(Tuple *, unsigned long);
    static Tuple *__fastcall FindNextOpcode(Tuple *, unsigned long);
    static Tuple *__fastcall FindPrev(Tuple *, unsigned char);
    static Tuple *__fastcall FindPrevInstr(Tuple *);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *);
    static Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                                       void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                                         void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall MakePragma(unsigned long);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
    static void __fastcall MoveBefore(Tuple *, Tuple *);
    static int __fastcall CmpLeafs(Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
};

tagSYMBOL *__fastcall newlabel();
extern TupleType g_103e7358;

// The searches of tuple.obj: with their bodies here the build knows that they leave ecx and edx alone.
__declspec(noinline) Tuple *__fastcall Tuple::FindPrevOpcode(Tuple *t, unsigned long opcode)
{
    for (t = t->prev; t; t = t->prev)
        if (t->opcode == opcode)
            return t;
    return 0;
}

__declspec(noinline) Tuple *__fastcall Tuple::FindNextOpcode(Tuple *t, unsigned long opcode)
{
    for (t = t->next; t; t = t->next)
        if (t->opcode == opcode)
            return t;
    return 0;
}

// The other callers of FindNextOpcode search for other opcodes. One in this file keeps the link from giving the search
// only MergePath's 0x528 (vect_vnf.obj looks for the start of a loop body this way).
Tuple *__fastcall FindLoopBodyStart(Tuple *t)
{
    return Tuple::FindNextOpcode(t, 0x591);
}

// The base type of a tuple's type, and its size, read again at each use.
static __forceinline unsigned BaseType(Tuple *t)
{
    __assume(t != 0);
    return t->type.bits & 0x1f000;
}

static __forceinline unsigned short TypeSize(Tuple *t)
{
    __assume(t != 0);
    return t->type.bits & 0xfff;
}

#pragma pack(push, 1)
struct TupleSym {
    char pad_0[0x3f];
    int field_3f;                                   // 0x3f
};
#pragma pack(pop)

// The assertion keeps the result a value of its own: the original stores and tests it, also where it follows from b.
static __forceinline bool Not(bool b)
{
    bool result = !b;
    __assume(result <= 1);
    return result;
}

// @ 0x10167070 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,33,18,19,20,26,27,21,22,23,24,29,30,31,32,25/28,17; counts entry=10 bi@17.0=0:0:0 fill; speed off; corder _b$1 < _a$1
void __fastcall MergePath(Tuple *a, Tuple *b, int n, bool flag)
{
    Tuple *p = a;
    Tuple *q = b;
    Tuple *branch;

    if (n > 0) do {
        p = Tuple::FindPrevOpcode(p, 0x591);
        q = Tuple::FindPrevOpcode(q, 0x591);
        if (p->prev->opcode == 0x581) {
            q = q->prev;
            p = p->prev;
        }
        Tuple *t = p->prev;
        Tuple *next = t;
        while (next->opcode == 0x590) {
            t = next;
            next = t->prev;
            bool move = Not(flag);
            if (flag && ((TupleSym *)t->field_2c)->field_3f == 1) {
                Tuple *def = (Tuple *)t->src->type.bits;
                if (def && (def->prev->opcode == 0x510 || def->prev->opcode == 0x525)) {
                    Tuple *use = Tuple::FindNextOpcode(t, 0x528);
                    if (use && !Tuple::CmpLeafs(def->prev->dst, use->src)) {
                        def = def->prev;
                        use = Tuple::FindNextOpcode(q, 0x528);
                        Tuple::ReplaceDst(def, def->dst, use->src);
                        move = true;
                    }
                }
            }
            if (move) {
                Tuple::MoveBefore(q, t);
                q = q->prev;
            }
        }
    } while (--n);

    if (p->prev->opcode == 0x57b)
        p = p->prev;
    if (p->prev->opcode == 0x5a7)
        p = p->prev;
    if (q->prev->opcode == 0x57b)
        q = q->prev;
    if (q->prev->opcode == 0x5a7)
        q = q->prev;

    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(q, label);
    branch = Tuple::MakeBranch(0x547, 0, label, 0, 0, Tuple::InsertBefore, p);
    if (!flag)
        return;

    p = b->next;
    q = a->next;
    if (BaseType(p->src) == 0x6000 || BaseType(p->src) == 0x7000)
        Tuple::MakeMbUnary(0x525, p->type, p->src, q->src, Tuple::MakeIntConst(g_103e7358, TypeSize(q->src)),
                           Tuple::InsertBefore, branch);
    else
        Tuple::MakeUnary(0x510, p->type, p->src, q->src, Tuple::InsertBefore, branch);
    Tuple::InsertAfter(branch, Tuple::MakePragma(0x5a7));
    Tuple::InsertAfter(q, Tuple::MakePragma(0x5a8));
}

// ---- vect.obj: VECT_VectorizeMemoryAccess ----

struct MemCoefficient {
    MemCoefficient *next;                           // 0x00
    Tuple *iv;                                      // 0x04
    int field_8;                                    // 0x08
    int field_c;                                    // 0x0c
    int field_10;                                   // 0x10
    int field_14;                                   // 0x14
    unsigned char field_18;                         // 0x18
    unsigned char field_19;                         // 0x19
    unsigned char field_1a;                         // 0x1a
};

struct MemSubscript {
    MemSubscript *next;                             // 0x00
    MemCoefficient *coefficients;                    // 0x04
    Tuple *field_8;                                 // 0x08
    int field_c;                                    // 0x0c
    char pad_10[0x20];                              // 0x10
    unsigned char field_30[8];                      // 0x30
};

struct InstrHolder {
    char pad_0[0x18];
    Tuple *field_18;                                // 0x18
};

struct IvAux {
    char pad_0[0x20];
    int field_20;                                   // 0x20
};

struct ScopeA {
    char pad_0[0x20];
    struct ScopeB *field_20;                        // 0x20
};

struct ScopeB {
    char pad_0[0x24];
    struct ScopeC *field_24;                        // 0x24
};

struct ScopeC {
    char pad_0[0x20];
    int field_20;                                   // 0x20
};

static __inline bool SameInductionVariable(Tuple *loop, MemCoefficient *coef)
{
    return ((IvAux *)(unsigned)coef->iv->field_24)->field_20 ==
           ((ScopeC *)((ScopeB *)((ScopeA *)(unsigned)loop->field_3c)->field_20)->field_24)->field_20;
}

bool __fastcall VECT_VectorizeMemoryAccess(Tuple *a, Tuple *b, bool *contiguous);

// ---- fgopt.obj: FgCppDestructorMerge ----

struct DtorMapSorter {
    bool operator()(Tuple *a, Tuple *b) const;
};
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;

// Members the original calls: declared as calls, or with a body that is not inlined.
template<> void DtorVec::_Tidy();
typedef DtorMap::_Mybase DtorTree;
typedef std::_Tree_alloc<false, std::_Tree_base_types<DtorTree::value_type, DtorTree::allocator_type> > DtorTreeAlloc;
typedef DtorTree::const_iterator DtorTreeIterator;
template<> __declspec(noinline) DtorTreeAlloc::_Tree_alloc(const _Alloc &)
{
    _Myhead = _Buyheadnode();
}
template<> __declspec(noinline) bool DtorTreeIterator::operator!=(const _Myiter &other) const
{
    return !(*this == other);
}
template<> void DtorTree::_Tidy();

struct tagFLOWGRAPH {
    void *first;                                    // 0x00
    struct tagBLOCK *last;                         // 0x04
};

struct tagBLOCK {
    char pad_0[0x20];
    Tuple *branchTuple;                             // 0x20
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;                           // 0x08
    char pad_c[0xe4 - 0xc];
    int field_e4;                                   // 0xe4
};

#pragma pack(push, 1)
struct UnalignedTupleRef {
    char pad_0[0x37];
    Tuple *target;
};
#pragma pack(pop)

struct DtorA {
    char pad_0[0xc];
    struct DtorB *field_c;                          // 0x0c
};

struct DtorB {
    char pad_0[4];
    struct DtorC *field_4;                          // 0x04
};

struct DtorC {
    char pad_0[4];
    int field_4;                                    // 0x04
    char pad_8[0x34 - 8];
    unsigned char field_34;                         // 0x34
    char pad_35[0x3f - 0x35];
    unsigned char field_3f;                         // 0x3f
};

Tuple *__fastcall AddDestructorGroup(Tuple *t, DtorMap &map);
bool __fastcall CompareDestructors(Tuple *a, Tuple *b);
void __fastcall MergePath(Tuple *a, Tuple *b, int n, bool flag);

__declspec(noinline) Tuple *__fastcall Tuple::FindPrev(Tuple *t, unsigned char kind)
{
    t = t->prev;
    while (t && t->kind != kind)
        t = t->prev;
    return t;
}

// A second kind to look for keeps the link from giving the search only 0x1a (pred.obj looks for the block, 0x19).
Tuple *__fastcall FindBlockOf(Tuple *t)
{
    return Tuple::FindPrev(t, 0x19);
}

__declspec(noinline) Tuple *__fastcall Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & 1)
            return t;
    return 0;
}

// @ 0x10166760 forced 0,1,2,17,3,4,5,6,7,8,9,10,11,12,13,14,15,34,35,16,18,19,20,21,22,23,24,25,26,27,28,29,31,32,33,30; frame align on; reg _map$1 eax; reg _vec$1#1 eax; reg _operand$1 esi; reg _stmt$1 edi; reg _flag$1 dh; spill _index$1
void __fastcall FgCppDestructorMerge(tagFUNC *func)
{
    if (func->field_e4 & 0x4800000)
        return;
    DtorMap map;
    Tuple *last = func->graph->last->branchTuple;
    bool flag = Tuple::FindPrevOpcode(last, 0x528) != 0;
    Tuple *t = Tuple::FindPrev(last, 0x1a);
    if (!t)
        return;
    int index = 0;
    for (Tuple *operand = t->src; operand; operand = operand->next) {
        Tuple *instr = (Tuple *)(unsigned)operand->type.bits;
        Tuple *stmt = instr->prev;
        if (instr->opcode != 0x547)
            continue;
        Tuple *target = (Tuple *)(unsigned)instr->src->field_24;
        if (((UnalignedTupleRef *)target)->target != t)
            continue;
        if (flag) {
            Tuple *p = Tuple::FindPrevInstr(instr);
            if (!p || p->opcode != 0x528)
                return;
            Tuple *src = p->src;
            if (!((1u << src->kind) & 6))
                continue;
            DtorC *z = ((DtorA *)(unsigned)src->field_24)->field_c->field_4;
            if (!z || z->field_34 != 1 || (z->field_3f & 0xe) != 2 || z->field_4 != 0)
                continue;
            stmt = p->prev;
        }
        if (stmt->opcode != 0x5a8)
            continue;
        stmt->group = (unsigned short)index++;
        map.insert(std::make_pair(stmt, DtorVec()));
        if (AddDestructorGroup(stmt, map)->opcode != 0x5a7)
            return;
    }
    if (map.size() <= 1)
        return;
    DtorMap::iterator end = map.end();
    DtorMap::iterator it = map.begin();
    // The flags of these loops keep their tests at the top only; with the condition in the loop c2 copies it below.
    bool again = true;
    while (again) {
        again = it != end;
        if (again) {
            Tuple *key = it->first;
            DtorVec &vec = it->second;
            ++it;
            int best = 0;
            Tuple *bestKey = 0;
            DtorMap::iterator other = it;
            bool another = true;
            while (another) {
                another = other != end;
                if (another) {
                    Tuple *otherKey = other->first;
                    DtorVec &otherVec = other->second;
                    int i = 0;
                    size_t count = vec.size();
                    size_t otherCount = otherVec.size();
                    Tuple **mine = &vec[0];
                    Tuple **theirs = &otherVec[0];
                    bool more = true;
                    while (more) {
                        int n = count;
                        if (count >= otherCount)
                            n = otherCount;
                        more = i < n && CompareDestructors(mine[i], theirs[i]);
                        if (more)
                            i++;
                    }
                    if (i > best) {
                        best = i;
                        bestKey = otherKey;
                    }
                    ++other;
                }
            }
            if (best > 0)
                MergePath(key, bestKey, best, flag);
        }
    }
}
