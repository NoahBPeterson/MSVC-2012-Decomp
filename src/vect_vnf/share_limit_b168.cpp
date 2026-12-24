// build: ltcg
// vect_vnf.obj: when the guard in front of a loop and the test at its bottom compute the same value, compute it once
// in front of the guard. It has no public name.
#include <intrin.h>

struct tagSYM;
struct tagBLOCK;
struct tagFUNC;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// Its own class: Copy takes a tagMEMPOOL, which the shared header declares as int.
class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14: the SSA definition number above two flags
    union { Tuple *prev; Tuple *ud_link; };         // 0x18
    int field_1c;
    int field_20;
    tagSYM *sym;                                    // 0x24
    int field_28;                                   // 0x28: with the next, a constant's value
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    int field_3c;                                   // 0x3c

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static int CmpInstrs(Tuple *a, Tuple *b);
    void set_ssa_DefNo(unsigned value);
};

enum { KIND_CBRANCH = 0x11, OPCODE_ASSIGN = 0x510 };

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                                  // 0x1c
    Tuple *end;                                     // 0x20
};
struct BlockEdge {
    char field_0[8];
    tagBLOCK *block;                                // 0x08
};
struct LoopEntry {
    char field_0[8];
    BlockEdge *edge;                                // 0x08
};
struct tagLOOP {
    char field_0[0x10];
    LoopEntry *guard;                               // 0x10
    tagBLOCK *header;                               // 0x14
    tagBLOCK *latch;                                // 0x18
};
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;                              // 0x18
};
struct CondSetter {
    char field_0[0x10];
    Tuple *instr;                                   // 0x10
};

void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
unsigned SsaAddForwardEdge();
int LurInvariantTree(tagLOOP *, Tuple *, int);
void SymPromoteTmpvar(tagSYM *, int);
void SduRemoveTree(Tuple *);

// The body of Tuple::set_ssa_DefNo (tupleGetSet/operands.cpp): it leaves ecx alone, and the caller uses that.
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (value << 2) | (field_14 & 3);
}

static __forceinline bool IsUnconditionalOp(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline bool HasCondition(Tuple *t)
{
    unsigned op;
    return t->field_3c || (op = t->opcode) == 0x54d || (op > 0x5bb && !IsUnconditionalOp(op));
}

// Is the tuple a register or symbol leaf?
static __forceinline int LeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *CopyUse(Tuple *def)
{
    Tuple *use = Tuple::Copy(def, MEMPOOL_DEFAULT);
    use->field_14 &= ~3;
    use->set_ssa_DefNo(0);
    use->ud_link = def;
    return use;
}

// @ 0x10079580 forced 0,1,9,10,18,19,20,33,34,35,21,22,23,24,25,29,31,32,26,27,28,30/2,3,4,5,6,7,8,11,12,13,14,15,16,17; spill k0x71d; reg k0x54d ebx; reg k0x5bb edi; reg _branch$1 edx
void __fastcall sub_10079580(tagLOOP *loop)
{
    Tuple *branch = loop->latch->end->prev;
    if (branch->kind != KIND_CBRANCH || !HasCondition(branch))
        return;
    Tuple *test = ((CondSetter *)branch->field_3c)->instr;
    Tuple *guard = loop->guard->edge->block->end->prev;
    if (guard->kind != KIND_CBRANCH || !HasCondition(guard))
        return;
    Tuple *guardTest = guard->prev;
    SsaRemoveAllUses(test);
    Tuple *next;
    for (Tuple *s = test->src; s; s = next) {
        next = s->next;
        if (!LeafMask(s) || !s->sym->definition)
            continue;
        if (!LurInvariantTree(loop, s, 0))
            continue;
        SsaRemoveAllUses(guardTest);
        Tuple *shared = 0;
        bool found = false;
        Tuple *nextLeaf;
        for (Tuple *g = guardTest->src; g; g = nextLeaf) {
            nextLeaf = g->next;
            tagSYM *sym;
            if (!LeafMask(g) || !(sym = g->sym)->definition)
                continue;
            _ReadWriteBarrier();                    // the original reads the definition again
            if (!Tuple::CmpInstrs(sym->definition, s->sym->definition)) {
                found = true;
                shared = Tuple::MakeTmpVar(g->type);
                SymPromoteTmpvar(shared->sym, 1);
                Tuple *assign = Tuple::MakeUnary(OPCODE_ASSIGN, g->type, shared, g, Tuple::InsertBefore, guardTest);
                unsigned edge = SsaAddForwardEdge();
                shared->field_14 = (shared->field_14 & ~1) | 2;
                shared->set_ssa_DefNo(edge);
                shared->ud_link = assign;
                SsaAddAllUses(assign);
                Tuple::ReplaceSrc(guardTest, g, CopyUse(shared));
                break;
            }
        }
        SsaAddAllUses(guardTest);
        if (found) {
            SduRemoveTree(s->sym->definition);
            Tuple::ReplaceSrc(test, s, CopyUse(shared));
        }
    }
    SsaAddAllUses(test);
}
