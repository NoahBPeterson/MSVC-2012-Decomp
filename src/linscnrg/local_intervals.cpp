// build: ltcg
// Build the references and end points of the intervals, and find the symbols that live in more than one block.
#include "tuple.h"
#include "accessors.h"
// Inlined operations on the sparse bit vectors from bitvect/storage.h.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_clear_masks[];
extern const unsigned long RegAttrib[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagBV { tagSBV *head; };
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)

// A position with its kind: 1 a use, 2 a definition, 3 a kill. The kind occupies three bits of the second word.
struct Point {
    union { unsigned position; unsigned number : 29; };
    union { unsigned char kindByte; unsigned char kind : 3; };
    Point() {}
    __forceinline Point(unsigned p, unsigned char k) : position(p), kindByte(k) {}
};
// An array of references that is no longer in use, chained through its own storage.
struct FreePoints {
    int capacity;
    FreePoints *next;
};
struct tagLSRAINTERVAL {
    union {
        tagSYM *sym;
        tagLSRAINTERVAL *nextKill;
    };
    Point start, end;
    unsigned regId;
    int assigned;
    int count, capacity;
    Point *refs;
    char pad_28[8];
};
struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    tagSYM *base;
    char pad_10[0x10];
    unsigned long number;
    char pad_24[0x10];
    tagSYM *next;
    unsigned index;
    tagLSRAINTERVAL *interval;
    tagSYM *nextGlobal;
    char pad_44[0x20];
};
struct tagBLOCK {
    tagBLOCK *prev, *next;
    char pad_8[0x14];
    Tuple *first, *last;
    char pad_24[0x94];
    unsigned number;
};
struct tagFUNC {
    int field_0, field_4;
    tagBLOCK *blocks;
};
struct LsraState {
    char pad_0[0xed28];
    tagLSRAINTERVAL *pointKills;
    int physicalDefs;
    unsigned instructionCount;
    Tuple **instructions;
    unsigned *blockByPosition;
    int symbolCount;
    tagSYM *symbols;
    FreePoints *freeRefs;
    int globalCount;
    tagSYM **globals;
    char pad_ed58[0x113f4 - 0xed58];
    tagSYM *registers;                          // by register number
};
struct ThreadState {
    char pad_0[8];
    LsraState state;
};
__declspec(thread) ThreadState tls_0;           // defined here: the whole-program link knows its place

char *getmem(unsigned pool, unsigned bytes);

// Stand-in with its body: the whole-program link has to see which registers it changes. The second caller keeps it out of
// line.
__declspec(noinline) unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining, high = (unsigned long)(pos->remaining >> 32);
    unsigned long bit, word;
    if (low) {
        bit = 0;
        word = low;
    } else {
        bit = 32;
        word = high;
    }
    unsigned long offset;
    if (_BitScanForward(&offset, word)) {
        offset += bit;
        bit = pos->node->firstBit;
        bit += offset;
        pos->remaining &= BIT_clear_masks[bit & 63];
        return bit;
    }
    return ~0UL;
}
unsigned long __fastcall NextOther(tagBV *bv)
{
    tagSBVNEXTPOS pos;
    unsigned long bit = SbvNextEx(bv, &pos);
    return bit + SbvNextEx(0, &pos);
}
void LsraCreatePointKill(tagSYM *, Tuple *, Tuple *);

// SbvNextEx initializes the cursor. Subsequent steps consume its remaining bits inline.
static __forceinline unsigned long nextBit(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining, high = (unsigned long)(pos->remaining >> 32);
    unsigned long bit, word;
    if (low) {
        bit = 0;
        word = low;
    } else {
        bit = 32;
        word = high;
    }
    unsigned long offset;
    if (_BitScanForward(&offset, word)) {
        offset += bit;
        bit = pos->node->firstBit;
        bit += offset;
        pos->remaining &= BIT_clear_masks[bit & 63];
    } else {
        bit = ~0UL;
    }
    return bit;
}

