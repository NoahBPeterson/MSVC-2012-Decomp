// SSA peepholes: late pattern rewrites.
#include "tuple.h"
#include "context.h"

// @ 0x10112630 forced 0,1,2,4,5,3
void SsaMarkIndirPhi(Tuple *phi, Tuple *operand)
{
    if (operand->kind == 6 || (operand->kind == 7 && (operand->prev->flags & 8)))
        phi->flags |= 8;
    else
        phi->flags &= ~8;
}

// @ 0x101e5610 exact
Tuple *SsaDeriveInstrDef(Tuple *t)
{
    if (t->field_14 & 3)
        return t;
    return (Tuple *)t->field_14;
}

// @ 0x101e60e0 exact
Tuple *SsaRipThroughLoad(Tuple *t)
{
    Tuple *src = t->src;
    if (src->field_14 & ~3u)
        return src;
    return src->prev;
}

// @ 0x101e5620 exact
int SsaGoptDeriveRvalDefNo(Tuple *t)
{
    int v = t->field_14;
    if (v & 3)
        return (unsigned)v >> 2;
    Tuple *p = (Tuple *)v;
    if ((unsigned char)p->field_14 & 3)
        return (unsigned)p->field_14 >> 2;
    return (unsigned)((Tuple *)p->field_14)->field_14 >> 2;
}

struct tagKillAct {
    struct SsaKillObject *object;                      // field_0
    tagKillAct *next;                                  // field_4
};

struct SsaKillObject {
    int state;                                         // field_0; 3 means killed
    int field_4[4];
    tagKillAct *child;                                 // field_14
};

// @ 0x101e5fc0 exact
void SsaOptKillWith(tagKillAct *act)
{
    for (; act; act = act->next) {
        SsaKillObject *obj = act->object;
        if (!obj || obj->state == 3)
            break;
        tagKillAct *child = obj->child;
        obj->state = 3;
        if (child)
            SsaOptKillWith(child);
    }
}

struct tagSYM;
struct tagBLOCK;

int SsaOptHshRegOrUnaliasedSym(tagSYM *sym);

// @ 0x101e5f90 forced frame align pad
void SsaOptKillRegSetElement(tagSYM *sym, Tuple *t1, Tuple *t2, tagBLOCK *block)
{
    SsaKillObject *obj = ((SsaKillObject **&)tlsContext.killsBySymbol)[SsaOptHshRegOrUnaliasedSym(sym)];
    if (obj)
        obj->state = 3;
}

struct tagOPTRENAME {
    int state;                                         // field_0; 3 means killed
    int field_4;
    Tuple *field_8;
    int field_c;
    int field_10;
};

Tuple *SsaObtainTosAndOperandsForPhi(Tuple *t, tagOPTRENAME **out);

int SsaOptHshLeaf(Tuple *t);
tagOPTRENAME *SsaOptTos(int hash, Tuple *t);

// @ 0x101e60a0 exact
void SsaOptRenamePhiArg(Tuple *t, int n)
{
    tagOPTRENAME *def;
    Tuple *list = SsaObtainTosAndOperandsForPhi(t, &def);
    if (!def)
        return;
    if (def->state == 3)
        return;
    Tuple *p = list;
    while (n != 0) {
        p = p->next;
        --n;
    }
    p->prev = def->field_8;
    ++def->field_10;
}

// @ 0x101e5a30 exact
Tuple *SsaObtainTosAndOperandsForPhi(Tuple *phi, tagOPTRENAME **out)
{
    Tuple *src = phi->src;
    if (src->kind == 7) {
        int idx = src->field_28;
        if (phi->flags & 8)
            *out = (tagOPTRENAME *)((void **&)tlsContext.stacks)[idx];
        else
            *out = (tagOPTRENAME *)((char **&)tlsContext.tls_11468)[idx];
    } else {
        *out = SsaOptTos(SsaOptHshLeaf(src), src);
    }
    return src;
}

enum SSA_CONTEXT {
    SSA_CONTEXT_ONE = 1,
};

int SsaOptIgnoreOperation(Tuple *t);
int SsaOptHshInstr(Tuple *t);
tagOPTRENAME *SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
void SsaThreadKillActions(Tuple *t, tagOPTRENAME *renamed, int flag);

