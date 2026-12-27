// SSA alias/optimization peepholes and driver functions.
// Offsets are read from the code of 17.00.61030.
#include "context.h"
#pragma once

struct tagBLOCK;
struct tagFUNC;
struct tagSYM;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned short type;            // 0x10
    unsigned short field_12;        // 0x12
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    union { tagBLOCK *block; unsigned char flags_1c; }; // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    union { int field_24; unsigned char field_24_byte; }; // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *field_34;                // 0x34
    int field_38;                   // 0x38
    int field_3c;

    static void InsertBefore(Tuple *where, Tuple *t);
    void set_ssa_DefNo(unsigned value);
};

void __fastcall SsaOptimize(tagFUNC *func, int, int, int, int, int, int);

// @ 0x1008b970 exact
void __fastcall SsaOptimize(tagFUNC *func, int a, int b, int c)
{
    SsaOptimize(func, 0, b, c, 0, (int)func, 0);
}

Tuple *__fastcall SsaDeriveInstrDef(Tuple *t);
Tuple *__fastcall SsaRipThroughLoad(Tuple *t);

// @ 0x1017c260 forced 0,1,2,5/3,4
Tuple *__fastcall SsaDeriveLvalDef(Tuple *t)
{
    Tuple *p = t->prev;
    if (!p || p->opcode != 0x529) {
        if (p->field_14 & ~3) {
            if (p->opcode == 0x512)
                return SsaRipThroughLoad(p);
            return SsaDeriveInstrDef(p);
        }
    }
    return t;
}

int __fastcall SsaOptBucketIndirBase(Tuple *t);
int __fastcall SsaOptHshRegOrUnaliasedSym(tagSYM *sym);

// @ 0x1017c280 forced 0,2,7/1,3,4,5,6; frame align on
int __fastcall SsaDetermineIndirBucket(Tuple *t)
{
    int v;
    if (t->src)
        v = SsaOptBucketIndirBase(t->src);
    else if (t->field_34)
        v = SsaOptBucketIndirBase(t->field_34);
    else if (t->field_2c)
        v = SsaOptHshRegOrUnaliasedSym((tagSYM *)t->field_2c);
    else {
        v = t->field_38;
        if (v < 0)
            v = -v;
    }
    return v % 0xd3;
}

struct tagBLOCK {
    int field_0;
    tagBLOCK *next;                 // 0x04
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    Tuple *field_1c;
    Tuple *field_20;
};

struct FuncBlocks {
    int field_0;
    tagBLOCK *first;                // 0x04
};

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;                 // 0x08
};

int __fastcall GrgIsDummyGlobreg(tagSYM *sym);

// @ 0x1008f580 forced 0,1,2,3,5,7,6/4
tagSYM *__fastcall SsaOptUnaliasedScalarSym(Tuple *t)
{
    if (t->kind == 2)
        return (tagSYM *)t->field_24;
    if (t->kind == 1) {
        tagSYM *sym = (tagSYM *)t->field_28;
        if (sym && sym->kind == 2 && GrgIsDummyGlobreg(sym))
            return (tagSYM *)t->field_24;
    }
    return t->field_28 ? (tagSYM *)t->field_28 : (tagSYM *)t->field_24;
}

enum SSA_CONTEXT { SSA_CONTEXT_TWO = 2 };
struct tagOPTRENAME;
tagOPTRENAME *__fastcall SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
int __fastcall SsaOptHshLeaf(Tuple *t);
tagOPTRENAME *__fastcall SsaOptTos(int hash, Tuple *t);

// @ 0x1005e850 forced 0,2,3,1
void __fastcall SsaGoptPushPhiLval(Tuple *t, tagBLOCK *block)
{
    Tuple *p = t->field_34;
    p->prev = t;
    int hash;
    if (p->kind == 7)
        hash = p->field_28;
    else
        hash = SsaOptHshLeaf(p);
    SsaOptPushDefRename(t, SSA_CONTEXT_TWO, p, hash, block);
}

void __fastcall SsaLoptRenameLval(Tuple *t, Tuple *t2, tagBLOCK *block, int arg);

// @ 0x1019aca0 forced 0,2,3/1
void __fastcall SsaLoptRenameLval(Tuple *t, Tuple *t2, tagBLOCK *block, int arg)
{
    if (t->kind == 7) {
        SsaOptPushDefRename(t2, SSA_CONTEXT_TWO, t, t->field_28, block);
    } else {
        int hash = SsaOptHshLeaf(t);
        t->prev = t2;
        SsaOptPushDefRename(t2, SSA_CONTEXT_TWO, t, hash, block);
    }
}

// SsaPotentialPRE (0x1008ee20) is in ssa_alias/potentialpre_ltcg.cpp: it needs the whole-program link.

enum SSACLASS { SSACLASS_TWO = 2 };

void __fastcall SsaVisitExpressionTree(Tuple *t);

// @ 0x1019df60 forced 0,3,4,5,6,1,2,7
void __fastcall SsaVisitExpressionTree(Tuple *t)
{
    Tuple *p = t->src;
    t->field_24_byte = 1;
    while (p) {
        if ((1 << p->kind) & 6) {
            Tuple *child = ((Tuple *)p->field_24)->prev;
            if (child && !(p->flags_1c & 0x80))
                SsaVisitExpressionTree(child);
        }
        p = p->next;
    }
}

