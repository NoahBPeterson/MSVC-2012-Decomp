// Record a lifetime definition for a symbol used by a tuple (managed back end).
#include "tuple.h"

struct tagBV {
    int field_0;
    unsigned char field_4;                          // +4 size byte (set to 8 below)
};

struct SymInfo {
    char field_0[0x10];
    int field_10;
    char field_14[0xc];
    unsigned field_20;                              // bit number tested in the TLS bit vector
};

struct DefNode {
    DefNode *next;                                  // +0
    tagBV *defs;                                    // +4
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // +8
    unsigned char flags;                            // +9
    char field_a[2];
    SymInfo *info;                                  // +0xc
    char field_10[0x28];
    DefNode *defs;                                  // +0x38
};

struct CheckTls {
    char field_0[0x11478];
    tagBV *bits;                                    // +0x11478
};
extern __declspec(thread) CheckTls tls_8;

unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
enum tagMEMPOOL { MEMPOOL_8 = 8 };              // pool number; only its mangled name matters here
tagBV *BvAllocPbv(tagMEMPOOL);
tagBV *WvmGetDefLifetime(tagSYM *, unsigned);
void WvmGetRelatedDefs(tagSYM *, tagBV *, Tuple *);
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x101f69b0 exact
void WvmCheckForLifeDef(Tuple *tup, Tuple *other)
{
    unsigned typeBit = 1 << tup->type.BaseType();
    typeBit &= 0x1e;
    if (!typeBit)
        return;
    tagSYM *sym = tup->sym;
    SymInfo *info = sym->info;
    CheckTls *state = &tls_8;
    __assume(state != 0);
    if (SbvTestBit(state->bits, info->field_20))
        return;
    if (info->field_10)
        return;
    if (sym->flags & 2)
        return;
    unsigned char kind = sym->kind;
    if (kind != 3 && kind != 4 && kind != 5 && kind != 6)
        return;
    if (tup->operandFlags & 0x100)
        return;
    unsigned operand = tup->field_14;
    if (!(operand & 3))
        return;
    operand >>= 2;
    if (WvmGetDefLifetime(sym, operand))
        return;
    tagBV *bv = BvAllocPbv(MEMPOOL_8);
    bv->field_4 = 8;
    SbvSetBit(bv, operand);
    WvmGetRelatedDefs(sym, bv, other);
    DefNode *node = (DefNode *)getmem(8, 8);
    node->defs = bv;
    node->next = sym->defs;
    sym->defs = node;
}