// @ 0x101e6040 forced shrinkwrap off
void SsaOptRenameOperation(Tuple *t, tagBLOCK *block)
{
    if (SsaOptIgnoreOperation(t))
        return;
    int hash = SsaOptHshInstr(t);
    tagOPTRENAME *def = SsaOptTos(hash, t);
    if (def && def->state != 3) {
        t->field_14 = (int)def->field_8;
        ++def->field_10;
        return;
    }
    tagOPTRENAME *renamed = SsaOptPushDefRename(t, SSA_CONTEXT_ONE, t, hash, block);
    SsaThreadKillActions(t, renamed, 1);
}

int SsaGoptDeriveRvalDefNo(Tuple *t);

// @ 0x101e57b0 forced shrinkwrap off
void SsaGoptRenameOperation(Tuple *t, tagBLOCK *block)
{
    if (SsaOptIgnoreOperation(t))
        return;
    if (!(t->field_14 & ~3u))
        return;
    int defno = SsaGoptDeriveRvalDefNo(t);
    tagSYM *sym = ((tagSYM **&)tlsContext.definitionHash)[defno];
    int hash = (int)sym;
    tagOPTRENAME *def = SsaOptTos(hash, t);
    if (def && def->state != 3) {
        t->field_14 = (int)def->field_8;
        ++def->field_10;
        return;
    }
    tagOPTRENAME *renamed = SsaOptPushDefRename(t, SSA_CONTEXT_ONE, t, hash, block);
    SsaThreadKillActions(t, renamed, 2);
}

char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);

// The thread block slots used below, reached from the block start (`tlsContext`).

// @ 0x101e5830 exact
void SsaIncreaseCurrentVarLimit()
{
    int newLimit = tlsContext.tls_11498 * 2;
    if (((void **&)tlsContext.stacks)) {
        void **old = ((void **&)tlsContext.stacks);
        void **arr = (void **)getmem(0x18, newLimit * 4);
        ((void **&)tlsContext.stacks) = arr;
        memcpy(arr, old, tlsContext.tls_11498 * 4);
    }
    if (((char **&)tlsContext.tls_11468)) {
        char **old = ((char **&)tlsContext.tls_11468);
        char **arr = (char **)getmem(0x18, newLimit * 4);
        ((char **&)tlsContext.tls_11468) = arr;
        memcpy(arr, old, tlsContext.tls_11498 * 4);
    }
    tlsContext.tls_11498 = newLimit;
}

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;                                // field_8
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    void *field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;
    char field_24[0x20];
    unsigned char field_44;
};

struct ScalarList {
    int field_0;
    int field_4;
    int field_8;
    ScalarList *field_c;
    ScalarList *field_10;
};

int ItfPartialInterf(Tuple *a, Tuple *b);
tagSYM *SsaOptUnaliasedScalarSym(Tuple *t);

// @ 0x101e58c0 exact
void SsaKillCurrentUnaliasedScalars(Tuple *t)
{
    int hash = SsaOptHshLeaf(t);
    SsaKillObject *obj = ((SsaKillObject **&)tlsContext.killsBySymbol)[hash];
    if (obj && obj->child)
        SsaOptKillWith(obj->child);
    ScalarList *p = (ScalarList *)SsaOptUnaliasedScalarSym(t)->field_c;
    while (p) {
        int h2 = SsaOptHshLeaf(t);
        SsaKillObject *obj2 = ((SsaKillObject **&)tlsContext.killsBySymbol)[h2];
        if (obj2 && ItfPartialInterf((Tuple *)obj->field_4[1], (Tuple *)obj2->field_4[1]))
            SsaOptKillWith(obj2->child);
        p = p->field_10;
    }
}

struct HshEntry {
    HshEntry *field_0;
    int field_4;
    void *field_8;
};

// @ 0x101e5ce0 exact
int SsaOptHshRegOrUnaliasedSym(tagSYM *sym)
{
    void **pfield = &sym->field_c;
    tagSYM *field_c = (tagSYM *)*pfield;
    unsigned bucket = field_c->field_20 % 0xd3;
    HshEntry *p = (HshEntry *)((void **&)tlsContext.tls_11490)[bucket];
    while (p) {
        tagSYM *k = (tagSYM *)p->field_8;
        if (tlsContext.renamesParts) {
            if (field_c->field_20 == k->field_20 && ((tagSYM *)*pfield)->kind == k->kind)
                return p->field_4;
        } else {
            if (sym->field_20 == k->field_20 && sym->kind == k->kind)
                return p->field_4;
        }
        p = p->field_0;
    }
    HshEntry *n = (HshEntry *)getmem(0x17, 0xc);
    tlsContext.lastSymbol++;
    n->field_4 = tlsContext.lastSymbol;
    n->field_8 = tlsContext.renamesParts ? *pfield : (void *)sym;
    n->field_0 = (HshEntry *)((void **&)tlsContext.tls_11490)[bucket];
    ((void **&)tlsContext.tls_11490)[bucket] = n;
    return tlsContext.lastSymbol;
}

