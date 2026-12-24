// interf.obj: PAS lists, parameter globality and CSE info refinement.
#include "tuple.h"
#include <intrin.h>
#include "accessors.h"

// ---------------------------------------------------------------------------
// Sparse bit vectors and their node pools
// ---------------------------------------------------------------------------

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
    union {
        int field_4;
        signed char pool;                   // +4: the memory pool of the set
    };
};

enum tagMEMPOOL { PERMANENT = 0, PASPOOL = 5, INTERF = 8, TEMP = 9 };

extern const unsigned __int64 BIT_masks[];
extern int tls_index;

tagSBV *SbvAlloc(tagBV *bv);
tagBV *BvAllocPbv(tagMEMPOOL pool);
char *getmem(unsigned pool, unsigned size);
int ItfPasInterf(unsigned a, unsigned b);

// ---------------------------------------------------------------------------
// BuildPASListForIndex
// ---------------------------------------------------------------------------

// The compiler's thread state from offset 8 of the thread block.
extern __declspec(thread) char tls_8[];

struct PasState {
    char pad_0[0x448];
    tagSBV *freeNodes[47];                  // 0x448: free sparse nodes by pool
    tagSBV *lastNodes[47];                  // 0x504: last node of each pool
    char pad_5c0[0xebbc - 0x5c0];
    unsigned count;                        // 0xebbc: highest PAS index
    tagBV **pasLists;                      // 0xebc0: sparse set per PAS index
    char pad_ebc4[0xebec - 0xebc4];
    tagBV **pasIndexSyms;                  // 0xebec: PAS index is in use
    tagBV *pasBits;                        // 0xebf0: PAS indices with a set
    char pad_ebf4[0xec20 - 0xebf4];
    struct DEFINFO *defs;                  // 0xec20
    unsigned firstIndirect;                // 0xec24
    char pad_ec28[0xec40 - 0xec28];
    unsigned pasCount;                     // 0xec40
    char pad_ec44[0xec60 - 0xec44];
    unsigned globalStart;                  // 0xec60
};

static __forceinline int hasPasBit(tagBV *bv, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV *node = bv->head;
    while (node) {
        if (node->firstBit >= base) {
            if (node->firstBit == base)
                return (node->bits & BIT_masks[index & 63]) != 0;
            break;
        }
        node = node->next;
    }
    return 0;
}

// The word for `base`, added through the ordinary node allocator.
static __forceinline tagSBV *findOrInsertWord(tagBV *bv, unsigned base)
{
    tagSBV **link = &bv->head;
    tagSBV *node;
    while ((node = *link) != 0) {
        if (node->firstBit >= base) {
            if (node->firstBit == base)
                return node;
            break;
        }
        link = &node->next;
    }
    node = SbvAlloc(bv);
    node->firstBit = base;
    node->next = *link;
    *link = node;
    return node;
}

// Set one bit through the ordinary node allocator.
static __forceinline void setPasBit(tagBV *bv, unsigned index)
{
    tagSBV *node = findOrInsertWord(bv, index & ~63u);
    node->bits |= BIT_masks[index & 63];
}

// Set one bit, reserving the node from the pool inline.
static __forceinline void setPasBitInline(PasState *st, tagBV *bv, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node && node->firstBit < base) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->firstBit != base) {
        int pool = bv->pool;
        node = st->freeNodes[pool];
        if (node) {
            st->freeNodes[pool] = node->next;
        } else {
            node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
            tagSBV *item = node + 1, *end = node + 9;
            st->freeNodes[pool] = item;
            while (item < end) {
                item->next = item + 1;
                ++item;
            }
            st->lastNodes[pool] = end;
            end->next = 0;
        }
        node->next = 0;
        node->bits = 0;
        node->firstBit = base;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[index & 63];
}

CHECKED_READ(globalStart)
CHECKED_READ(firstIndirect)