struct SsaIndirEntry {
    SsaIndirEntry *next;            // 0x00
    int field_4;                    // 0x04
    Tuple *field_8;                 // 0x08
};

int __fastcall SsaCmpTupleTrees(Tuple *a, Tuple *b);
int __fastcall SsaOptLookupIndir(Tuple *t, int hash);

// @ 0x1017bdb0 forced 0,4,5,1,2,3,7,8,6; frame align pad
int __fastcall SsaOptLookupIndir(Tuple *t, int hash)
{
    SsaIndirEntry *e = (SsaIndirEntry *)((void **&)tlsContext.tls_1148c)[hash];
    while (e) {
        Tuple *cand = e->field_8;
        if (cand->kind == 6) {
            if (SsaCmpTupleTrees(t, cand))
                return e->field_4;
        }
        e = e->next;
    }
    return 0;
}

tagOPTRENAME *__fastcall SsaGoptProbeTos(Tuple *t, tagBLOCK *block);

// @ 0x101699b0 forced 0,5,1,2,3,6/4; reg index esi
tagOPTRENAME *__fastcall SsaGoptProbeTos(Tuple *t, tagBLOCK *block)
{
    Tuple *p = t->field_34;
    if (p->kind == 7) {
        int index = p->field_28;
        if (t->flags & 8)
            return (tagOPTRENAME *)((void **&)tlsContext.stacks)[index];
        return (tagOPTRENAME *)((void **&)tlsContext.tls_11468)[index];
    }
    return SsaOptTos(SsaOptHshLeaf(p), p);
}

void __fastcall SsaOptPutPhiInTupleStream(Tuple *t, tagBLOCK *block, SSACLASS cls);

// @ 0x101115e0 forced 0,1,2,3,4,5,7,8/6
void __fastcall SsaOptPutPhiInTupleStream(Tuple *t, tagBLOCK *block, SSACLASS cls)
{
    Tuple *p = block->field_1c;
    while ((p->kind == 0x19 || p->kind == 0x1a) && p != block->field_20)
        p = p->next;
    Tuple::InsertBefore(p, t);
    block->field_18 |= 2;
    if (cls == SSACLASS_TWO) {
        unsigned n = ++tlsContext.lastDefinition;
        t->set_ssa_DefNo(n);
        t->field_14 = (t->field_14 & ~2) | 1;
    } else {
        t->field_14 = 0;
    }
}

struct tagFUNC {
    int pad[2];
    FuncBlocks *blocks;             // 0x08
};

enum tagMEMPOOL { MEMPOOL_16 = 0x16, MEMPOOL_17 = 0x17, MEMPOOL_18 = 0x18,
                  MEMPOOL_19 = 0x19, MEMPOOL_1a = 0x1a };
void __fastcall SsaPostPass(tagFUNC *func, int a, int b);
void __fastcall freemem(tagMEMPOOL pool);

// @ 0x10065af0 exact
void __fastcall SsaOptCleanup(tagFUNC *func, int a, int b)
{
    SsaPostPass(func, a, 0);
    freemem(MEMPOOL_16);
    freemem(MEMPOOL_17);
    freemem(MEMPOOL_18);
    freemem(MEMPOOL_19);
    freemem(MEMPOOL_1a);
    tlsContext.tls_114e4 = 1;
}

struct SsaWebNode {
    SsaWebNode *next;               // 0x00
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int flags;                      // 0x18
};

struct tagBV {
    int field_0;
    unsigned char field_4;          // 0x04
};

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SsaMarkWebsOfUselessPhis(tagBLOCK *block, tagBV *bv);
void __fastcall SsaGoptPartial(tagFUNC *func);
void __fastcall SsaRemoveDeadPhis(tagFUNC *func);
void __fastcall SsaMarkInitialUselessPhis(tagFUNC *func);

// @ 0x1008e6e0 exact
void __fastcall SsaPartiallyAvailable(tagFUNC *func, int a)
{
    SsaMarkInitialUselessPhis(func);
    SsaWebNode *p = (SsaWebNode *)func->blocks;
    for (;;) {
        p = p->next;
        if (!p) break;
        p->flags &= ~1;
    }
    tagBV *bv = BvAllocPbv(MEMPOOL_19);
    bv->field_4 = 0x19;
    SsaMarkWebsOfUselessPhis((tagBLOCK *)((SsaWebNode *)func->blocks)->next, bv);
    p = (SsaWebNode *)func->blocks;
    for (;;) {
        p = p->next;
        if (!p) break;
        p->flags &= ~1;
    }
    SsaGoptPartial(func);
    SsaRemoveDeadPhis(func);
}

// @ 0x1008e730 forced 0,10,11,12,1,9,2,3,6,7,4,5,8
void __fastcall SsaMarkInitialUselessPhis(tagFUNC *func)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        Tuple *t = block->field_1c;
        while ((t = t->next) != block->field_20) {
            if (t->opcode != 0x529)
                continue;
            Tuple *s = t->src;
            while (s) {
                if (!s->prev) {
                    t->field_24_byte = 1;
                    break;
                }
                s = s->next;
            }
        }
    }
}
