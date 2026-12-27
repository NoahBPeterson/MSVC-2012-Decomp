// The hash values of address constants and of the base of an indirect operand.
#include "accessors.h"
#include "context.h"

struct tagSYM {
    int field_0[2];                                     // 0x00
    unsigned char kind;                                 // 0x08, 1: a register
    unsigned char field_9[3];                           // 0x09
    tagSYM *base;                                       // 0x0c
    int field_10[2];                                    // 0x10
    class Tuple *def;                                   // 0x18, of the reference to a variable
    int field_1c;                                       // 0x1c
    unsigned number;                                    // 0x20
    int field_24;                                       // 0x24
    unsigned offset;                                    // 0x28
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e[6];                           // 0x0e
    unsigned ssaState : 2;                              // 0x14
    unsigned defNo : 30;                                // 0x14, the number of the definition, 0: none
    Tuple *ud_link;                                     // 0x18
    int field_1c[2];                                    // 0x1c
    tagSYM *sym;                                        // 0x24
    tagSYM *reg;                                        // 0x28
    int field_2c;                                       // 0x2c
    Tuple *src;                                         // 0x30
};

struct HshEntry {
    HshEntry *next;                                     // 0x00
    int value;                                          // 0x04
    Tuple *tuple;                                       // 0x08
};

extern const unsigned long RegAttrib[];

char *getmem(unsigned pool, unsigned size);
int SsaCmpTupleTrees(Tuple *a, Tuple *b);
int SsaOptHshLeaf(Tuple *t);
int SsaDetermineIndirBucket(Tuple *t);
Tuple *SsaDeriveLvalDef(Tuple *def);

CHECKED_READ(def)

// @ 0x1017bb50 forced 0,2,3,7,8,4,5,9,11,10,1,6
int SsaOptHshSymAddr(Tuple *t)
{
    unsigned bucket;
    if (t->kind == 4)
        bucket = t->sym->offset % 0xd3;
    else
        bucket = (t->sym->base->number + t->sym->offset) % 0xd3;
    for (HshEntry *e = tlsContext.tls_11494[bucket]; e; e = e->next) {
        if (((1 << e->tuple->kind) & 0x18) && SsaCmpTupleTrees(t, e->tuple))
            return e->value;
    }
    HshEntry *e = (HshEntry *)getmem(0x17, sizeof(HshEntry));
    ++tlsContext.tls_114a4;
    e->value = tlsContext.tls_114a4;
    e->tuple = t;
    e->next = tlsContext.tls_11494[bucket];
    tlsContext.tls_11494[bucket] = e;
    return tlsContext.tls_114a4;
}

// The mask is kept in a local for the original's `and`.
static __forceinline int IsKind(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1017c2b0 forced 0,1,2,3,4,5,6,7,9,12,16,21,23,24,25,26,8,17,19,20,10,11,18,22/13,14,15~; cse L10#7 off; cse L10#8 off
int SsaOptBucketIndirBase(Tuple *t)
{
    while (IsKind(t, 6) && Read_def(t->sym)) {
        Tuple *src = Read_def(t->sym)->src;
        if (!src || src->kind == 0xa || src->kind == 0xb)
            break;
        t = src;
    }
    if (t->kind == 6)
        return SsaDetermineIndirBucket(t);
    if (!IsKind(t, 6) && !IsKind(t, 0x60))
        return SsaOptHshLeaf(t);
    if (t->kind == 1 && t->reg && t->reg->kind == 1 && (RegAttrib[t->reg->number] & 4))
        return SsaOptHshLeaf(t);
    Tuple *def = t->ud_link;
    if (!def)
        return t->ssaState ? tlsContext.definitionHash[t->defNo] : SsaOptHshLeaf(t);
    if (def->flags & 1)
        def = t;
    else if (def->ssaState == 2)
        def = SsaDeriveLvalDef(def);
    return tlsContext.definitionHash[def->defNo];
}