#pragma optimize("t", on)
// @ 0x100de1f0 open 84% regalloc: with `recalc s271 on; recalc s272 on` (the two range bounds stay in memory) and about ten register lines all but 11 of the instructions agree; the original keeps st in ebx, spilled in parts, and i in edi. Also tried, with `build: ltcg` and the thread block defined whole (st is then `lea reg, [eax+8]`, as in the original): 84% plain; two searches over forced lines from `counts entry=0 bi@13.0=0:0:0 fill` still leave well over 100 lines different. Reading `&tls_0.state` again for setPasBitInline gives 85% there but is further off when forced
void __fastcall BuildPASListForIndex(unsigned index, unsigned next)
{
    PasState *st = (PasState *)tls_8;
    __assume(st != 0);
    unsigned count = st->count;
    unsigned limit = st->pasCount;
    if (!st->pasLists[index]) {
        tagBV *list = BvAllocPbv(PERMANENT);
        list->pool = 0;
        st->pasLists[index] = list;
    }
    setPasBit(st->pasLists[index], index);
    for (unsigned i = next; i <= count; i++) {
        if (i == index)
            continue;
        if (!hasPasBit(st->pasBits, i))
            continue;
        if (i < limit && !st->pasIndexSyms[i])
            continue;
        if (Read_globalStart(st) <= index && index < Read_firstIndirect(st) &&
            Read_globalStart(st) <= i && i < Read_firstIndirect(st))
            continue;
        if (!ItfPasInterf(index, i))
            continue;
        if (!st->pasLists[i]) {
            tagBV *list = BvAllocPbv(PERMANENT);
            list->pool = 0;
            st->pasLists[i] = list;
        }
        setPasBit(st->pasLists[index], i);
        setPasBitInline(st, st->pasLists[i], index);
    }
}
#pragma optimize("", on)

// ---------------------------------------------------------------------------
// Symbols, tuples and the thread state
// ---------------------------------------------------------------------------

struct tagFUNC;

struct BottomUpInformation {
    char pad_0[0x14];
    tagBV *field_14;                       // 0x14: the function's PAS vector
private:
    bool CanWriteRealValue();
    friend void __fastcall ItfFlagParamsGoingGlobal(tagFUNC *, unsigned, unsigned);
};

struct FunctionInfo {
    char pad_0[0x50];
    BottomUpInformation bottomUp;          // 0x50
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x3b];
    unsigned field_3b : 5;                 // 0x3b: tuple kind of the symbol
    unsigned field_3b_5 : 27;
    char pad_3f[0x19];
    FunctionInfo *info;                    // 0x58
};
#pragma pack(pop)

struct tagSYM {
    int field_0;                           // 0x00
    tagSYMBOL *fe;                         // 0x04
    union {
        int field_8;
        struct {
            unsigned char kind;            // 0x08
            unsigned char flags;           // 0x09: bit 1, address taken
            unsigned char field_a;         // 0x0a
            unsigned char field_b;         // 0x0b
        };
    };
    tagSYM *field_c;                       // 0x0c
    tagSYM *field_10;                      // 0x10
    char pad_14[0x24];
    union {
        tagBV *pasBv;                      // 0x38: PAS pool vector of the symbol
        unsigned value;                    // 0x38: CSE value number
    };
    char pad_3c[0x28];
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                          // 0x1c
};

struct tagFUNC {
    tagSYMBOL *sym;                        // 0x00
    int field_4;                           // 0x04
    tagBLOCK **blocks;                     // 0x08
};

struct DEFINFO {
    tagSYM *sym;
    unsigned field_4;
    tagBV *field_8;
    unsigned field_c;
    Tuple *instruction;
    unsigned field_14;
};

struct tagSBVNEXTPOS {
    char bytes[12];
};

struct LeafValue {
    unsigned char kind;                    // 0x00
    char pad_1[3];
    union {
        tagSYM *sym;
        int opcode;                        // 0x04
    };
    int field_8;                           // 0x08
    int field_c;                           // 0x0c
};

struct ItfSymNode {
    ItfSymNode *next;
    tagSYM *sym;
};

struct CseRef {
    int field_0;
    Tuple *tuple;
    long delta;
    CseRef *next;
    CseRef *offsets;
};

struct SymChunk {
    SymChunk *next;                        // 0x00
    tagSYM *end;                           // 0x04
    char pad_8[4];
    tagSYM symbols[1];                     // 0x0c
};

struct SymTable {
    char pad_0[0x10];
    SymChunk *head;                        // 0x10
};

struct TlsState {
    char pad_0[0xec28];
    DEFINFO *defs;                         // 0xec28
    char pad_ec2c[0xec70 - 0xec2c];
    int mergeAliases;                      // 0xec70
    char pad_ec74[0xec88 - 0xec74];
    tagBV *pasInterf;                      // 0xec88
    char pad_ec8c[0xecb4 - 0xec8c];
    LeafValue *values;                     // 0xecb4
    ItfSymNode *head;                      // 0xecb8
    ItfSymNode *tail;                      // 0xecbc
    ItfSymNode *freeList;                  // 0xecc0
    unsigned nextValue;                    // 0xecc4
    CseRef **refs;                         // 0xecc8
    unsigned refCount;                     // 0xeccc
    char pad_ecd0[0x11534 - 0xecd0];
    SymTable *syms;                        // 0x11534
};
extern __declspec(thread) TlsState tls_0;

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
unsigned char SbvOrWithChange(tagBV *dst, tagBV *src);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void SbvSetBit(tagBV *bv, unsigned long bit);
void SbvFreeList(tagBV *bv);
void SbvCopy(tagBV *dst, tagBV *src);
void SbvFree(tagBV *bv);

