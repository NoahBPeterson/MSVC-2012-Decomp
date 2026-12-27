// build: ltcg
// Copies that need not be: the two values of a register copy become one when neither is changed while the other is
// still needed. The callees are here too, because the code relies on the registers and thread-local variables that
// they leave alone.
#include "tuple.h"

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;                                   // 0x4
    tagSBV *next;                                   // 0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;                               // 0x4
};

// A value that wants a register. A part of a wider one (al in eax) names the whole of it in home.
struct tagSYM {
    char pad_0[8];
    unsigned char kind;                             // 0x8
    char pad_9[3];
    tagSYM *home;                                   // 0xc
    char pad_10[8];
    void *variable;                                 // 0x18, zero in a temporary of the compiler's (SYM_AUTO)
    char pad_1c[8];
    int size;                                       // 0x24
    int offset;                                     // 0x28, in the home symbol
    char pad_2c[0xc];
    unsigned candidate;                             // 0x38
};
enum { SYM_AUTO = 3 };

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct NColLoad {
    NColLoad *next;
    char pad_4[0x10];
    unsigned position;                              // 0x14
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad_8[8];
    tagNCOLTUPRGN *ranges;                          // 0x10, where it is live; this and the next three are sorted
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    tagNCOLTUPNUMLIST *appears;                     // 0x1c, definitions and uses
    char pad_20[0xc];
    tagBV *field_2c;                                // 0x2c, definitions of the whole register that need no load
    char pad_30[4];
    NColLoad *loads;                                // 0x34
    char pad_38[8];
    unsigned firstAppear;                           // 0x40
    unsigned lastAppear;                            // 0x44
    char pad_48[8];
    int registerClass;                              // 0x50
    char pad_54[8];
};

struct BlockData {
    tagBV *live;                                    // 0x0
    char pad_4[0x30];
};

// The allocator's part of the thread's block. A struct, defined here, so that the members keep the original's offsets in
// this file's own link, which puts it first in the block.
struct AllocatorTls {
    char pad_0[0xf640];
    tagNCOLLIFETIME *candidates;                    // 0xf640, from 1
    char pad_f644[4];
    BlockData *blockData;                           // 0xf648
    char pad_f64c[4];
    unsigned *blockOf;                              // 0xf650, the number of the block a tuple is in
    Tuple **tuples;                                 // 0xf654, the tuple at a position
};
__declspec(thread) AllocatorTls tls_0;

void NColCombineLifetimes(tagNCOLLIFETIME *, tagNCOLLIFETIME *);
void NColTupRemove(Tuple *, unsigned, int);

static __forceinline int IsCopyInstr(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0x13b: case 0x13c: case 0x13d:
    case 0x142: case 0x143:
    case 0x326: case 0x327:
    case 0x32a: case 0x32b:
        return 1;
    case 0x154: case 0x159:
    case 0x33e: case 0x342:
        return (t->type.bits & 0x1f000) == 0x5000;
    }
    return 0;
}

static __forceinline int BytesOverlap(tagSYM *a, tagSYM *b)
{
    return a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

static __forceinline int IsRegOrMem(Tuple *t) { return (1 << t->kind) & 6; }

static __forceinline int IsTemporary(tagSYM *sym)
{
    return sym->kind == SYM_AUTO && !sym->variable;
}

// src/ncolormd/copy.cpp
__declspec(noinline) int NColMdIsCopyInstr(Tuple *t)
{
    return IsCopyInstr(t);
}

// src/tuple/findsrcsym.cpp
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if (IsRegOrMem(leaf)) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->home == sym->home && BytesOverlap(s, sym)))
                break;
        }
    return leaf;
}

// src/bitvect/sets.cpp
__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = bv->head;
    while (node && node->firstBit < (bit & ~63))
        node = node->next;
    return node && node->firstBit == (bit & ~63) && (node->bits & BIT_masks[bit & 63]) != 0;
}

// src/ncolor/walks.cpp
__declspec(noinline) void NColRemoveFromTupList(tagNCOLTUPNUMLIST **link, unsigned position)
{
    tagNCOLTUPNUMLIST *node;
    while ((node = *link) != 0 && node->position != position)
        link = &node->next;
    *link = (*link)->next;
}

