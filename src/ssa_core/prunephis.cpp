// build: ltcg /O2
// SsaPrunePhis: removes the phis that no instruction uses. In a file of its own because the original is built for speed.
#include <intrin.h>
#include "accessors.h"

struct tagSYM;
struct tagBLOCK;
struct tagFUNC;

class TupleType {
public:
    unsigned bits;                  // 0x10 of a Tuple: bits 12..16 are the base type

    int BaseType() const { return (bits >> 12) & 0x1f; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14  a def number with a tag, or a pointer to a definition
    Tuple *prev;                    // 0x18  ud_link: the definition of a use, the phi of a phi def
    void *block;                    // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    unsigned char field_24;         // 0x24  visited bit
    unsigned char secondary_opcode; // 0x25
    unsigned char field_26;         // 0x26
    unsigned char field_27;         // 0x27
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c

    static void __fastcall Remove(Tuple *t, int how);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flag);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static int __fastcall HasVolatile(Tuple *t);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type,
                                         void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[0x18];             // 0x04
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagFUNC {
    char field_0[8];                // 0x00
    tagBLOCK **blocks;              // 0x08
    char field_c[0x3c];            // 0x0c
    int lineBase;                   // 0x48
};

struct tagSYM {
    char field_0[8];                // 0x00
    unsigned char kind;             // 0x08
    char field_9[3];                // 0x09
    tagSYM *field_c;                // 0x0c
    tagSYM *field_10;               // 0x10
    char field_14[4];               // 0x14
    int field_18;                   // 0x18
    char field_1c[4];               // 0x1c
    unsigned field_20;              // 0x20
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    char field_2c[8];               // 0x2c
    tagSYM *field_34;               // 0x34
    unsigned char field_38;         // 0x38
    unsigned char field_39;         // 0x39
    unsigned char field_3a;         // 0x3a
    unsigned char field_3b;         // 0x3b
};

struct tagSYMLIST {
    tagSYMLIST *next;               // 0x00
    Tuple *tuple;                   // 0x04
};

enum tagMEMPOOL { MEMPOOL_PHI = 0x19 };

extern const unsigned int RegAttrib[];

// The compiler's state of the thread.
struct ThreadState {
    char field_0[0x114c0];
    int field_114c0;
};
// Defined here, not extern: the one-file link then has it at offset 0, as the original has.
__declspec(thread) struct {
    char field_0[8];
    ThreadState state;
} tls_0;

void SsaRemoveAllUses(Tuple *t);
void freemem(tagMEMPOOL pool);
template<class T> T *MscListNew(int pool, T **freeList);

// The body of src/ssa_core/phi.cpp: it leaves edx alone, and the original keeps func there over the call.
__declspec(noinline) void SsaClearPhiVisited(tagFUNC *func)
{
    for (tagBLOCK *block = *func->blocks; block; block = block->next)
        for (Tuple *t = block->first->next; t != block->last; t = t->next)
            if (t->opcode == 0x529 || t->opcode == 0x52a)
                t->field_24 = 0;
            else if (t->kind != 0x1a)
                break;
}

// Reads with the assertion after them: the original loads the byte before it tests it.
static __forceinline int IsMarked(Tuple *phi)
{
    unsigned char mark = phi->field_24;
    __assume(phi != 0);
    return mark;
}

CHECKED_READ(opcode)

CHECKED_READ(prev)

// Volatile: the original compares the field in memory and loads it again afterwards.
static __forceinline Tuple *PrevInMemory(Tuple *def)
{
    return *(Tuple *volatile *)&def->prev;
}

// Whether kind is one of a set of kinds, twice: the original computes the shift anew for each of the two tests, and two
// calls of one function would share it. The mask is kept in a local because the original tests it with an `and`.
static __forceinline int KindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    __assume(mask >= 0);
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int KindInAgain(int kind, int kinds)
{
    int mask = (1 << (kind & 31)) & kinds;
    __assume(mask >= 0);
    if (!mask)
        return 0;
    return 1;
}

// Whether the definition is a phi's; def->prev is the phi then.
static __forceinline int DefinedByPhi(Tuple *def)
{
    return Read_opcode(Read_prev(def)) == 0x529 || Read_opcode(Read_prev(def)) == 0x52a;
}

static __forceinline tagSYMLIST *Push(tagSYMLIST *work, Tuple *phi, tagSYMLIST **freeList)
{
    phi->field_24 = 1;
    tagSYMLIST *node = MscListNew<tagSYMLIST>(0x19, freeList);
    node->next = work;
    node->tuple = phi;
    return node;
}

// @ 0x1007b2e0 open 92% regalloc: the profile's code: frame align pad and counts entry=1000 fill bring back the two freemem tails, the lea ecx, [edi+0x19] and most jumps (96%). Left then are registers: the original spills work at [ebp-4], keeps src in ebx and kind in cl; prio _work$1 last with prio _src$1 first and reg _src$1 ebx brings the spill (98%), but in other places. func stays in edx over SsaClearPhiVisited in the original; not reproduced, also not with its body here. The second argument of Tuple::Remove is not passed there: its body in this file does that, but costs 4 points in the plain build
void SsaPrunePhis(tagFUNC *func)
{
    tagSYMLIST *freeList = 0;
    tagSYMLIST *work = 0;
    SsaClearPhiVisited(func);

    // Mark the phis that some instruction still uses, and everything their sources lead to.
    for (Tuple *t = (*func->blocks)->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0x15 && t->opcode == 0x555)
            continue;
        unsigned op = t->opcode;
        if (op != 0x577) {
            if (op == 0x547 || op == 0x54e || op == 0x54d || op == 0x54c)
                continue;
            if (t->kind == 0x14 && op != 0x574 && op != 0x58f && op != 0x583 && op != 0x571 && op != 0x56f && op != 0x573)
                continue;
        }

        ThreadState *state = &tls_0.state;
        __assume(state != 0);
        if (state->field_114c0) {
            unsigned char second = t->secondary_opcode;
            __assume(t != 0);
            if (second == 0x12)
                continue;
        }
        if (op == 0x529 || op == 0x52a)
            continue;
        for (Tuple *src = t->src; src; src = src->next) {
            unsigned char kind = src->kind;
            if (!KindIn(kind, 6) && !KindInAgain(kind, 0x60))
                continue;
            if (kind == 1) {
                tagSYM *sym = (tagSYM *)src->field_28;
                if (sym && sym->kind == src->kind && (RegAttrib[sym->field_20] & 4))
                    continue;
            }
            if (src->field_14 & 3)
                continue;
            Tuple *def = src->prev;
            if (!def || (def->field_14 & 3) != 2 || !PrevInMemory(def))
                continue;
            if (!DefinedByPhi(def))
                continue;
            if (IsMarked(Read_prev(def)))
                continue;
            _ReadWriteBarrier();     // emits nothing; the original loads def->prev again here
            work = Push(work, def->prev, &freeList);
        }
        int link = t->field_14;
        if (!(link & 3) && link) {
            Tuple *def = (Tuple *)link;
            if ((def->field_14 & 3) == 2 && !IsMarked(def->prev))
                work = Push(work, def->prev, &freeList);
        }
    }

