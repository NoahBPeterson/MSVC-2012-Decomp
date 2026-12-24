// build: /O2
#include "tuple.h"
#include "accessors.h"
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
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)

struct Point {
    union { unsigned position; unsigned number : 29; };
    union { unsigned char kindByte; unsigned char kind : 3; };
};
// Unused arrays are chained through the storage of their first reference.
union RefSlot {
    Point point;
    struct {
        int capacity;
        RefSlot *next;
    } free;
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
    RefSlot *refs;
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
struct ThreadState {
    char pad_0[0xed30];
    tagLSRAINTERVAL *pointKills;
    int physicalDefs;
    unsigned instructionCount;
    Tuple **instructions;
    unsigned *blockByPosition;
    int symbolCount;
    tagSYM *symbols;
    RefSlot *freeRefs;
    int globalCount;
    tagSYM **globals;
    char pad_ed58[0x113f4 - 0xed58];
    tagSYM *registers;
};
extern __declspec(thread) ThreadState tls_0;

char *getmem(unsigned, unsigned);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void LsraCreatePointKill(tagSYM *, Tuple *, Tuple *);

// SbvNextEx initializes the cursor. Subsequent steps consume its remaining bits inline.
static __forceinline unsigned long nextBit(tagSBVNEXTPOS *pos)
{
    // Unlike the general iterator, this step tries only one more node.
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long word = (unsigned long)pos->remaining;
    unsigned long base = 0;
    if (!word) {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    bit += base + pos->node->firstBit;
    pos->remaining &= BIT_clear_masks[bit & 63];
    return bit;
}

CHECKED_READ(kind)
CHECKED_READ(reg)

// An existing register assignment is eligible only when it names a machine register.
static __forceinline bool hasMachineRegister(Tuple *dst)
{
    return Read_kind(dst) == KIND_REG && Read_reg(dst) && Read_reg(dst)->kind == 1;
}

static __forceinline RefSlot *GetReferences(int &capacity)
{
    if (tls_0.freeRefs) {
        RefSlot **link = &tls_0.freeRefs;
        for (RefSlot *refs = *link; refs; refs = *link) {
            if (refs->free.capacity >= capacity) {
                *link = refs->free.next;
                capacity = refs->free.capacity;
                return refs;
            }
            link = &refs->free.next;
        }
    }
    return (RefSlot *)getmem(8, capacity * sizeof(RefSlot));
}

static __forceinline void AppendReference(tagLSRAINTERVAL *iv, unsigned pos, unsigned char kind)
{
    Point point;
    point.number = pos;
    point.kind = kind;
    if (iv->capacity <= iv->count + 1) {
        int capacity = (unsigned)iv->capacity < 2 ? 2 : 2 * iv->capacity;
        RefSlot *refs = GetReferences(capacity);
        // The copy loop spans the entire old allocation, including spare slots.
        for (int i = 0; i < iv->capacity; ++i)
            refs[i] = iv->refs[i];
        RefSlot *old = iv->refs;
        if (old) {
            old->free.capacity = iv->capacity;
            old->free.next = tls_0.freeRefs;
            tls_0.freeRefs = old;
        }
        iv->refs = refs;
        iv->capacity = capacity;
    }
    iv->refs[iv->count].point = point;
    ++iv->count;
}

// As in LsraAllocInterval, initialize the packed position and the low kind byte.
static __forceinline Point EmptyPoint()
{
    Point p;
    p.position = 0;
    p.kindByte = 0;
    return p;
}

// The set operand uses the inlined form of LsraCreatePointKill. Check both
// single registers and register sets that precede this operand.
static __forceinline void AddSetKill(tagSYM *reg, Tuple *instr, Tuple *stop)
{
    for (Tuple *op = instr->dst; op && op != stop; op = op->next) {
        if (hasMachineRegister(op) && op->reg->base == reg)
            return;
        if (op->kind == 10) {
            tagSBVNEXTPOS pos;
            for (unsigned long bit = SbvNextEx((tagBV *)op->sym, &pos);
                 bit != ~0UL; bit = SbvNextEx(0, &pos)) {
                if (tls_0.registers[bit].base == reg)
                    return;
            }
        }
    }

    tagLSRAINTERVAL *kill = (tagLSRAINTERVAL *)getmem(8, sizeof(tagLSRAINTERVAL));
    kill->sym = 0;
    kill->end = EmptyPoint();
    kill->start = EmptyPoint();
    kill->regId = reg->number;
    kill->start.number = kill->end.number = instr->field_2c;
    kill->start.kind = kill->end.kind = 3;
    kill->nextKill = tls_0.pointKills;
    tls_0.pointKills = kill;
}

// Number instructions backwards and record definitions before uses at each position.
// @ 0x10090a50 open 92% regalloc: forcing dst and src to get their registers first (prio first, dst in edi), globals last and seen in eax removes about half of the difference; about twenty register lines leave the index of the copy loop (in memory in the original, which gives the frame its 0x60 bytes), the thread block in the free-list search and the block order
void LsraBuildLocalIntervals(tagFUNC *func)
{
    tls_0.pointKills = 0;
    unsigned seen = 0;
    for (tagBLOCK *b = func->blocks->next; b; b = b->next) {
        for (Tuple *instr = b->last->prev; instr != b->first; instr = instr->prev) {
            if (!(instr->flags & TUPLE_IS_INSTR))
                continue;
            unsigned pos = tls_0.instructionCount - ++seen;
            tls_0.instructions[pos] = instr;
            tls_0.blockByPosition[pos] = b->number;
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
                        AppendReference(iv, pos, 2);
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
                            AddSetKill(tls_0.registers[bit].base, instr, dst);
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
                    AppendReference(iv, pos, 1);
                }
            }
        }
    }

    // Publish just the symbols whose endpoints belong to different blocks.
    tls_0.globalCount = 0;
    tagSYM *globals = 0;
    for (tagSYM *sym = tls_0.symbols; sym; sym = sym->next) {
        Point start = sym->interval->start;
        Point end = sym->interval->end;
        if (tls_0.blockByPosition[start.number] != tls_0.blockByPosition[end.number]) {
            sym->index = tls_0.globalCount++;
            sym->nextGlobal = globals;
            globals = sym;
        }
    }
    if (globals) {
        tls_0.globals = (tagSYM **)getmem(8, tls_0.globalCount * sizeof(tagSYM *));
        for (; globals; globals = globals->nextGlobal)
            tls_0.globals[globals->index] = globals;
    }
}