// src/ncolor/noload.cpp
__declspec(noinline) int NColIsNoLoadDef(tagNCOLLIFETIME *life, unsigned position)
{
    Tuple *t = tls_0.tuples[position];
    if (!(t->flags & TUPLE_IS_INSTR))
        return 0;
    tagSYM *sym = life->sym;
    Tuple *dst;
    for (dst = t->dst; dst; dst = dst->next) {
        if (IsRegOrMem(dst)) {
            tagSYM *s = dst->sym;
            if (s->home == sym->home && (s == sym || BytesOverlap(s, sym)))
                break;
        }
    }
    if (!dst)
        return 0;
    if (Tuple::FindSrcSym(t, sym))
        return 0;
    if (dst->sym == sym)
        return 1;
    if (life->field_2c && SbvTestBit(life->field_2c, position))
        return 1;
    unsigned block = tls_0.blockOf[position];
    if (SbvTestBit(tls_0.blockData[block].live, sym->candidate))
        return 0;
    for (tagNCOLTUPNUMLIST *def = life->defs; def; def = def->next) {
        if (def->position == position)
            break;
        if (tls_0.blockOf[def->position] == block)
            return 0;
    }
    return 1;
}

// Is the instruction at a position a copy of b to a, both whole registers of one class? Then a and b are candidates for
// the same register, and the copy does not count as a change.
// @ 0x101a4af0 forced 0,1,2,3,4,5,6,7,8,9,10,12,11; prio t 8; reg sym$1 edx
__declspec(noinline) int NColIgnoreSubsumptionPoint(tagNCOLLIFETIME *a, tagNCOLLIFETIME *b, unsigned position)
{
    Tuple *t = tls_0.tuples[position];
    if (!NColMdIsCopyInstr(t))
        return 0;
    Tuple *dst = t->dst;
    if (dst->next)
        return 0;
    tagSYM *sym = dst->sym;
    if (sym->home != sym || sym->home != a->sym || dst->kind != KIND_REG || dst->reg)
        return 0;
    Tuple *src = t->src;
    if (src->kind != KIND_REG || src->reg)
        return 0;
    sym = src->sym;
    if (sym->home != sym || sym->home != b->sym)
        return 0;
    return a->registerClass == b->registerClass;
}

// Is a defined or loaded where b is live, except at one position? With ignoreLast a definition in the last instruction of
// a range of b is fine when that instruction reads b and b is not live again right after it, or is a copy of b to a.
// @ 0x1009afb0 forced 0,15,16,17,19,27,28,1,14,2,13,3,4,5,6,18,20,21,25,22,23,24,26~,7,12,8,9,10,11~
__declspec(noinline) int NColCandModifiedInLife(tagNCOLLIFETIME *a, tagNCOLLIFETIME *b, unsigned except, int ignoreLast)
{
    for (tagNCOLTUPNUMLIST *def = a->defs; def; def = def->next) {
        unsigned position = def->position;
        for (tagNCOLTUPRGN *range = b->ranges; range; range = range->next) {
            if (position < range->start || position > range->end || position == except)
                continue;
            if (!ignoreLast || position != range->end)
                return 1;
            if (NColIgnoreSubsumptionPoint(a, b, position))
                continue;
            Tuple *t = tls_0.tuples[position];
            if (!(t->flags & TUPLE_IS_INSTR) || !Tuple::FindSrcSym(t, b->sym))
                return 1;
            if (range->next && range->next->start <= position + 1)
                return 1;
        }
    }
    for (NColLoad *load = a->loads; load; load = load->next) {
        unsigned position = load->position;
        for (tagNCOLTUPRGN *range = b->ranges; range; range = range->next)
            if (position >= range->start && position <= range->end)
                return 1;
    }
    return 0;
}