    // Follow the sources of every marked phi; a source that is a phi gets marked too.
    while (work) {
        tagSYMLIST *node = work;
        work = work->next;
        Tuple *phi = node->tuple;
        node->next = freeList;
        freeList = node;
        for (Tuple *src = phi->src; src; src = src->next) {
            Tuple *def = src->prev;
            if (!def || (def->field_14 & 3) != 2)
                continue;
            if (!DefinedByPhi(def))
                continue;
            if (IsMarked(Read_prev(def)))
                continue;
            _ReadWriteBarrier();     // emits nothing; the original loads def->prev again here
            work = Push(work, def->prev, &freeList);
        }
    }

    // Unmarked phis are dead: drop their uses, and if there were any, remove them.
    int changed = 0;
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        Tuple *next;
        Tuple *last = block->last;
        for (Tuple *t = block->first->next; t != last; t = next) {
            next = t->next;
            if (t->opcode == 0x529) {
                if (!IsMarked(t)) {
                    SsaRemoveAllUses(t);
                    changed = 1;
                }
            } else if (t->kind != 0x1a) {
                break;
            }
        }
        Tuple *first = block->first;
        for (Tuple *t = block->last->prev; t != first; t = next) {
            next = t->prev;
            if (t->opcode == 0x52a && !IsMarked(t)) {
                SsaRemoveAllUses(t);
                changed = 1;
            }
        }
    }
    if (changed) {
        for (tagBLOCK *block = *func->blocks; block; block = block->next) {
            Tuple *next;
            Tuple *last = block->last;
            for (Tuple *t = block->first->next; t != last; t = next) {
                next = t->next;
                if (t->opcode == 0x529) {
                    if (!IsMarked(t))
                        Tuple::Remove(t, 1);
                } else if (t->kind != 0x1a) {
                    break;
                }
            }
            Tuple *first = block->first;
            for (Tuple *t = block->last->prev; t != first; t = next) {
                next = t->prev;
                if (t->opcode == 0x52a && !t->field_24)
                    Tuple::Remove(t, 1);
            }
        }
        freemem(MEMPOOL_PHI);
        return;
    }
    freemem(MEMPOOL_PHI);
}
