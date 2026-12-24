// build: /O2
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
extern __declspec(thread) ThreadState tls_8;

void SsaRemoveAllUses(Tuple *t);
void freemem(tagMEMPOOL pool);
template<class T> T *MscListNew(int pool, T **freeList);

void SsaClearPhiVisited(tagFUNC *func);

// Reads with the assertion after them: the original loads the byte before it tests it.
static __forceinline int IsMarked(Tuple *phi)
{
    unsigned char mark = phi->field_24;
    __assume(phi != 0);
    return mark;
}

CHECKED_READ(opcode)

CHECKED_READ(prev)

// The mask is kept in a local: the original tests it with an `and`. The barrier emits nothing; it keeps c2 from sharing
// one shift between two tests.
static __forceinline int KindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    _ReadWriteBarrier();
    if (!mask)
        return 0;
    return mask;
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

// @ 0x1007b2e0 open 90% regalloc: the profile's code: frame align pad and counts entry=1000 fill bring back the two freemem tails, the lea ecx, [edi+0x19] and most jumps (93%; 94% with src->kind in a local for its three tests and def->prev read as volatile, which costs 2 points in the plain build). Then left are registers: the original spills work at [ebp-4] and keeps src in ebx. func stays in edx over SsaClearPhiVisited, so the original knew that function's registers; an ltcg build with its body here does the same thing but puts the thread state at +0x50 where the original has add eax, 8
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
        ThreadState *state = &tls_8;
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
            if (!KindIn(src->kind, 6) && !KindIn(src->kind, 0x60))
                continue;
            if (src->kind == 1) {
                tagSYM *sym = (tagSYM *)src->field_28;
                if (sym && sym->kind == 1 && (RegAttrib[sym->field_20] & 4))
                    continue;
            }
            if (src->field_14 & 3)
                continue;
            Tuple *def = src->prev;
            if (!def || (def->field_14 & 3) != 2 || !Read_prev(def))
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
