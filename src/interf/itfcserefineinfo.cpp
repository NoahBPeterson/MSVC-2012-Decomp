// build: ltcg /O2
// ItfCSERefineInfo (interf.obj): value numbers for the instructions of a block, so that equal addresses share a PAS.
// The whole-program build sees that Tuple::IsOpcodeCommutative leaves edx alone.
#include "tuple.h"
#include "accessors.h"

struct tagBV;
char *getmem(unsigned pool, unsigned size);

struct tagSYM {
    int field_0;                           // 0x00
    struct tagSYMBOL *fe;                         // 0x04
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
    unsigned value;                        // 0x38: CSE value number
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

struct CseRef;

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
    char pad_0[0xec70];
    int mergeAliases;                      // 0xec70
    char pad_ec74[0xecb4 - 0xec74];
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
// Defined here, so that the build knows its address.
__declspec(thread) TlsState tls_0;

// Stands in for the original (tuple/edits.cpp has it).
__declspec(noinline) unsigned char Tuple::IsOpcodeCommutative(unsigned long op)
{
    if (op != 0x52c && op != 0x52e) {
        if (op <= 0x530)
            return 0;
        if (op <= 0x533)
            return 1;
        if (op > 0x540)
            return 0;
        if (op <= 0x53e)
            return 0;
    }
    return 1;
}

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
    unsigned bit = (1u << kind) & 6;
    return bit;
}

static __forceinline void ClearDestInfo(CTuple *dst)
{
    unsigned mode = 0;
    tagSYM *sym = 0;
    Tuple *indir = 0;
    if (IsSymbolKind(Read_kind(dst))) {
        sym = dst->sym;
        if (sym->field_b & 0x20)
            mode = 1;
        else if ((sym->field_0 & 0x1f000) == 0x5000)
            mode = 2;
    } else if (dst->kind == 6) {
        unsigned pas = dst->field_28;
        if (ItfIndirPasIsPtr(pas))
            mode = 1;
        else if (ItfIndirPasIsFP(pas))
            mode = 2;
        indir = (Tuple *)dst;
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

// @ 0x100a42e0 open 90% regalloc: a guessed profile (counts for this function and its five inlined helpers) and a few forced choices give all but four instructions, the zero of `indir` in ClearDestInfo. With `sym` set after the two tests (tagSYM *s = dst->sym; ... sym = s;) those agree too and the forced build is byte-exact, but the plain build is then 88%; that proof needs a lines file under docs/forced, because its counts lines name the helpers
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
                    unsigned left = ItfCSEGetLeafVal((Tuple *)t->field_30);
                    if (left) {
                        unsigned right = ItfCSEGetLeafVal((Tuple *)t->field_30->next);
                        value = right ? GetBinaryVal(t->opcode, left, right) : left;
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
            if (!(Read_next(t) && KindOf(Read_next(t)) == 0xe) && !ends)
                continue;
        }
        ItfCSERememberEqIndir(first, (Tuple *)t);
        ClearSymValues();
        first = 0;
    }
    ItfCSERewriteInterf();
}