// Is a read in the stretch from b's first position to its last? A read at the first position does not count when the
// instruction there sets b without needing its old value.
// @ 0x101ad5b0 forced 0,1,2,3,9,10,4,8,5,6,11,13,12,7~
__declspec(noinline) int NColCandUsedInLife(tagNCOLLIFETIME *a, tagNCOLLIFETIME *b)
{
    tagNCOLTUPRGN *range = b->ranges;
    unsigned start = range->start;
    while (range->next)
        range = range->next;
    unsigned end = range->end;
    for (tagNCOLTUPNUMLIST *use = a->uses; use; use = use->next) {
        unsigned position = use->position;
        if (position < start || position > end)
            continue;
        if (position != start || !NColIsNoLoadDef(b, position))
            return 1;
    }
    return 0;
}

// @ 0x1009ab40 forced 0,1,2,3,4,5,6,7,20,21,22,23,24,25,26,27,36,37,38,39,40,41,42,44,46,48,54,55,8,9,10,11,12,18,19,33,34,56,57,58,59,35,17,43,45,28,29,30,31,32,49,50,51,53,52/13,14,15,16,47; shrinkwrap off; reg t642#1 ebx; prio t644#1 38; recalc _homeSize off; reg _copy$1#2 ecx; reg _copy$1#3 ecx; corder tv629 < _def$1$3955
// slots; and the original saves ebx, esi and edi before the count test, this build after it (docs/codegen.md, the profile).
void NColSubsumption(unsigned count)
{
    for (unsigned i = 1; i <= count; ++i) {
        tagNCOLLIFETIME *to = &tls_0.candidates[i];
        for (tagNCOLTUPNUMLIST *def = to->defs; def; def = def->next) {
            unsigned position = def->position;
            Tuple *copy = tls_0.tuples[position];
            if (!IsCopyInstr(copy))
                continue;
            // Both sides are whole registers: the destination a value of its own, the source at offset 0 of one.
            if (copy->dst->next || copy->dst->sym->home != copy->dst->sym)
                continue;
            Tuple *src = copy->src;
            if (src->kind != KIND_REG || src->reg || src->sym->offset)
                continue;
            tagNCOLLIFETIME *from = &tls_0.candidates[src->sym->home->candidate];
            if (to->registerClass != from->registerClass)
                continue;
            if (NColCandModifiedInLife(to, from, position, 1))
                continue;
            if (NColCandModifiedInLife(from, to, 0, 1)) {
                // The source changes while the copy lives. That does no harm when it has this one use and one
                // definition, in the same block, and the copy is not read where the source lives.
                if (from->uses->next || !from->defs || from->defs->next)
                    continue;
                if (NColCandUsedInLife(to, from))
                    continue;
                if (tls_0.blockOf[from->defs->position] != tls_0.blockOf[position])
                    continue;
            }

            // Keep the wider value; of two equal ones the copy, unless that would lose a variable to a temporary.
            tagNCOLLIFETIME *keep;
            tagNCOLLIFETIME *gone;
            int size = (unsigned short)copy->dst->type.bits & 0xfff;
            tagSYM *home = src->sym->home;
            int homeSize = home->size;
            if (size == homeSize) {
                if (home == src->sym && (!IsTemporary(to->sym) || IsTemporary(from->sym))) {
                    gone = from;
                    keep = to;
                } else {
                    gone = to;
                    keep = from;
                }
            } else if (size > homeSize) {
                gone = from;
                keep = to;
            } else {
                gone = to;
                keep = from;
            }
            NColRemoveFromTupList(&to->defs, position);
            NColRemoveFromTupList(&to->appears, position);
            NColRemoveFromTupList(&from->uses, position);
            NColRemoveFromTupList(&from->appears, position);
            NColCombineLifetimes(keep, gone);
            if (position == keep->firstAppear) {
                keep->firstAppear = keep->appears->position;
            }
            if (position == keep->lastAppear) {
                unsigned last;
                for (tagNCOLTUPNUMLIST *appear = keep->appears; appear; appear = appear->next)
                    last = appear->position;
                keep->lastAppear = last;
            }
            NColTupRemove(copy, position, 0);
            if (keep == to)
                --i;                                // its list of definitions is a new one: look at it again
            break;
        }
    }
}

// The other caller of NColCandModifiedInLife, cut down to its call: without it ignoreLast would always be 1 and go away.
int NColCanRecalc(tagNCOLLIFETIME *life, unsigned position)
{
    return !NColCandModifiedInLife(life, &tls_0.candidates[life->sym->candidate], position, 0);
}