CHECKED_READ(kind)
CHECKED_READ(reg)

// An existing register assignment is eligible only when it names a machine register.
static __forceinline bool hasMachineRegister(Tuple *dst)
{
    return Read_kind(dst) == KIND_REG && Read_reg(dst) && Read_reg(dst)->kind == 1;
}

static __forceinline LsraState *State()
{
    LsraState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// An array for `capacity` references: the first one on the free list that is large enough, or a new one. `kind` is the kind
// of the reference to append. It only separates the copy for definitions from the copy for uses: the two run with other
// frequencies in the original.
template<unsigned char kind>
static __forceinline Point *GetReferences(int &capacity)
{
    if (tls_0.state.freeRefs) {
        FreePoints **link = &tls_0.state.freeRefs;
        for (FreePoints *refs = tls_0.state.freeRefs; refs; refs = *link) {
            if (refs->capacity >= capacity) {
                *link = refs->next;
                capacity = refs->capacity;
                return (Point *)refs;
            }
            link = &refs->next;
        }
    }
    return (Point *)getmem(8, capacity * sizeof(Point));
}

// Append a reference and double the array when it is full.
template<unsigned char kind>
static __forceinline void AppendReference(tagLSRAINTERVAL *iv, unsigned pos)
{
    Point point;
    point.number = pos;
    point.kind = kind;
    if (iv->capacity <= iv->count + 1) {
        int capacity = (unsigned)iv->capacity < 2 ? 2 : 2 * iv->capacity;
        Point *refs = GetReferences<kind>(capacity);
        // The copy loop spans the entire old allocation, including spare slots.
        for (int i = 0; i < iv->capacity; ++i)
            refs[i] = iv->refs[i];
        FreePoints *old = (FreePoints *)iv->refs;
        if (old) {
            old->capacity = iv->capacity;
            old->next = tls_0.state.freeRefs;
            tls_0.state.freeRefs = old;
        }
        iv->refs = refs;
        iv->capacity = capacity;
    }
    iv->refs[iv->count] = point;
    ++iv->count;
}

// LsraAllocInterval from alloc.cpp.
static __forceinline tagLSRAINTERVAL *AllocInterval(tagSYM *sym)
{
    tagLSRAINTERVAL *iv = (tagLSRAINTERVAL *)getmem(8, sizeof(tagLSRAINTERVAL));
    iv->sym = sym;
    iv->start = Point(0, 0);
    iv->end = Point(0, 0);
    return iv;
}

// LsraCreatePointKill from pointkill.cpp: a single-position kill, unless a preceding destination covers the register.
static __forceinline void CreatePointKill(tagSYM *reg, Tuple *instr, Tuple *stop)
{
    for (Tuple *op = instr->dst; op && op != stop; op = op->next) {
        if (op->kind == KIND_REG && op->reg && op->reg->kind == 1 && op->reg->base == reg)
            return;
        if (op->kind == 10) {
            tagSBVNEXTPOS pos;
            for (unsigned long id = SbvNextEx((tagBV *)op->sym, &pos); id != ~0UL; id = SbvNextEx(0, &pos)) {
                if (tls_0.state.registers[id].base == reg)
                    return;
            }
        }
    }

    tagLSRAINTERVAL *kill = AllocInterval(0);
    kill->regId = reg->number;
    unsigned position = instr->field_2c;
    kill->start.number = kill->end.number = position;
    kill->start.kind = kill->end.kind = 3;
    kill->nextKill = tls_0.state.pointKills;
    tls_0.state.pointKills = kill;
}

// Number instructions backwards and record definitions before uses at each position.
// @ 0x10090a50 forced 0,1,2,3,4,5,6,7,8,9,10,11,13,14,15,16,17,18,19,20,21,104,105,106,107,24,25,26,27,28,29,30,31,23,32,33,34,35,36,37,38,39,40,41,57,58,59,60,61,62,63,64,65,66,67,68,100,42,43,44,45,46,47,48,49,50,51,52,120,54,55,127,56,12~,22,69,70,71,72,73,74,75,76,77,78,79,80,81,82,95,96,97,98,113,108,83,84,85,86,87,88,89,90,91,92,93,109,110,111,112,118,119,99,114,101,102,103,116,117,53,125,126~,115,94/121,122,123,124; lines docs/forced/10090a50.txt
void LsraBuildLocalIntervals(tagFUNC *func)
{
    unsigned seen = 0;
    tls_0.state.pointKills = 0;
    for (tagBLOCK *b = func->blocks->next; b; b = b->next) {
        for (Tuple *instr = b->last->prev; instr != b->first; instr = instr->prev) {
            if (!(instr->flags & TUPLE_IS_INSTR))
                continue;
            unsigned pos = tls_0.state.instructionCount - ++seen;
            tls_0.state.instructions[pos] = instr;
            tls_0.state.blockByPosition[pos] = b->number;
            instr->field_2c = pos;

            for (Tuple *dst = instr->dst; dst; dst = dst->next) {
                if (Read_kind(dst) == KIND_REG && (!Read_reg(dst) || hasMachineRegister(dst))) {
                    tagSYM *sym = dst->sym;
                    if (sym->kind == 1) {
                        if (!(RegAttrib[sym->number] & 2))
                            LsraCreatePointKill(sym, instr, dst);
                        continue;
                    }
                    if (Read_reg(dst) && (RegAttrib[Read_reg(dst)->number] & 2))
                        continue;
                    tagLSRAINTERVAL *iv = sym->base->interval;
                    if (Read_reg(dst)) {
                        iv->regId = Read_reg(dst)->base->number;
                        iv->assigned = 1;
                    } else {
                        AppendReference<2>(iv, pos);
                    }
                    if (!iv->start.kind || iv->start.number > pos) {
                        iv->start.number = pos;
                        iv->start.kind = 2;
                    }
                } else if (dst->kind == 10) {
                    tagSBVNEXTPOS cursor;
                    for (unsigned long bit = SbvNextEx((tagBV *)dst->sym, &cursor);
                         bit != ~0UL; bit = nextBit(&cursor)) {
                        if (!(RegAttrib[bit] & 2))
                            CreatePointKill(State()->registers[bit].base, instr, dst);
                    }
                }
            }

            for (Tuple *src = instr->src; src; src = src->next) {
                if (Read_kind(src) != KIND_REG)
                    continue;
                // The source symbol-kind test is only on the assigned path.
                if (Read_reg(src) && (!hasMachineRegister(src) || src->sym->kind == 1))
                    continue;
                if (Read_reg(src) && (RegAttrib[Read_reg(src)->number] & 2))
                    continue;
                tagLSRAINTERVAL *iv = src->sym->base->interval;
                if (!iv->end.kind || iv->end.number < pos) {
                    iv->end.number = pos;
                    iv->end.kind = 1;
                }
                if (Read_reg(src)) {
                    iv->regId = Read_reg(src)->base->number;
                    iv->assigned = 1;
                } else {
                    AppendReference<1>(iv, pos);
                }
            }
        }
    }

    // Publish just the symbols whose endpoints belong to different blocks.
    tls_0.state.globalCount = 0;
    tagSYM *globals = 0;
    for (tagSYM *sym = tls_0.state.symbols; sym; sym = sym->next) {
        Point start = sym->interval->start;
        Point end = sym->interval->end;
        if (tls_0.state.blockByPosition[start.number] != tls_0.state.blockByPosition[end.number]) {
            sym->index = tls_0.state.globalCount++;
            sym->nextGlobal = globals;
            globals = sym;
        }
    }
    if (globals) {
        tls_0.state.globals = (tagSYM **)getmem(8, tls_0.state.globalCount * sizeof(tagSYM *));
        for (; globals; globals = globals->nextGlobal)
            tls_0.state.globals[globals->index] = globals;
    }
}
