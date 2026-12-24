// build: ltcg
// Keeping a candidate in memory instead of a register: what it costs, and whether it may be done.
#include "accessors.h"

#include "tuple.h"
#include <string.h>
CHECKED_READ(home)
CHECKED_READ(kind)
CHECKED_READ(ranges)
#pragma intrinsic(memset)

struct SymHome {
    char pad_0[0x38];
    unsigned candidate;                             // 0x38
};
struct tagSYM {
    char pad_0[0xc];
    SymHome *home;                                  // 0xc
    char pad_10[0x14];
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char pad_2c[4];
    unsigned char alignment;                        // 0x30
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLREGION {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
};
struct tagNCOLLOAD {
    char pad_0[0x14];
    unsigned position;                              // 0x14
    char pad_18[8];
};
struct tagNCOLLIFETIME {
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    char pad_18[8];
    tagBV *storedAt;                                // 0x20, the positions where a definition also goes to memory
    char pad_24[0xc];
    Tuple *memory;                                  // 0x30, the operand it lives in
    char pad_34[0x28];
};
struct tagNCOLUSEBENEFITS {
    tagNCOLUSEBENEFITS *next;
    unsigned position;                              // 0x4
    int benefit;                                    // 0x8
};
enum { KIND_MEM = 2, KIND_6 = 6, NEVER = 0x7fffffff };

__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }
struct AllocatorState {
    char pad_0[0xdd00];
    int speed;                                      // optimising for speed
    char pad_dd0c[0xf640 - 0xdd0c];
    tagNCOLLIFETIME *lifetimes;                     // 0xf640, one per candidate
    char pad_f644[0x10];
    Tuple **tuples;                                 // 0xf654, the tuple at a position
    char pad_f658[0x1c];
    unsigned *depths;                               // 0xf674, the loop depth at a position
};
struct ThreadBlock {
    char pad_0[8];
    AllocatorState state;
};
__declspec(thread) ThreadBlock tls_0;
// The original reads the thread state again where one plain access would be read once. Reached through a checked pointer
// (State) a field is a value of its own beside the direct read; which read uses which form was found by comparing the code.
static __forceinline AllocatorState *State()
{
    AllocatorState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

struct SparseWord {                                 // a node of a sparse bit vector
    unsigned long firstBit;
    unsigned long bits[2];                          // 0x04
    SparseWord *next;                               // 0x0c
};
struct tagBV {
    SparseWord *head;
};
extern const unsigned long BIT_masks[][2];

// As in src/color/callees.h: with the body in sight c2 knows, as the link did, that a test writes nothing.
__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    SparseWord *n = bv->head;
    while (n && n->firstBit < (bit & ~63))
        n = n->next;
    if (!n || n->firstBit != (bit & ~63))
        return 0;
    return ((n->bits[0] & BIT_masks[bit & 63][0]) | (n->bits[1] & BIT_masks[bit & 63][1])) != 0;
}

int ItfKilledInRange(Tuple *, Tuple *, Tuple *);
int ItfPartialInterf(Tuple *, Tuple *);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
int NColMdCanReplaceCandWithMemWithAlignment(Tuple *, tagSYM *, int);

// As in src/color/deadbits.cpp. The link can drop the unused argument.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int __fastcall MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}

// What the uses in [first, last] gain from a register; *possible is 0 when one of them cannot do without.
// @ 0x100c7580 forced 0,1,2,3,4,5,6,7,8,9,11,12,13,14,16,15,10~; frame align pad
int NColBenefitOfUsesInRange(tagNCOLUSEBENEFITS *use, unsigned first, unsigned last, int *possible,
                             tagNCOLLIFETIME *life)
{
    tagNCOLLOAD load;
    if (life)
        memset(&load, 0, sizeof(load));
    // The caller supplies a separate status flag. A local qualifier lets the speed load pass the store.
    int *__restrict out = possible;
    *out = 1;
    int total = 0;
    int speed = tls_0.state.speed;
    for (; use; use = use->next) {
        unsigned position = use->position;
        if (position < first)
            continue;
        if (position > last)
            break;
        int benefit = use->benefit;
        if (benefit == NEVER) {
            *out = 0;
            return NEVER;
        }
        if (speed)
            benefit <<= 2 * tls_0.state.depths[position];
        total += benefit;
        if (life) {
            load.position = position;
            if (!NColLoadCanBeRecalcd(life, &load, life->defs->position)) {
                *out = 0;
                return NEVER;
            }
        }
    }
    return total;
}