// ---------------------------------------------------------------------------
// ItfFlagParamsGoingGlobal
// ---------------------------------------------------------------------------

CHECKED_READ(field_8)

// The definitions table, through a pointer to the thread's state at offset 8.
static __forceinline DEFINFO *definition(unsigned index)
{
    PasState *st = (PasState *)((char *)&tls_0 + 8);
    __assume(st != 0);
    return st->defs + index;
}

// @ 0x10051b90 forced 0,1,3,4,5,6,56,57,58,8,9,10,11,12,13,14,15,16,17,35,36,37,38,18,19,24,25,26,27,28,53,54,66,73,74,29,50,51,59,60,61,62,63,64,65,2,22,23,49,30,55,31,70,71,72,7,32,33,34,69,67,68,75,76,20,21,39,40,41,42,43,44,45,46,47,48,52; conv ?CanWriteRealValue@BottomUpInformation@@AAE_NXZ dead=0; speed off; counts entry=1000 bi@1.0=0:0:0 fill; spill k0; reg _hi$1 ebx; reg t817#1 ecx; reg _v$1#1 esi; reg _t$1#1 ecx; reg t779 eax; swap 207; swap 212; swap 213; swap 225; swap 224; reg t785 eax; reg _lo$1#2 eax; prio _newBv$1 last; swap 220; reg t790 eax; reg t781 eax
void __fastcall ItfFlagParamsGoingGlobal(tagFUNC *func, unsigned lo, unsigned hi)
{
    Tuple *t = (*func->blocks)->first;
    while (t->kind != 0x17)
        t = t->next;
    Tuple *p;
    for (p = t->parameters; p; p = p->next) {
        tagSYM *sym = (tagSYM *)p->sym;
        if (!(sym->flags & 2) && !sym->field_c->field_10) {
            unsigned kind = sym->fe->field_3b;
            if ((kind == 3 || kind == 0xc || kind == 4) && !definition(sym->pasBv->field_4)->field_14)
                break;
        }
    }
    if (!p) {
        if (func->field_4) {
            tagBV *bv = BvAllocPbv(PASPOOL);
            bv->pool = 5;
            SbvSetBit(bv, 0);
            if (func->sym->info->bottomUp.CanWriteRealValue())
                func->sym->info->bottomUp.field_14 = bv;
        }
        return;
    }

    unsigned changed;
    do {
        changed = 0;
        for (unsigned i = lo; i < hi; i++) {
            if (SbvTestBit(tls_0.pasInterf, i) && Read_field_8(&tls_0.defs[i]))
                changed |= SbvOrWithChange(tls_0.pasInterf, Read_field_8(&tls_0.defs[i]));
        }
    } while (changed);

    tagSBVNEXTPOS pos2;
    tagBV *newBv = BvAllocPbv(TEMP);
    newBv->pool = 9;
    for (unsigned i = lo; i < hi; i++) {
        if (tls_0.defs[i].field_14 && Read_field_8(&tls_0.defs[i])) {
            for (unsigned v = SbvNextEx(Read_field_8(&tls_0.defs[i]), &pos2); v != (unsigned)-1; v = SbvNextEx(0, &pos2)) {
                if (!tls_0.defs[v].field_14) {
                    SbvSetBit(newBv, v);
                    tls_0.defs[v].field_14 = 1;
                }
            }
        }
    }

    tagBV *work = BvAllocPbv(TEMP);
    work->pool = 9;
    while (newBv->head) {
        SbvFreeList(work);
        tagSBVNEXTPOS pos;
        for (unsigned v = SbvNextEx(newBv, &pos); v != (unsigned)-1; v = SbvNextEx(0, &pos)) {
            if (Read_field_8(&tls_0.defs[v])) {
                for (unsigned w = SbvNextEx(Read_field_8(&tls_0.defs[v]), &pos2); w != (unsigned)-1;
                     w = SbvNextEx(0, &pos2)) {
                    if (!tls_0.defs[w].field_14) {
                        SbvSetBit(work, w);
                        tls_0.defs[w].field_14 = 1;
                    }
                }
            }
        }
        SbvCopy(newBv, work);
    }
    SbvFree(newBv);
    SbvFree(work);

    tagBV *bv = BvAllocPbv(PASPOOL);
    bv->pool = 5;
    unsigned n;
    if (!func->field_4) {
        n = 0;
    } else {
        SbvSetBit(bv, 0);
        n = 1;
    }
    for (p = t->parameters; p; p = p->next, n++) {
        tagSYM *sym = (tagSYM *)p->sym;
        if (!(sym->flags & 2) && !sym->field_c->field_10) {
            unsigned kind = sym->fe->field_3b;
            if ((kind == 3 || kind == 0xc || kind == 4) && !tls_0.defs[sym->pasBv->field_4].field_14)
                SbvSetBit(bv, n);
        }
    }
    if (func->sym->info->bottomUp.CanWriteRealValue())
        func->sym->info->bottomUp.field_14 = bv;
}

