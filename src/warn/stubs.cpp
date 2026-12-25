// Warning passes (warn.obj): the search for uses of a symbol after an instruction, and the recursive use search.
// The declarations are written out here, as far as these functions use them.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "accessors.h"
enum tagMEMPOOL { };

struct tagBV {
    char field_0[4];
    unsigned char pool;                                 // 0x04
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x3b];
    unsigned storageClass : 5;                          // 0x3b
    unsigned char field_3f_0 : 5;                       // 0x3f
    unsigned char field_3f_5 : 1;

    int IsRecorded()
    {
        int recorded = field_3f_5;
        __assume(recorded < 2);
        return recorded;
    }
};
#pragma pack(pop)

struct tagSYM {
    char pad_0[4];
    tagSYMBOL *symbol;                                  // 0x04
    char pad_8[4];
    tagSYM *base;                                       // 0x0c: the symbol this one is a part of
    char pad_10[8];
    int field_18;                                       // 0x18
    char pad_1c[8];
    int size;                                           // 0x24
    int offset;                                         // 0x28
    char pad_2c[0x0c];
    unsigned long index;                                // 0x38: among the symbols checked for missing assignments
};

class Tuple;

// One edge of the flow graph.
struct tagBLOCKLIST {
    tagBLOCKLIST *next;                                 // 0x00
    char pad_4[8];
    struct tagBLOCK *block;                             // 0x0c
    unsigned flags;                                     // 0x10
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    char pad_4[8];
    tagBLOCKLIST *succs;                                // 0x0c
    char pad_10[8];
    unsigned flags;                                     // 0x18
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char pad_24[0xb8 - 0x24];
    unsigned long number;                               // 0xb8
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    char pad_e[0x18 - 0x0e];
    Tuple *prev;                                        // 0x18
    char pad_1c[4];
    unsigned short line;                                // 0x20
    char pad_22[2];
    union {
        tagSYM *sym;                                    // 0x24
        struct {
            unsigned char uses;                         // 0x24: what an instruction reads
            unsigned char sets;                         // 0x25: and what it writes
        };
    };
    int callee;                                         // 0x28
    char pad_2c[4];
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    char pad_38[4];
    struct CALLTARGETS *targets;                        // 0x3c

    static tagBLOCK *FindBlock(Tuple *t);
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
    static Tuple *FindUse(Tuple *t, Tuple **use);
};

struct tagTUPLELIST {
    Tuple *tup;                                         // 0x00
    tagTUPLELIST *next;                                 // 0x04
};

enum { TUPLE_IS_INSTR = 1 };
enum { OP_ASSIGN_ADDR = 0x510 };

#define KIND_BIT(t) (1 << (t)->kind)

char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

// The walk of WarnFindMultipleUse; a use it cannot follow ends it with 0.
static __forceinline int FindMultipleUse(Tuple *t, tagSYM *sym, tagTUPLELIST **list)
{
    int found = 0;
    *list = 0;
    Tuple *start = t->next;
    tagBLOCK *block = Tuple::FindBlock(t);
    tagBV *killed = BvAllocPbv((tagMEMPOOL)8);
    killed->pool = 8;
    tagBV *reached = BvAllocPbv((tagMEMPOOL)8);
    reached->pool = 8;
    SbvSetBit(reached, block->number);
    do {
        unsigned long number = block->number;
        if (!SbvTestBit(killed, number) || SbvTestBit(reached, number)) {
            for (Tuple *tup = block->first->next; tup != block->last; tup = tup->next) {
                if (!tup)
                    break;
                if (start) {
                    if (start != tup)
                        continue;
                    start = 0;
                }
                if (tup->flags & TUPLE_IS_INSTR) {
                    if (Tuple::FindSrcSym(tup, sym)) {
                        Tuple *use = tup;
                        if (tup->opcode == OP_ASSIGN_ADDR) {
                            Tuple *dst = tup->dst;
                            if (!(KIND_BIT(dst) & 6) || !dst->sym->field_18)
                                return 0;
                            use = Tuple::FindUse(tup, 0);
                        }
                        if (use) {
                            tagTUPLELIST *entry = (tagTUPLELIST *)getmem(8, 8);
                            entry->next = *list;
                            entry->tup = use;
                            *list = entry;
                            found = 1;
                        }
                    }
                    if (Tuple::FindDstSym(tup, sym)) {
                        SbvSetBit(killed, number);
                        break;
                    }
                } else if (KIND_BIT(tup) & 0xffe && KIND_BIT(tup) & 6) {
                    tagSYM *other = tup->sym;
                    if (other == sym
                        || other->base == sym->base && other->offset < sym->size + sym->offset
                            && sym->offset < other->size + other->offset) {
                        SbvSetBit(killed, number);
                        break;
                    }
                }
            }
        }
        bool fromReached = SbvTestBit(reached, number) != 0;
        for (tagBLOCKLIST *succ = block->succs; succ; succ = succ->next)
            if (!fromReached)
                SbvSetBit(killed, succ->block->number);
            else
                SbvSetBit(reached, succ->block->number);
        block = block->next;
    } while (block);
    return found;
}

// @ 0x101ec340 forced reg t386 eax; frame align pad; order 0 5 < 1 < 4
int WarnFindMultipleUse(Tuple *t, tagSYM *sym, tagTUPLELIST **list)
{
    int found = FindMultipleUse(t, sym, list);
    _ReadWriteBarrier();
    if (!found)
        *list = 0;
    return found;
}

struct CALLTARGET {
    char pad_0[0x14];
    tagSYMBOL *symbol;                                  // 0x14
};
struct CALLTARGETS {
    CALLTARGET *first;                                  // 0x00
};

