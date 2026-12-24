// SSA alias analysis: which operands are renamed, and the rename stacks (ssa_alias.obj).
#include "alias.h"
#include "accessors.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

CHECKED_READ(next)

struct TLSBLOCK {
    char field_0[0xf5b4];
    unsigned char renameIndirs;                     // 0xf5b4
    char field_f5b5[0x11460 - 0xf5b5];
    tagOPTRENAME **stacks;                          // 0x11460
    tagOPTRENAME **scalarStacks;                    // 0x11464
    tagOPTRENAME **instrStacks;                     // 0x11468
    char field_1146c[0x11488 - 0x1146c];
    int *defHash;                                   // 0x11488: the stack that a definition number is on
};
extern __declspec(thread) TLSBLOCK tls_0;

// The same block from its offset 8 on: some reads go through a pointer to that.
struct SSASTATE {
    char field_8[0xf5b4 - 8];
    unsigned char renameIndirs;                     // 0xf5b4
    char field_f5b5[0x11460 - 0xf5b5];
    tagOPTRENAME **stacks;                          // 0x11460
    tagOPTRENAME **scalarStacks;                    // 0x11464
    tagOPTRENAME **instrStacks;                     // 0x11468
};
extern __declspec(thread) SSASTATE tls_8;
static __forceinline SSASTATE *State()
{
    SSASTATE *state = &tls_8;
    __assume(state != 0);
    return state;
}

int SsaOptHshLeaf(Tuple *t);
tagOPTRENAME *SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *leaf, int hash, tagBLOCK *block);

// Whether the leaf is a register or a variable that nothing else can reach. The order of the class tests differs
// from one copy of this to the next, so every function names the one it has first.
static __forceinline bool NotShared(tagSYM *sym)
{
    return !(sym->bits9 & 2) || !(sym->bitsA & 0x80);
}

static __forceinline tagOPTRENAME *Pop(tagOPTRENAME **stacks, int n)
{
    tagOPTRENAME *top = stacks[n];
    stacks[n] = top->below;
    return top;
}

static __forceinline bool IsScalar3456(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (NoCodeGenPass.value)
        return kind == 1 || kind == 2 && leaf->sym->bits44 & 4;
    if (kind == 1)
        return true;
    if (kind != 2)
        return false;
    tagSYM *sym = leaf->sym;
    if (sym->owner->field_10)
        return false;
    // volatile: the original compares the class in memory each time.
    volatile unsigned char *cls = &sym->kind;
    return (*cls == 3 || *cls == 4 || *cls == 5 || *cls == 6) && NotShared(sym);
}

static __forceinline bool IsScalar5346(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (NoCodeGenPass.value)
        return kind == 1 || kind == 2 && leaf->sym->bits44 & 4;
    if (kind == 1)
        return true;
    if (kind != 2 || leaf->sym->owner->field_10)
        return false;
    unsigned char cls = leaf->sym->kind;
    return (cls == 5 || cls == 3 || cls == 4 || cls == 6) && NotShared(leaf->sym);
}

static __forceinline bool IsScalar4536(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (NoCodeGenPass.value)
        return kind == 1 || kind == 2 && leaf->sym->bits44 & 4;
    if (kind == 1)
        return true;
    if (kind != 2 || leaf->sym->owner->field_10)
        return false;
    unsigned char cls = leaf->sym->kind;
    return (cls == 4 || cls == 5 || cls == 3 || cls == 6) && NotShared(leaf->sym);
}

// The same with the symbol read again after the first test.
static __forceinline bool IsScalarReread(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (NoCodeGenPass.value)
        return kind == 1 || kind == 2 && leaf->sym->bits44 & 4;
    if (kind == 1)
        return true;
    if (kind != 2 || leaf->sym->owner->field_10)
        return false;
    tagSYM *sym = *(tagSYM *volatile *)&leaf->sym;
    volatile unsigned char *cls = &sym->kind;
    return (*cls == 3 || *cls == 4 || *cls == 5 || *cls == 6) && NotShared(sym);
}

// @ 0x101696d0 forced 0,5,23,24,25,6,7,8,12,13,9,10,11,1,2,3,4,14,15,16,21,17,18,19,20/22; speed on; reg _sym$1 esi; reg s25 edx; reg s26 edx; reg t386 ecx
tagOPTRENAME *SsaGoptPopDef(Tuple *t, Tuple *leaf, tagBLOCK *block)
{
    tagOPTRENAME **stacks;
    unsigned char kind = leaf->kind;
    if (IsScalar3456(leaf)) {
        stacks = tls_0.scalarStacks;
    } else if (leaf->flags & 1 || kind == 5) {
        stacks = tls_0.instrStacks;
    } else if (kind == 7) {
        if (leaf->link->flags & 8)
            stacks = State()->stacks;
        else
            stacks = State()->instrStacks;
        return Pop(stacks, leaf->number);
    } else {
        stacks = tls_0.stacks;
    }
    return Pop(stacks, tls_0.defHash[leaf->defNo]);
}

static __forceinline void PushEntry(Tuple *t, Tuple *leaf, tagBLOCK *block)
{
    int hash = SsaOptHshLeaf(leaf);
    SsaOptPushDefRename(t, SSA_CONTEXT_1, leaf, hash, block);
}

