// build: ltcg
// What a block generates and kills, for the liveness of the globregs that a split makes.
#include "bitvector.h"

class Tuple;
struct tagSYM {
    char pad_0[8];
    unsigned char kind, flags;                    // 0x08, 0x09
    char pad_a[0xa];
    unsigned mask;                                // 0x14  while splitting: the globreg's bit in the block masks
};
struct tagGLOBLIST { tagGLOBLIST *next; tagSYM *sym; };
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first, *last;                          // 0x1c, 0x20
    char pad_24[8];
    unsigned def, use, kill;                      // 0x2c..0x34
    unsigned in, out;                             // 0x38, 0x3c
    char pad_40[0x10];
    tagBV *live;                                  // 0x50
    char pad_54[8];
    unsigned extraUse, extraKill;                 // 0x5c, 0x60
};
struct tagCOBLOCKLIST { tagCOBLOCKLIST *next, *prev; tagBLOCK *block; };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;                    // 0x0c, 0x0d
    char pad_e[0xa];
    union { Tuple *prev; unsigned field_18; };    // 0x18  of an operand: only tested for 0
    unsigned flags2;                              // 0x1c
    char pad_20[4];
    union { tagSYM *sym; unsigned char listed; }; // 0x24
    union { tagSYM *reg; tagBV *splitSet; };      // 0x28
    tagGLOBLIST *splits;                          // 0x2c
    union { Tuple *src; unsigned splitMask; };    // 0x30
    Tuple *dst;                                   // 0x34
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
};

void SbvAnd(tagBV *, tagBV *);
void SbvFree(tagBV *);
unsigned long SbvNext(tagBV *);
tagGLOBLIST *GetGlobListNode();
tagSYM *ColGetGlobreg(unsigned long);

// The linked Remove discards its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// Operand and split point fields as the original reads them: a predicate gets the operand as an argument, and the set of
// a split point is there only until it is turned into a list (the assert keeps the flag in al).
static __forceinline bool IsGlobreg(Tuple *opr) { return opr->kind == 1 && opr->reg->kind == 2; }
static __forceinline unsigned char Listed(Tuple *t) { return t->listed; }
static __forceinline tagBV *SplitSetOf(Tuple *t)
{
    __assume(t->listed == 0);
    return t->splitSet;
}

// @ 0x101b8620 forced reg _kill$1#1 edx; reg _opr$2 ecx
int __fastcall CreateGenAndKill(tagCOBLOCKLIST *list, tagBV *regs)
{
    unsigned extra = 0;
    tagCOBLOCKLIST *next;
    for (; list; list = next) {
        tagBLOCK *block = list->block;
        next = list->next;
        unsigned def = 0, use = 0, kill = 0, extraUse = 0, extraKill = 0;
        for (Tuple *t = block->last; t != block->first; t = t->prev) {
            if (!(t->flags & 1)) {
                if (t->kind != 0x1b)
                    continue;
                // A split point: turn its set of globregs into a list, once.
                if (!Listed(t)) {
                    tagBV *set = SplitSetOf(t);
                    SbvAnd(set, regs);
                    SbvAnd(set, block->live);
                    if (!set->head) {
                        Tuple *dead = t;
                        t = t->next;
                        dead->splitSet = 0;
                        Tuple::Remove(dead, 0);
                        SbvFree(set);
                        continue;
                    }
                    t->listed = 1;
                    tagGLOBLIST *splits = 0;
                    for (unsigned long bit = SbvNext(set); bit != ~0UL; bit = SbvNext(0)) {
                        tagGLOBLIST *node = GetGlobListNode();
                        node->sym = ColGetGlobreg(bit);
                        node->next = splits;
                        splits = node;
                    }
                    t->splitSet = 0;
                    t->splits = splits;
                    SbvFree(set);
                }
                unsigned mask = 0;
                for (tagGLOBLIST *p = t->splits; p; p = p->next)
                    mask |= p->sym->mask;
                t->splitMask = mask;
                kill |= mask;
                use &= ~mask;
                extraUse |= mask;
            } else {
                Tuple *opr;
                for (opr = t->dst; opr; opr = opr->next) {
                    if (IsGlobreg(opr) && (opr->reg->flags & 2)) {
                        unsigned mask = opr->reg->mask;
                        if (!(kill & mask) && !(opr->flags2 & 15)) {
                            def |= mask;
                            kill |= mask;
                        }
                        use &= ~mask;
                        extraUse &= ~mask;
                        extraKill |= mask;
                        extra |= opr->field_18;
                    }
                }
                for (opr = t->src; opr; opr = opr->next) {
                    if (IsGlobreg(opr) && (opr->reg->flags & 2)) {
                        unsigned mask = opr->reg->mask;
                        if (!(kill & mask))
                            def |= mask;
                        use |= mask;
                        if (opr->flags2 & 0x4000) {
                            extraKill |= mask;
                            extraUse &= ~mask;
                        }
                    }
                }
            }
        }
        block->extraUse = extraUse;
        block->extraKill = extraKill;
        block->def = def;
        block->use = use;
        block->kill = kill;
        block->in = use;
    }
    return extra;
}
