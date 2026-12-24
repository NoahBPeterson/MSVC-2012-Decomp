// build: ltcg
// Vectoriser: turn the conditional at the start of a loop body into a bound of the loop.
//
// A loop whose body starts with a test of its own counter against an invariant gets min(bound, invariant) as its bound,
// computed before the loop, and a branch around the loop for the case that nothing is left. The test in the body goes
// away, and the uses of the counter are renamed.
#include "accessors.h"

struct tagFUNC;
struct tagSYMBOL;
struct tagBLOCK;
class Tuple;

enum TyBaseType { TYPE_INT = 2 };
enum TyFEAlign { ALIGN_DEFAULT = 0xfff };
enum tagMEMPOOL { POOL_FUNCTION = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagSYM {
    char field_0[8];
    unsigned char storage;                          // 0x08
    char field_9[3];
    tagSYM *base;                                   // 0x0c
    char field_10[8];
    void *field_18;                                 // 0x18
    char field_1c[4];
    int number;                                     // 0x20
};

#pragma pack(push, 1)
struct BranchTarget {
    char field_0[0x37];
    Tuple *label;                                   // 0x37
};
#pragma pack(pop)

// A branch's condition setter: the leaf of the list that names the compare.
struct SetterRef {
    char field_0[0x10];
    Tuple *instr;                                   // 0x10
};

struct ProbeData {
    char field_0[0x15];
    unsigned char condition;                        // 0x15
    char field_16[0x3a];
};

// The loop's record behind Tuple::loop.
struct LoopInfo {
    char field_0[8];
    Tuple *entryTest;                               // 0x08
    char field_c[4];
    Tuple *lower;                                   // 0x10
    Tuple *upper;                                   // 0x14
    Tuple *bound;                                   // 0x18
    Tuple *limit;                                   // 0x1c
    Tuple *iv;                                      // 0x20
    Tuple *firstMarker;                             // 0x24
    char field_28[4];
    Tuple *endMarker;                               // 0x2c
    char field_30[9];
    unsigned char condition;                        // 0x39
    char field_3a[2];
    TupleType type;                                 // 0x3c
    char field_40[0x38];
    Tuple *origin;                                  // 0x78
    char field_7c[0x3c];
    ProbeData *probe;                               // 0xb8
};

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };         // 0x18
    unsigned operandFlags;                          // 0x1c
    int line;                                       // 0x20
    union { tagSYM *sym; BranchTarget *target; };   // 0x24
    union { tagBLOCK *labelBlock; ProbeData *probe; };  // 0x28
    tagBLOCK *block;                                // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    union { LoopInfo *loop; SetterRef *setters; };  // 0x3c

    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void RemoveBranch(Tuple *t);
    static void Unlink(Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *now);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *dst, Tuple *a, Tuple *b, InsertFn insert,
                             Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, InsertFn insert, Tuple *where);
    static Tuple *MakeTmpCompare(unsigned long op, TupleType type, Tuple *a, Tuple *b, InsertFn insert, Tuple *where);
    static Tuple *MakeBranch(unsigned long op, unsigned char cond, Tuple *label, Tuple *dst, Tuple *setter,
                             InsertFn insert, Tuple *where);
};

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    struct tagARC *incoming;                        // 0x08
    char field_c[0x10];
    Tuple *marker;                                  // 0x1c
    Tuple *last;                                    // 0x20
};

struct TLSSTATE {
    char field_0[0x10734];
    int field_10734;
};
// The thread's block. It is defined here, not only declared: this file's own link then puts it at 0, as in the original.
struct ThreadBlock {
    char field_0[8];
    TLSSTATE state;                                 // 0x08
};
__declspec(thread) ThreadBlock tls_0;

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
};
__declspec(noinline) int FgInArcCount(tagBLOCK *block)
{
    int count = 0;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIn)
        count++;
    return count;
}
char *getmem(unsigned pool, unsigned bytes);
void VNF_CopyDebugTagsAndRegion(Tuple *to, Tuple *from);

// Bodies of callees (they stand in tuple/search.cpp and globlopt): the caller relies on the registers they leave alone.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & 1)
            return t;
    return 0;
}

// Stands in for tupleType/init.cpp, whose body reads only base and size: the original still passes the alignment. With a
// body here c2 knows that the address of the type is not kept.
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign align)
{
    bits = (size & 0xfff) | (base << 12) | (align << 20);
}
// Another caller, with other arguments: without one the link passes no constants.
unsigned OtherType(TyBaseType base, unsigned short bytes, TyFEAlign align) { return TupleType(base, bytes, align).bits; }

#define IS_CONDBR(t) ((t)->setters || (t)->opcode == 0x54d || \
    ((unsigned)(t)->opcode > 0x5bb && (unsigned)(t)->opcode < 0x71d && (t)->opcode != 0x627 && (t)->opcode != 0x63f && \
     (t)->opcode != 0x6ae && (t)->opcode != 0x6af))

