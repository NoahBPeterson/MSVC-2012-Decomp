// build: ltcg /O2
// ItfCSERefineInfo (interf.obj): value numbers for the instructions of a block, so that equal addresses share a PAS.
// The whole-program build sees that Tuple::IsOpcodeCommutative leaves edx alone.
#include "tuple.h"
#include "accessors.h"
#include "context.h"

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

struct CseEntry {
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

struct tagBESYMTAB {
    char pad_0[0x10];
    SymChunk *head;                        // 0x10
};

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

CHECKED_READ(valueTable)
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
    for (unsigned n = 1; n < Read_nextValue(&tlsContext); n++) {
        if (((CseEntry *)Read_valueTable(&tlsContext))[n].kind == 3 && opcode == ((CseEntry *)Read_valueTable(&tlsContext))[n].opcode) {
            if (left == ((CseEntry *)Read_valueTable(&tlsContext))[n].field_8 && right == ((CseEntry *)Read_valueTable(&tlsContext))[n].field_c)
                return n;
            if (Tuple::IsOpcodeCommutative(opcode) && left == ((CseEntry *)Read_valueTable(&tlsContext))[n].field_c &&
                right == ((CseEntry *)Read_valueTable(&tlsContext))[n].field_8)
                return n;
        }
    }
    unsigned n = ItfCSEGetNextValNum();
    if (n) {
        ((CseEntry *)Read_valueTable(&tlsContext))[n].kind = 3;
        ((CseEntry *)Read_valueTable(&tlsContext))[n].opcode = opcode;
        ((CseEntry *)Read_valueTable(&tlsContext))[n].field_8 = left;
        ((CseEntry *)Read_valueTable(&tlsContext))[n].field_c = right;
    }
    return n;
}

static __forceinline unsigned GetUnaryVal(int opcode, unsigned operand)
{
    for (unsigned n = 1; n < Read_nextValue(&tlsContext); n++) {
        if (((CseEntry *)Read_valueTable(&tlsContext))[n].kind == 3 && opcode == ((CseEntry *)Read_valueTable(&tlsContext))[n].opcode &&
            operand == ((CseEntry *)Read_valueTable(&tlsContext))[n].field_8 && ((CseEntry *)Read_valueTable(&tlsContext))[n].field_c == 0)
            return n;
    }
    unsigned n = ItfCSEGetNextValNum();
    if (n) {
        ((CseEntry *)Read_valueTable(&tlsContext))[n].kind = 3;
        ((CseEntry *)Read_valueTable(&tlsContext))[n].opcode = opcode;
        ((CseEntry *)Read_valueTable(&tlsContext))[n].field_8 = operand;
        ((CseEntry *)Read_valueTable(&tlsContext))[n].field_c = 0;
    }
    return n;
}

// Gives sym its value and puts it on the list of symbols that have one.
static __forceinline void SetSymValue(tagSYM *sym, unsigned value)
{
    if (!sym->value) {
        ItfSymNode *node;
        if (Read_freeList(&tlsContext)) {
            node = Read_freeList(&tlsContext);
            tlsContext.freeList = node->next;
        } else {
            node = (ItfSymNode *)getmem(8, sizeof(ItfSymNode));
        }
        if (!tlsContext.tls_ecbc)
            tlsContext.tls_ecbc = node;
        node->sym = sym;
        node->next = tlsContext.tls_ecb8;
        tlsContext.tls_ecb8 = node;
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
        // sym is set last, as indir is below: the paths then meet before the call, and c2 loads indir there.
        tagSYM *s = dst->sym;
        if (s->field_b & 0x20)
            mode = 1;
        else if ((s->field_0 & 0x1f000) == 0x5000)
            mode = 2;
        sym = s;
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
    for (ItfSymNode *p = tlsContext.tls_ecb8; p; p = p->next)
        p->sym->value = 0;
    if (tlsContext.tls_ecb8) {
        tlsContext.tls_ecbc->next = tlsContext.freeList;
        tlsContext.freeList = tlsContext.tls_ecb8;
        tlsContext.tls_ecb8 = 0;
        tlsContext.tls_ecbc = 0;
    }
    tlsContext.nextValue = 1;
}

// @ 0x100a42e0 forced lines docs/forced/100a42e0.txt
void __fastcall ItfCSERefineInfo(tagFUNC *func)
{
    if (tlsContext.mergeAliases)
        return;
    tlsContext.valueTable = (CseEntry *)getmem(8, 0x1000);
    tlsContext.tls_ecc8 = (CseRef **)getmem(8, 0x1000);
    tlsContext.refCount = 0;
    tlsContext.tls_ecb8 = 0;
    tlsContext.tls_ecbc = 0;
    tlsContext.freeList = 0;
    tlsContext.nextValue = 1;
    Tuple *first = 0;
    for (SymChunk *chunk = tlsContext.symtab->head; chunk; chunk = chunk->next)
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
