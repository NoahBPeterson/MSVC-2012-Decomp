// build: ltcg /O2
// Making one value of two: what is known about the second is moved to the first. Two callees are here too, because the
// code relies on the registers that they leave alone.
#include "accessors.h"
#include <string.h>
#pragma function(memset)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
enum tagMEMPOOL { MP_8 = 8 };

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

// The copy constructor is __forceinline here (src/include/tuple.h has it without), so that it is in line with a profile too.
class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

// A value that wants a register. A part of a wider one (al in eax) names the whole of it in home.
struct tagSYM {
    TupleType type;
    char pad_4[4];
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

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x4
    int opcode;
    unsigned char kind;                             // 0xc
    unsigned char flags;
    char pad_e[2];
    TupleType type;                                 // 0x10
    char pad_14[0x10];
    tagSYM *sym;                                    // 0x24
    char pad_28[8];
    Tuple *src;                                     // 0x30
    Tuple *dst;

    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
    static int IsCmov(Tuple *t);
    static tagSYM *GetSymbolTag(Tuple *t);
    static void SetSymbolTag(Tuple *t, tagSYM *sym);
};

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
    char pad_30[8];
    tagSYM *window;                                 // 0x38, the register this lifetime has a window of its own on
    char pad_3c[4];
    unsigned firstAppear;                           // 0x40
    unsigned lastAppear;                            // 0x44
    char pad_48[0xc];
    int field_54;                                   // 0x54, goes with window
    int field_58;
};

struct BlockData {
    tagBV *live;                                    // 0x0, one bit for each candidate
    tagBV *field_4;                                 // 0x4, the same
    char pad_8[0x2c];
};

// The allocator's part of the thread's block. A struct, defined here, so that the members keep the original's offsets in
// this file's own link, which puts it first in the block. The tuple table is reached through the address of its second
// part (docs/codegen.md, "Thread-local state").
struct AllocatorState {
    char pad_0[0xf640];
    BlockData *blockData;                           // 0xf648 of the thread's block
    char pad_f644[4];
    unsigned *blockOf;                              // 0xf650, the number of the block a tuple is in
    Tuple **tuples;                                 // 0xf654, the tuple at a position
};
struct AllocatorTls {
    char pad_0[8];
    AllocatorState state;                           // 0x8
};
__declspec(thread) AllocatorTls tls_0;

void NColMergeLists(tagNCOLTUPNUMLIST **, tagNCOLTUPNUMLIST *);
void NColMergeTupleRegions(tagNCOLTUPRGN **, tagNCOLTUPRGN *, int);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);

static __forceinline int SymsOverlap(tagSYM *a, tagSYM *b)
{
    return a->home == b->home
        && (a == b || (a->offset < b->size + b->offset && b->offset < a->size + a->offset));
}

static __forceinline int IsRegOrMem(Tuple *t) { return (1 << t->kind) & 6; }

CHECKED_READ(sym)
CHECKED_READ(live)
CHECKED_READ(field_4)

// The first source operand that shares storage with a symbol.
static __forceinline Tuple *FindSrcOperand(Tuple *t, tagSYM *sym)
{
    Tuple *opr;
    for (opr = t->src; opr; opr = opr->next) {
        int mask = (1 << opr->kind) & 6;            // a variable of its own gives "and eax, 6", not "test al, 6"
        if (!mask)
            continue;
        if (Read_sym(opr) == sym || SymsOverlap(Read_sym(opr), sym))
            break;
    }
    return opr;
}

// src/tuple/finddstsym.cpp
#pragma optimize("s", on)                           // small code there: it leaves edx alone
__declspec(noinline) Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->dst; leaf; leaf = leaf->next)
        if (IsRegOrMem(leaf) && SymsOverlap(leaf->sym, sym))
            break;
    return leaf;
}
#pragma optimize("t", on)

// src/ncolormd/copy.cpp
__declspec(noinline) int NColMdIsCopyInstr(Tuple *t)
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

static __forceinline int IsTemporary(tagSYM *sym)
{
    return sym->kind == SYM_AUTO && !sym->variable;
}

// SbvTransferSetBit (0x10187140): set bit to when bit from is set. The nodes are sorted, so one walk finds from and
// remembers the last node that is not past to.
// The place of use: a profiled build counts every inlined copy by itself, and the two below differ a little.
enum Place { LIVE, FIELD_4 };
template<Place P> static __forceinline unsigned char TransferSetBit(tagBV *bv, unsigned long from, unsigned long to)
{
    unsigned long fromBase = from & ~63;
    unsigned long toBase = to & ~63;
    tagSBV **link = &bv->head;
    tagSBV *target = bv->head;
    tagSBV *node;
    for (node = bv->head; node; node = node->next) {
        if (node->firstBit <= toBase)
            target = node;
        if (node->firstBit >= fromBase)
            break;
        if (node->firstBit <= toBase)
            link = &node->next;
    }
    if (!node || node->firstBit != fromBase || !(node->bits & BIT_masks[from & 63]))
        return 0;
    while (target && target->firstBit < toBase) {
        link = &target->next;
        target = *link;
    }
    if (target && target->firstBit == toBase) {
        target->bits |= BIT_masks[to & 63];
    } else {
        tagSBV *added = SbvAlloc(bv);
        added->firstBit = toBase;
        added->next = *link;
        *link = added;
        added->bits = BIT_masks[to & 63];
    }
    return 1;
}