CHECKED_READ(ud_link)
CHECKED_READ(next)
CHECKED_READ(src)
CHECKED_READ(sym)
CHECKED_READ(loop)
CHECKED_READ(iv)
CHECKED_READ(field_18)

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The mask is kept in a local and returned, so that the compiler leaves the `and`.
static __forceinline int SymMask(Tuple *t)
{
    int mask = (1 << KindOf(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char ConditionOf(LoopInfo *info)
{
    unsigned char condition = info->condition;
    __assume(info != 0);
    return condition;
}
CHECKED_READ(last)
CHECKED_READ(block)
CHECKED_READ(opcode)
// The byte is loaded into a register before the test, as in the original. A volatile read would do that too, but c2 then
// takes the local `made` to be in use at that read and keeps its stack slot to itself.
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)
static __forceinline unsigned char LoadKind(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadBarrier();
    return kind;
}

// Whether the leaf is a counter that a loop defines.
#define IS_LOOP_IV(t) (SymMask(t) && !(SymMask(t) && Read_field_18(Read_sym(t))) && Read_ud_link(t) && \
    Read_ud_link(Read_ud_link(t)) && KindOf(Read_ud_link(Read_ud_link(t))) == 0x1f && \
    Read_ud_link(t) == Read_iv(Read_loop(Read_ud_link(Read_ud_link(t)))))

// @ 0x101afdf0 forced 0,1,2,10,11,12,13,14,15,16,17,18,19,28,29,30,31,32,33,34,35,36,39,40,41,42,43,44,45,46,48,49,50,51,52,54,55,56,57,58,47,53/3,4,5,6,7,8,9,20,21,22,23,24,25,26,27,37,38
void VECT_SimplifyLoopBodyIf(tagFUNC *, Tuple *loop, Tuple *step, Tuple *exit)
{
    LoopInfo *info = loop->loop;
    Tuple *first = Tuple::FindNextInstr(info->firstMarker);
    if (!first)
        return;
    Tuple *branch = first->block->last->prev;
    if (LoadKind(branch) != 0x11 || !IS_CONDBR(branch) || (branch->flags & 8))
        return;
    Tuple *compare = branch->setters->instr;
    unsigned char loopCondition = ConditionOf(info);
    unsigned char condition = branch->condition & 0x1f;
    if (loopCondition != 5)
        return;

    tagSYM *sym;
    Tuple *other;
    if (IS_LOOP_IV(Read_src(compare))) {
        sym = Read_sym(Read_src(compare));
        other = Read_next(Read_src(compare));
        if (condition != 6)
            return;
    } else if (IS_LOOP_IV(Read_next(Read_src(compare)))) {
        sym = Read_sym(Read_next(Read_src(compare)));
        other = Read_src(compare);
        if (condition != 5)
            return;
    } else {
        return;
    }
    if (info->iv->sym->base->number != sym->base->number)
        return;
    if (Tuple::CmpLeafs(other, info->upper))
        return;
    Tuple *label = branch->src->target->label;
    if (FgInArcCount(label->labelBlock) > 2)
        return;
    if (Tuple::FindNextLabelOrInstr(label))
        return;
    if (SymMask(step) && step->sym->storage == 3)
        return;
    if (step->kind != 2)
        return;

    Tuple *test = loop->loop->entryTest;
    Tuple *where = test->next;
    Tuple *count = test->dst;
    loop->loop->entryTest = Tuple::MakeBinary(0x52d, count->type, count, count,
        Tuple::Copy(loop->loop->limit, POOL_FUNCTION), Tuple::InsertBefore, where);

    Tuple *after = exit->prev->prev;
    TupleType made(TYPE_INT, loop->loop->type.bits & 0xfff, ALIGN_DEFAULT);
    TupleType type = made;
    Tuple *bound = Tuple::ChangeLeafType(Tuple::Copy(loop->loop->bound, POOL_FUNCTION), type);
    Tuple *lower = Tuple::ChangeLeafType(Tuple::Copy(loop->loop->lower, POOL_FUNCTION), type);
    Tuple *sum = Tuple::MakeTmpBinary(0x52e, type, lower, Tuple::MakeIntConst(type, 2), Tuple::InsertBefore, where);
    Tuple *setter = Tuple::MakeTmpCompare(0x53d, type, bound, sum->dst, Tuple::InsertBefore, where);
    VNF_CopyDebugTagsAndRegion(setter, loop->loop->origin);
    Tuple *skip = Tuple::MakeBranch(0x546, 3, after, setter->dst, setter, Tuple::InsertBefore, where);
    skip->src->next->operandFlags |= 0x4000;
    VNF_CopyDebugTagsAndRegion(skip, loop->loop->origin);

    TLSSTATE *state = &tls_0.state;
    __assume(state != 0);
    if (state->field_10734 == 2 && loop->loop->probe) {
        skip->probe = (ProbeData *)getmem(0, sizeof(ProbeData));
        *skip->probe = *loop->loop->probe;
        ProbeData *probe = skip->probe;
        probe->condition = skip->condition & 0x1f;
    }
    Tuple::RemoveBranch(branch);
    Tuple::Unlink(compare);

    Tuple *iv = loop->loop->iv;
    Tuple *tmp = Tuple::MakeTmpVar(iv->type);
    tagBLOCK *end = loop->loop->endMarker->labelBlock;
    tagBLOCK *block = loop->loop->firstMarker->labelBlock;
    while (block != end) {
        for (Tuple *ins = block->marker->next; ins != block->last; ins = ins->next) {
            if (!(ins->flags & 1))
                continue;
            Tuple *leaf = ins->src;
            int pass = 0;
            for (;;) {
                if (!leaf) {
                    if (pass++)
                        break;
                    leaf = ins->dst;
                    if (!leaf)
                        break;
                }
                Tuple *next = leaf->next;
                if (!Tuple::CmpLeafs(leaf, iv)) {
                    TupleType old = leaf->type;
                    Tuple *replaced = Tuple::ReplaceSrc(ins, leaf, tmp);
                    Tuple::ChangeLeafType(replaced, old);
                }
                leaf = next;
            }
        }
        if (KindOf(Read_ud_link(Read_last(block))) == 0x1f)
            block = Read_next(Read_ud_link(Read_last(block)))->labelBlock;
        else
            block = block->next;
    }
    LoopInfo *result = loop->loop;
    result->iv = Tuple::Copy(tmp, POOL_FUNCTION);
    loop->dst = Tuple::Copy(tmp, POOL_FUNCTION);
}