struct tagFUNC {
    char pad_0[0x48];
    int firstLine;                                      // 0x48
};

extern __declspec(thread) unsigned long tls_dcb0;       // the line for messages
extern __declspec(thread) unsigned tls_dcbc;            // the line of the current instruction
extern __declspec(thread) int tls_dce0;                 // whether uninitialised uses are recorded for /RTCu
extern __declspec(thread) tagSYM **tls_11558;           // the symbols by index

int ApparentlyLegalUseBeforeDef(Tuple *t, Tuple *use);
void RtcUninitAddSym(tagSYM *sym);
tagSYM *SSGetBESym(tagSYMBOL *symbol);
unsigned short *und_namew(tagSYMBOL *symbol, int);
void __cdecl warning(unsigned level, int number, ...);

CHECKED_READ(line)
CHECKED_READ(uses)
CHECKED_READ(sets)
CHECKED_READ(sym)
CHECKED_READ(offset)
CHECKED_READ(prev)

static __forceinline bool Overlaps(tagSYM *a, tagSYM *b)
{
    return a->base == b->base
        && (a == b || a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// The symbol an index stands for. The assertion on the reference makes no code; it keeps each read of the table's address a
// read of its own, as in the original.
static __forceinline tagSYM *AutoSym(unsigned long index)
{
    tagSYM **&syms = tls_11558;
    __assume(&syms != 0);
    return syms[index];
}

// The same for a symbol's offset, which the original reads again for the second compare below.
static __forceinline int OffsetOf(tagSYM *sym)
{
    int &offset = sym->offset;
    __assume(&offset != 0);
    return offset;
}

// The byte ranges of Overlaps, for a symbol and an index. The original has the end of the symbol before it looks the other
// one up.
static __forceinline bool SharesBytes(tagSYM *sym, unsigned long index)
{
    if (OffsetOf(sym) >= AutoSym(index)->size + Read_offset(AutoSym(index)))
        return false;
    int end = sym->size + sym->offset;
    if (AutoSym(index)->offset >= end)
        return false;
    return true;
}

enum { OP_CATCH_BEGIN = 0x5a3, OP_CATCH_END = 0x5a4, OP_CATCH_CALL = 0x5ae };

// Whether some path from the start of this block uses the symbol before anything assigns it.
// @ 0x101ebf70 forced frame align on
int RecursivelyFindUseWithoutDef(tagFUNC *func, tagBLOCK *block, unsigned long index)
{
    int level = 0;
    block->flags |= 2;
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if (t->opcode == OP_CATCH_BEGIN)
            level++;
        else if (t->opcode == OP_CATCH_END)
            level--;
        else if (t->opcode == OP_CATCH_CALL) {
            if (t->callee)
                level++;
            else
                level--;
        }
        if (level > 0)
            continue;
        if (!(t->flags & TUPLE_IS_INSTR) || !(Read_uses(t) || Read_sets(t)))
            continue;
        tls_dcbc = Read_line(t);
        if (Read_line(t))
            tls_dcb0 = Read_line(t) + func->firstLine;
        if (Read_uses(t) || Read_sets(t) && (Read_sets(t) & 2)) {
            for (Tuple *src = t->src; src; src = src->next) {
                if ((src->kind == 2 || src->kind == 3 && !(Read_sets(t) & 2)) && Read_sym(src)->index) {
                    if (Read_sym(src)->index != index)
                        continue;
                    unsigned long base = tls_11558[index]->base->index;
                    if (!ApparentlyLegalUseBeforeDef(t, src)) {
                        if (tls_dce0) {
                            RtcUninitAddSym(tls_11558[index]);
                            if (tls_11558[base]->base->symbol->field_3f_5)
                                return 1;
                        }
                        warning(4, 0x2bd, und_namew(tls_11558[base]->symbol, 1));
                        tagSYMBOL *symbol = tls_11558[base]->symbol;
                        if (symbol->storageClass == 3 || symbol->storageClass == 4 || symbol->storageClass == 0xc)
                            warning(4, 0x2bf, und_namew(symbol, 1));
                    }
                    return 1;
                }
                if (src->kind == 3) {
                    tagSYM *sym = src->sym;
                    if (!sym->index)
                        continue;
                    if (tls_dce0 && sym->base->symbol->IsRecorded())
                        return 1;
                    if (sym->base == AutoSym(index)->base && (sym == AutoSym(index) || SharesBytes(sym, index))
                        && t->opcode != 0x52b)
                        return 0;
                }
            }
        }
        unsigned char sets = Read_sets(t);
        if (sets) {
            tagSYM *sym = tls_11558[index];
            if (sets & 8)
                return 0;
            if (sets & 4) {
                if (Overlaps(SSGetBESym(t->targets->first->symbol), sym))
                    return 0;
            } else if (sets & 1) {
                for (Tuple *dst = t->dst; dst; dst = dst->next)
                    if (dst->kind == 2 && dst->sym->index && Overlaps(dst->sym, sym))
                        return 0;
            }
        }
    }
    for (;;) {
        tagBLOCK *best = 0;
        int lowest = 100000;
        for (tagBLOCKLIST *succ = block->succs; succ; succ = succ->next) {
            tagBLOCK *to = succ->block;
            int number = to->number;
            if (number == -1)
                continue;
            if (block->last && Read_prev(block->last) && Read_prev(block->last)->opcode == 0x54e)
                continue;
            if (!(to->flags & 2) && (succ->flags & 1) && number < lowest) {
                lowest = number;
                best = to;
            }
        }
        if (!best)
            return 0;
        if (RecursivelyFindUseWithoutDef(func, best, index) == 1)
            return 1;
    }
}