// ---------------------------------------------------------------------------
// ItfCSERefineInfo
// ---------------------------------------------------------------------------

// The tuple as this code reads it: tuple.h has no field_30.
struct CTuple {
    void *vtable;                          // 0x00
    CTuple *next;                          // 0x04
    int opcode;                            // 0x08
    unsigned char kind;                    // 0x0c
    unsigned char flags;                   // 0x0d
    char pad_e[0x16];
    tagSYM *sym;                           // 0x24
    union {
        int field_28;
        tagSYM *reg;
    };
    union {
        int field_2c;
        Tuple *parameters;
    };
    CTuple *field_30;                      // 0x30
    CTuple *src;                           // 0x34
    CTuple *dst;                           // 0x38
};

unsigned ItfCSEGetLeafVal(Tuple *t);
unsigned ItfCSEGetNextValNum();
void ItfCSEClearInfo(tagSYM *sym, Tuple *t, unsigned mode);
void ItfCSERememberEqIndir(Tuple *first, Tuple *t);
void ItfCSERewriteInterf();
unsigned char ItfIndirPasIsPtr(unsigned pas);
unsigned char ItfIndirPasIsFP(unsigned pas);

CHECKED_READ(values)
CHECKED_READ(nextValue)
CHECKED_READ(freeList)
CHECKED_READ(next)
CHECKED_READ(kind)

static __forceinline unsigned char KindOf(CTuple *t)
{
    unsigned char kind = Read_kind(t);
    __assume(kind < 0x20);
    return kind;
}

// The value number of a two-operand tuple, a new one when no earlier tuple computes the same.
static __forceinline unsigned GetBinaryVal(int opcode, unsigned left, unsigned right)
{
    for (unsigned n = 1; n < Read_nextValue(&tls_0); n++) {
        if (Read_values(&tls_0)[n].kind == 3 && opcode == Read_values(&tls_0)[n].opcode) {
            if (left == Read_values(&tls_0)[n].field_8 && right == Read_values(&tls_0)[n].field_c)
                return n;
            if (Tuple::IsOpcodeCommutative(opcode) && left == Read_values(&tls_0)[n].field_c &&
                right == Read_values(&tls_0)[n].field_8)
                return n;
        }
    }
    unsigned n = ItfCSEGetNextValNum();
    if (n) {
        Read_values(&tls_0)[n].kind = 3;
        Read_values(&tls_0)[n].opcode = opcode;
        Read_values(&tls_0)[n].field_8 = left;
        Read_values(&tls_0)[n].field_c = right;
    }
    return n;
}

static __forceinline unsigned GetUnaryVal(int opcode, unsigned operand)
{
    for (unsigned n = 1; n < Read_nextValue(&tls_0); n++) {
        if (Read_values(&tls_0)[n].kind == 3 && opcode == Read_values(&tls_0)[n].opcode &&
            operand == Read_values(&tls_0)[n].field_8 && Read_values(&tls_0)[n].field_c == 0)
            return n;
    }
    unsigned n = ItfCSEGetNextValNum();
    if (n) {
        Read_values(&tls_0)[n].kind = 3;
        Read_values(&tls_0)[n].opcode = opcode;
        Read_values(&tls_0)[n].field_8 = operand;
        Read_values(&tls_0)[n].field_c = 0;
    }
    return n;
}

// Gives sym its value and puts it on the list of symbols that have one.
static __forceinline void SetSymValue(tagSYM *sym, unsigned value)
{
    if (!sym->value) {
        ItfSymNode *node;
        if (Read_freeList(&tls_0)) {
            node = Read_freeList(&tls_0);
            tls_0.freeList = node->next;
        } else {
            node = (ItfSymNode *)getmem(8, sizeof(ItfSymNode));
        }
        if (!tls_0.tail)
            tls_0.tail = node;
        node->sym = sym;
        node->next = tls_0.head;
        tls_0.head = node;
    }
    sym->value = value;
}