struct tagSBVNEXTPOS { int field_0, field_4, field_8; };
struct tagBV { int field_0[9]; };
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);

// @ 0x101e5ff0 forced conv ?SsaOptKillRegSetElement@@YIXPAUtagSYM@@PAVTuple@@1PAUtagBLOCK@@@Z dead=1,2,3; frame align pad
void SsaOptKillWithRegSet(Tuple *t1, Tuple *t2, tagBLOCK *block)
{
    tagBV *bv = (tagBV *)t1->field_24;
    tagSBVNEXTPOS pos;
    unsigned long idx = SbvNextEx(bv, &pos);
    while (idx != -1) {
        tagSYM *sym = (tagSYM *)(((char *&)tlsContext.registers) + idx * 100);
        SsaOptKillRegSetElement(sym, t1, t2, block);
        idx = SbvNextEx(0, &pos);
    }
}

// @ 0x101e5db0 exact
int SsaOptIgnoreOperation(Tuple *t)
{
    if (t->opcode == 0x50d)
        return 1;
    if (t->kind == 0x15 && t->opcode == 0x555)
        return 1;
    return t->opcode == 0x510 || t->opcode == 0x553 || t->opcode == 0x54e ||
           t->opcode == 0x528 || t->opcode == 0x51e || t->opcode == 0x512 ||
           t->opcode == 0x546 || t->opcode == 0x547 || t->opcode == 0x545 ||
           t->kind == 0x14;
}

int SsaDetermineIndirBucket(Tuple *t);
int SsaCmpTupleTrees(Tuple *a, Tuple *b);

struct SsaHashNode {
    SsaHashNode *next;                                // 0x0
    int hash;                                         // 0x4
    Tuple *tuple;                                     // 0x8
};

// @ 0x101e5a80 exact
int SsaOptHshEa(Tuple *t)
{
    int bucket = SsaDetermineIndirBucket(t);
    SsaHashNode *p = ((SsaHashNode **&)tlsContext.tls_11494)[bucket];
    while (p) {
        if (p->tuple->kind == 5 && SsaCmpTupleTrees(t, p->tuple) != 0)
            return p->hash;
        p = p->next;
    }
    SsaHashNode *n = (SsaHashNode *)getmem(0x17, 0xc);
    tlsContext.tls_114a4++;
    n->hash = tlsContext.tls_114a4;
    n->tuple = t;
    n->next = ((SsaHashNode **&)tlsContext.tls_11494)[bucket];
    ((SsaHashNode **&)tlsContext.tls_11494)[bucket] = n;
    return tlsContext.tls_114a4;
}

extern const unsigned long RegAttrib[];
Tuple *SsaDeriveLvalDef(Tuple *t);
int SsaCmpOpLeafs(Tuple *a, Tuple *b);

// Two returns keep the masks as values (docs/codegen.md, a kind test).
static __forceinline int LeafKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The `__assume`, true because t was just read, makes the compiler shift again.
static __forceinline int MemRefKind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool TrackedSource(Tuple *leaf)
{
    if (!LeafKind(leaf) && !MemRefKind(leaf))
        return false;
    return !(leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 &&
             (RegAttrib[leaf->reg->field_20] & 4));
}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

static __forceinline bool ScalarSource(Tuple *leaf)
{
    if (NoCodeGenPass.value)
        return leaf->kind == 1 || (leaf->kind == 2 && (leaf->sym->field_44 & 4));
    if (leaf->kind == 1)
        return true;
    if (leaf->kind != 2)
        return false;
    tagSYM *sym = leaf->sym;
    if (((tagSYM *)sym->field_c)->field_10)
        return false;
    // Compare the class in memory at each test, as in the scalar checks in core.cpp.
    volatile unsigned char *kind = &sym->kind;
    return (*kind == 3 || *kind == 4 || *kind == 5 || *kind == 6)
        && (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}