// @ 0x100cab20 forced 0,1,2,9,10,7,8,11,17,18,3,4,5,6,12,13,14,15,16,19,20,21; speed off; counts entry=10000000 fill L3#1=3366337/6633663 @27=1088814 @28=5147120 L16#1=5334191/10690 L18#1=1977606/3361930 L6#1=6733/3359604
int NColCanReplaceWithMem(tagNCOLREGION *region, tagSYM *sym, tagBV *excluded, Tuple *memory)
{
    int alignment;
    if (!memory)
        alignment = sym->alignment;
    else
        alignment = memory->kind == KIND_MEM ? memory->sym->alignment : (unsigned char)memory->field_3c;
    tagNCOLTUPNUMLIST *def = region->defs;
    if (def) {
        Tuple **tuples = tls_0.state.tuples;
        for (; def; def = def->next)
            if (!NColMdCanReplaceCandWithMemWithAlignment(tuples[def->position], sym, alignment))
                return 0;
    }
    for (tagNCOLTUPNUMLIST *use = region->uses; use; use = use->next) {
        unsigned position = use->position;
        if (excluded && SbvTestBit(excluded, position))
            return 0;
        if (!NColMdCanReplaceCandWithMemWithAlignment(tls_0.state.tuples[position], sym, alignment))
            return 0;
    }
    return 1;
}

// Whether something writes the memory operand while the candidate is live. A copy of `stored` into it does not count.
// @ 0x100dd150 forced 0,17,22,31,23,24,30,18,19,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,28,29,32,37,38,45,46,33,34,20,21,25,26,27,39,40,41,42,35,36,43,44; speed off; counts entry=10000000 fill L4#1=3249999/1750000 L7#1=267926/1518246 L10#1=36172/231754 @35=10000 @36=4990001 L21#1=98926691/3059588 @55=7914135 @56=91012556 L24#1=3013295/97800971 L25#1=14670146/83130825 L25#2=29095788/54035037 L29#1=290957/28804831 @53=87999664 @54=9801710 @45=9727668 @46=89245719 @33=1977109 @34=7776091 L43#3=1490630/2988 L43#4=2949/39 L43#8=40/9308 L32#1=13695/277262 L35#1=8902/4793 L35#2=4779/14
int NColMemOprModifiedInLife(Tuple *memory, tagNCOLLIFETIME *life, tagSYM *stored)
{
    if (Read_kind(memory) != KIND_MEM) {
        tagNCOLTUPRGN *range = life->ranges;
        if (range) {
            Tuple **tuples = tls_0.state.tuples;
            do {
                if (ItfKilledInRange(tuples[range->start], tuples[range->end], memory))
                    return 1;
                range = range->next;
            } while (range);
        }
        return 0;
    }
    tagSYM *sym = memory->sym;
    SymHome *home = Read_home(sym);
    for (tagNCOLTUPRGN *range = Read_ranges(life); range; range = range->next) {
        unsigned position = range->start;
        Tuple *t = State()->tuples[position];
        Tuple *end = State()->tuples[range->end + 1];
        for (; t != end; ++position, t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (!ItfPartialInterf(memory, dst)) {
                    if (dst->kind != KIND_REG || dst->reg)
                        continue;
                    // Another candidate: it is written to its own place in memory where its bit is set.
                    tagNCOLLIFETIME *other = &tls_0.state.lifetimes[dst->sym->home->candidate];
                    if (!other->memory)
                        continue;
                    tagSYM *otherSym = other->memory->sym;
                    if (otherSym->home != home)
                        continue;
                    if (otherSym != sym
                        && (otherSym->offset >= sym->size + sym->offset || sym->offset >= otherSym->size + otherSym->offset))
                        continue;
                    if (other->storedAt && SbvTestBit(other->storedAt, position))
                        return 1;
                } else {
                    if (stored && MscIsTupCopy(t, 0) && t->src->get_kind() == KIND_REG
                        && (t->dst->get_kind() == KIND_MEM || t->dst->get_kind() == KIND_6)
                        && !Tuple::CmpLeafs(t->dst, memory)
                        && t->src->get_kind() == KIND_REG && t->src->sym == stored)
                        continue;
                    return 1;
                }
            }
        }
    }
    return 0;
}