static __forceinline unsigned IsSymbolKind(unsigned char kind)
{
    unsigned bit = 1u << kind;
    bit &= 6;
    return bit;
}

static __forceinline void ClearDestInfo(CTuple *dst)
{
    tagSYM *sym = 0;
    Tuple *indir = 0;
    unsigned mode = 0;
    if (IsSymbolKind(Read_kind(dst))) {
        sym = dst->sym;
        if (sym->field_b & 0x20)
            mode = 1;
        else if ((sym->field_0 & 0x1f000) == 0x5000)
            mode = 2;
    } else if (dst->kind == 6) {
        indir = (Tuple *)dst;
        unsigned pas = dst->field_28;
        if (ItfIndirPasIsPtr(pas))
            mode = 1;
        else if (ItfIndirPasIsFP(pas))
            mode = 2;
    }
    ItfCSEClearInfo(sym, indir, mode);
}

static __forceinline void ClearSymValues()
{
    for (ItfSymNode *p = tls_0.head; p; p = p->next)
        p->sym->value = 0;
    if (tls_0.head) {
        tls_0.tail->next = tls_0.freeList;
        tls_0.freeList = tls_0.head;
        tls_0.head = 0;
        tls_0.tail = 0;
    }
    tls_0.nextValue = 1;
}

#pragma optimize("t", on)
// @ 0x100a42e0 open 84% regalloc: the original keeps the table offset in edx over the call of IsOpcodeCommutative, which leaves edx alone: it wants a ltcg file with that body; layout: the profile repeats the call of ItfCSEClearInfo in each branch. Tried: that ltcg file (/O2, the body of IsOpcodeCommutative in it, the thread block defined whole) is 83% plain, 81% with ItfCSEClearInfo called in each branch of ClearDestInfo, but with `counts entry=0 fill` it is nearer than this one, and the version with the repeated calls is the nearest; a search over registers, spills and counts from there did not finish it. Other spellings of the list and kind reads change nothing
void __fastcall ItfCSERefineInfo(tagFUNC *func)
{
    if (tls_0.mergeAliases)
        return;
    tls_0.values = (LeafValue *)getmem(8, 0x1000);
    tls_0.refs = (CseRef **)getmem(8, 0x1000);
    tls_0.refCount = 0;
    tls_0.head = 0;
    tls_0.tail = 0;
    tls_0.freeList = 0;
    tls_0.nextValue = 1;
    Tuple *first = 0;
    for (SymChunk *chunk = tls_0.syms->head; chunk; chunk = chunk->next)
        for (tagSYM *e = chunk->symbols; e < chunk->end; e++)
            if (e->kind != 0x10)
                e->value = 0;

    for (CTuple *t = (CTuple *)(*func->blocks)->first; t; t = t->next) {
        int ends = 1;
        if (!first)
            first = (Tuple *)t;
        if (t->flags & 1) {
            CTuple *dst = t->src;
            if (dst && (!Read_next(dst) || KindOf(Read_next(dst)) == 0xb)) {
                unsigned value = 0;
                switch (t->opcode) {
                case 0x52c: case 0x52d: case 0x52e: case 0x52f:
                case 0x530: case 0x531: case 0x532: case 0x533:
                case 0x534: case 0x535: case 0x536: case 0x537:
                case 0x53d: {
                    value = ItfCSEGetLeafVal((Tuple *)t->field_30);
                    if (value) {
                        unsigned right = ItfCSEGetLeafVal((Tuple *)t->field_30->next);
                        if (right)
                            value = GetBinaryVal(t->opcode, value, right);
                    }
                    break;
                }
                case 0x50d: case 0x512: case 0x513: case 0x514:
                case 0x515: case 0x516: case 0x517: {
                    unsigned operand = ItfCSEGetLeafVal((Tuple *)t->field_30);
                    if (operand)
                        value = GetUnaryVal(t->opcode, operand);
                    break;
                }
                case 0x510:
                    value = ItfCSEGetLeafVal((Tuple *)t->field_30);
                    break;
                }
                if (value) {
                    ends = 0;
                    if (IsSymbolKind(dst->kind) && dst->sym->kind == 3)
                        SetSymValue(dst->sym, value);
                    else
                        ClearDestInfo(dst);
                }
            }
        }
        if ((Read_next(t) && KindOf(Read_next(t)) == 0xe) || ends) {
            ItfCSERememberEqIndir(first, (Tuple *)t);
            ClearSymValues();
            first = 0;
        }
    }
    ItfCSERewriteInterf();
}
#pragma optimize("", on)
