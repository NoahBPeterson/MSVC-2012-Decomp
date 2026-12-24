// interf.obj: which parameters go global.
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

tagBV *BvAllocPbv(tagMEMPOOL pool);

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

struct PasState {
    char pad_0[0xec20];
    DEFINFO *defs;                         // 0xec20
};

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
