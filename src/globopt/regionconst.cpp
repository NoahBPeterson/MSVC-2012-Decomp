// build: ltcg /O1 /Ob1
// Sorting the region constants of a sum (globopt.obj): x = iv + c1, y = x + c2 becomes x = c1 + c2, y = x + iv, where c1
// and c2 do not change in the loop, so that the first add can be moved out of it.
#include "accessors.h"

struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // +4
    unsigned long opcode;                           // +8
    unsigned char kind;                             // +0xc: 1 a register, 2 a symbol
    unsigned char flags;                            // +0xd
    unsigned char field_e[2];
    int type;                                       // +0x10
    int field_14;
    Tuple *prev;                                    // +0x18
    union {
        unsigned operandFlags;                      // +0x1c
        struct {
            unsigned field_1c : 17;
            unsigned isRegionConst : 1;             // bit 17: does not change in its region
        };
    };
    unsigned short line;                            // +0x20
    unsigned short field_22;
    union {
        tagSYM *sym;                                // +0x24: of an operand
        unsigned char sideEffects[4];               // of an instruction: [1] what it does to its operands
    };
    char field_28[8];
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34

    static int CmpLeafs(Tuple *a, Tuple *b);        // 0 when they are equal
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **use);
    static void SwapSrcs(Tuple *t);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static void MoveAfter(Tuple *where, Tuple *t);
};
struct tagSYM {
    char field_0[0xc];
    void *base;                                     // +0xc
    char field_10[8];
    Tuple *definition;                              // +0x18: of a temporary with one use
    char field_1c[8];
    int size;                                       // +0x24
    int offset;                                     // +0x28
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // +0x1c
    Tuple *last;                                    // +0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *entry;
    tagBLOCK *exit;
};
struct tagLOOP;
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                            // +8
    tagLOOP *loops;                                 // +0xc
    char field_10[0x38];
    int firstLine;                                  // +0x48
};

// The position in the source of the instruction at hand.
struct ThreadState {
    char field_0[0xdcb0];
    int line;                                       // +0xdcb0: in the file
    char field_dcb4[8];
    int tupleLine;                                  // +0xdcbc: in the function
};
__declspec(thread) ThreadState tls_0;

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}
// Where the original loads a field again that one plain access would load once, it is read through a checked pointer.
CHECKED_READ(next)
CHECKED_READ(line)

// The bit in a byte of its own, not tested in place.
static __forceinline unsigned char IsRegionConst(Tuple *t)
{
    __assume(t != 0);
    return t->isRegionConst;
}
// The kind of a symbol, 0 for any other operand.
static __forceinline unsigned char IsSym(Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind != 2)
        return 0;
    return kind;
}

// Tuple::FindUseSym (tuple.obj, tuple/subq_100621d0.cpp) as the whole program's build sees it: it stores through `use`
// and does not keep the address.
__declspec(noinline) Tuple *Tuple::FindUseSym(Tuple *t, tagSYM *sym, Tuple **use)
{
    int offset = sym->offset;
    int size = sym->size;
    for (t = t->next; t; t = t->next) {
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (!((1 << leaf->kind) & 6))
                continue;
            tagSYM *s = leaf->sym;
            if (s == sym || s->base == sym->base && s->offset < offset + size && offset < s->offset + s->size) {
                if (use)
                    *use = leaf;
                return t;
            }
        }
    }
    return 0;
}

unsigned char GCAddIsInteriorPointer(Tuple *t);

// 1 << kind for a register or a symbol, 0 for any other operand.
static __forceinline int IsRegOrSym(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
// Is the operand a temporary with one definition and one use?
static __forceinline bool HasDefinition(Tuple *t)
{
    return IsRegOrSym(t) && t->sym->definition;
}
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    int line = t->line;
    State()->tupleLine = line;
    if (Read_line(t))
        State()->line = Read_line(t) + func->firstLine;
}

// @ 0x10185ba0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,22,23,24,25,26,27,28,29,31,32,33,34,30~,21/35,36,37,38,39,40,41,42,43,44,45,46,47,48; speed off; frame align pad; counts entry=14080 fill L2#1=14080/0 @7=0 @8=14080 L8#1=1332010/238210 @5=14080 @6=1556140 L8#2=238170/40 L15#1=3910/230940 L17#1=3880/30 L19#1=3910/0 L25#1=880/3030 L28#1=3/877 L29#1=660/217 L29#2=3/214 L33#1=0/3 L38#1=6/0 L53#1=0/6 L53#2=6/0 @159=0 @160=0 L57#1=0/0 L59#1=0/0 L59#2=0/0 L61#1=0/0 L64#1=0/0 L64#2=0/0 L66#1=0/0 @157=0 @158=0 L70#1=0/0 L33#2=3/0 L49#1=0/6 L51#1=0/6 L80#1=238170/0 L76#2=3320/234850 L77#1=3/0 L78#1=310/234540; cse L17#3 off; reg p$1#1 eax; reg last$1#3 ecx; reg next$1#4 eax; prio use$1 28; reg t687 ecx; reg t688 eax; prio next$1 25
void GoptSortRegionConstants(tagFUNC *func)
{
    if (!func->loops)
        return;
    Tuple *last = func->graph->exit->last;
    Tuple *next;
    for (Tuple *t = func->graph->entry->first->next; t != last; t = next) {
        next = t->next;
        if (t->opcode != 0x52c || t->sideEffects[1] == 0x12)
            continue;
        if (!HasDefinition(t->dst))
            continue;
        SetLine(func, t);
        Tuple *operand;
        Tuple *use = Tuple::FindUseSym(t, t->dst->sym, &operand);
        if (use->opcode != 0x52c)
            continue;
        if (Tuple::CmpLeafs(t->dst, use->src))
            Tuple::SwapSrcs(use);
        if (Tuple::CmpLeafs(t->dst, use->src))
            continue;

        unsigned char first = IsRegionConst(t->src);
        unsigned char second = IsRegionConst(t->src->next);
        unsigned char third = IsRegionConst(use->src->next);
        if (!third)
            continue;
        Tuple *a;
        if (!first) {
            if (!second || t->src->kind != 2)
                continue;
            a = t->src;
        } else {
            if (second || !IsSym(Read_next(t->src)))
                continue;
            a = Read_next(t->src);
        }
        Tuple *b = Read_next(use->src);
        if (GCAddIsInteriorPointer(use))
            continue;
        Tuple::UnlinkSrc(t, a);
        Tuple::UnlinkSrc(use, b);
        Tuple::AppendSrc(t, b);
        Tuple::AppendSrc(use, a);
        t->dst->operandFlags |= 0x20000;
        use->src->operandFlags |= 0x20000;
        next = t->next;

        // t now reads b: it moves behind the last instruction that defines an operand of the two.
        if (!HasDefinition(a))
            a = 0;
        if (!HasDefinition(b))
            b = 0;
        if (a || b) {
            Tuple *p;
            for (p = next; p != use; p = p->next) {
                Tuple *dst = p->dst;
                if (!dst)
                    continue;
                if (a && !Tuple::CmpLeafs(dst, a)) {
                    a = 0;
                    if (!b)
                        break;
                }
                if (b && !Tuple::CmpLeafs(dst, b)) {
                    b = 0;
                    if (!a)
                        break;
                }
            }
            if (p != use)
                Tuple::MoveAfter(p, t);
        }
    }
}