// NColReplaceLivenessBits (0x101870e0): wherever a block from first to last has candidate from live, so is to.
static __forceinline void ReplaceLivenessBits(unsigned first, unsigned last, unsigned from, unsigned to)
{
    for (unsigned block = first; block <= last; ++block) {
        BlockData *table = tls_0.state.blockData;
        __assume(table != 0);
        BlockData *data = &table[block];
        __assume(data != 0);
        TransferSetBit<LIVE>(Read_live(data), from, to);
        TransferSetBit<FIELD_4>(Read_field_4(data), from, to);
    }
}

// Both values get one register from here on. keep keeps its symbol and gets everything of gone, which is left empty.
// @ 0x101475b0 forced lines docs/forced/101475b0.txt
void NColCombineLifetimes(tagNCOLLIFETIME *keep, tagNCOLLIFETIME *gone)
{
    if (gone->window && !keep->window) {
        keep->window = gone->window;
        keep->field_54 = gone->field_54;
    }
    tagSYM *keepSym = keep->sym;
    tagSYM *goneSym = gone->sym;
    int sizesDiffer;
    if (keepSym->size == goneSym->size) {
        sizesDiffer = 0;
    } else {
        sizesDiffer = 1;
        if (goneSym->size > keepSym->size) {
            // The wider one is kept, whatever the caller asked for.
            tagNCOLLIFETIME *life = keep;
            tagSYM *sym = keepSym;
            keepSym = goneSym;
            keep = gone;
            goneSym = sym;
            gone = life;
        }
    }

    for (tagNCOLTUPNUMLIST *use = gone->uses; use; use = use->next) {
        AllocatorState *state = &tls_0.state;
        __assume(state != 0);
        Tuple *opr = FindSrcOperand(state->tuples[use->position], goneSym);
        opr->sym = SymMakeEquiv(keepSym, opr->sym->type, opr->sym->size, opr->sym->offset);
    }

    for (tagNCOLTUPNUMLIST *def = gone->defs; def; def = def->next) {
        AllocatorState *state = &tls_0.state;
        __assume(state != 0);
        Tuple *t = state->tuples[def->position];
        Tuple *opr = Tuple::FindDstSym(t, goneSym);
        tagSYM *sym = opr->sym;
        if (sizesDiffer && sym == goneSym) {
            // It set the whole of the narrow value, so nothing has to be loaded for the rest of the wide one.
            if (!keep->field_2c) {
                tagBV *bv = BvAllocPbv(MP_8);
                bv->pool = MP_8;
                keep->field_2c = bv;
            }
            SbvSetBit(keep->field_2c, def->position);
        }
        opr->sym = SymMakeEquiv(keepSym, sym->type, sym->size, sym->offset);
        // A variable that takes over a temporary: say at the definition that it is the temporary's value, for the
        // debugger.
        if (!NColMdIsCopyInstr(t) && !Tuple::IsCmov(t) && !IsTemporary(keepSym) && IsTemporary(goneSym)
            && !Tuple::GetSymbolTag(t))
            Tuple::SetSymbolTag(t, sym);
    }

    for (tagNCOLTUPRGN *range = gone->ranges; range; range = range->next)
        ReplaceLivenessBits(tls_0.state.blockOf[range->start], tls_0.state.blockOf[range->end], goneSym->candidate, keepSym->candidate);

    NColMergeLists(&keep->uses, gone->uses);
    NColMergeLists(&keep->defs, gone->defs);
    NColMergeLists(&keep->appears, gone->appears);
    NColMergeTupleRegions(&keep->ranges, gone->ranges, 0);
    if (gone->firstAppear < keep->firstAppear)
        keep->firstAppear = gone->firstAppear;
    if (gone->lastAppear > keep->lastAppear)
        keep->lastAppear = gone->lastAppear;
    if (gone->field_2c) {
        if (keep->field_2c) {
            SbvOr(keep->field_2c, gone->field_2c);
            SbvFree(gone->field_2c);
        } else {
            keep->field_2c = gone->field_2c;
        }
    }
    memset(gone, 0, sizeof(tagNCOLLIFETIME));
}