// @ 0x1005e540 forced 0,25,26,43,27,32,33,34,35,39,41,42,24,44,53,28,29,30,31,1,23,2,3,7,12,13,14,15,19,22,40~,20,21,16,17,18/4,5,6,8,9,10,11,36,37,38,45,46,47,48,49,50,51,52
void SsaLoptPushEntryTup(Tuple *t, tagBLOCK *block, SSACLASS cls)
{
    Tuple *leaf = t->parameters;
    if (cls == SSACLASS_ALIASED) {
        for (; leaf; leaf = leaf->next)
            if (IsTracked(leaf) && !IsScalar5346(leaf))
                PushEntry(t, leaf, block);
    } else if (cls == SSACLASS_UNALIASED) {
        for (; leaf; leaf = leaf->next)
            if (IsScalar5346(leaf))
                PushEntry(t, leaf, block);
    } else {
        for (; leaf; leaf = leaf->next)
            if (IsTracked(leaf))
                PushEntry(t, leaf, block);
    }
}

#pragma optimize("t", on)      // the profile had it compiled for speed
// @ 0x1016f160 forced 0,1,2,3,21,22,23,24,25,26,27,28,30,35,45,46,47,48,49,36,37,38,42,43,44,39,40,41,4,9,10,11,12,13,16,19,20,17,18,14,15/5,6,7,8,29,31,32,33,34; reg _lists$1 edi; cse L15#2 off; reg _end$1 ebx; frame align pad; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void SsaOptimizeAliasedEnd(tagFUNC *func)
{
    Tuple *end = func->blocks->tail->last;
    Tuple *next;
    for (Tuple *t = func->blocks->head->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x529) {
            Tuple *leaf = t->dst;
            if (!IsScalarReread(leaf)) {
                Tuple::Remove(t, 0);
                continue;
            }
            if (Read_next(leaf)) {
                Tuple::RemoveDst(t, Read_next(leaf));
                continue;
            }
        }
        int lists = 0;
        for (Tuple *leaf = t->src; leaf || lists++ == 0 && (leaf = t->dst); leaf = leaf->next)
            if (IsTracked(leaf) && !IsScalar4536(leaf)) {
                leaf->tag = 0;
                leaf->link = 0;
            }
    }
}
#pragma optimize("", on)

// @ 0x101e5640 forced conv ?SsaGoptPopDef@@YIPAUtagOPTRENAME@@PAVTuple@@0PAUtagBLOCK@@@Z dead=0,2; cse L9#6 off; cse L9#5 off; cse L9#4 off; cse L9#11 off; cse L9#10 off
tagOPTRENAME *SsaGoptPopTup(Tuple *t, tagBLOCK *block)
{
    tagOPTRENAME *top = 0;
    if (t->opcode != 0x529) {
        if (t->tag & 3)
            SsaGoptPopDef(t, t, block);
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (KindIn(leaf, 6) && leaf->sym->def && leaf->kind != 1)
                continue;
            if ((KindIn(leaf, 6) || KindIn(leaf, 0x60)) && !IsFixedReg(leaf) && leaf->tag & 3 && !IsScalar3456(leaf))
                SsaGoptPopDef(t, leaf, block);
        }
    }
    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
        if (KindIn(leaf, 6) && leaf->sym->def && leaf->kind != 1)
            continue;
        if (((KindIn(leaf, 6) || 1 << leaf->kind & 0x60) && !IsFixedReg(leaf) || t->opcode == 0x529 && leaf->kind == 7)
            && leaf->tag & 3)
            top = SsaGoptPopDef(t, leaf, block);
    }
    return top;
}

// The same, tested as two sets of classes.
static __forceinline bool IsTrackedSplit(Tuple *leaf)
{
    return (1 << leaf->kind & 6 || 1 << leaf->kind & 0x60) && !IsFixedReg(leaf);
}

#pragma optimize("t", on)      // the profile had it compiled for speed
// @ 0x1005b4e0 open 90% layout: one byte differs with _def$2 eax, t500 ecx, t501 ecx and the block order 0,1,2,3,41,42,4,6,7,8,9,10,11,12,13,15,20,29,30,31,32,33,34,35,36,38,39,40,21,22,23,27,28~,5,24,25,26/14,16,17,18,19,37 forced: the first `je` for kind 6 goes past the second `cmp al, 6` in the original and to it here; without the barrier c2 folds the second test away; 17 other spellings and the flow sites tried
int SsaOptIsAliasedRenameCandidate(Tuple *t)
{
    if (Tuple::QuerySideEffectHelper(t, 1))
        return 0;
    unsigned char kind = t->kind;
    if (kind != 2 && kind != 6)
        return 0;
    if (kind == 2 && t->sym->owner->field_10)
        return 1;
    _ReadWriteBarrier();        // keeps the second test of kind
    if (kind != 6 || !State()->renameIndirs)
        return 0;
    Tuple *src = t->src;
    if (src && t->dst)
        return 1;
    if (!IsTrackedSplit(src) || !IsScalar4536(src))
        return 0;
    Tuple *def = src->link;
    if (!def || (def->tag & 3) != 2)
        return 0;
    def = def->link;
    if (def->opcode != 0x52c)
        return 0;
    Tuple *address = def->src;
    if (1 << address->next->kind & 0x180 || !IsTrackedSplit(address))
        return 0;
    def = address->link;
    if (!def || (def->tag & 3) != 2)
        return 0;
    return def->link->opcode == 0x52e;
}
#pragma optimize("", on)
