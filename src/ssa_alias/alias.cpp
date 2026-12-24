// SSA alias analysis: the end of the pass, forward vectors and store forwarding (ssa_alias.obj).
#include "alias.h"
#include "accessors.h"

CHECKED_READ(next)

extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
#pragma intrinsic(__readfsdword)

struct USE { Tuple **link; Tuple *t; };
struct USES { int count; int capacity; USE *uses; };

struct TLSBLOCK {
    char field_0[0xdd08];
    int favorSpeed;                                 // 0xdd08
    char field_dd0c[0x1073c - 0xdd0c];
    int field_1073c;                                // 0x1073c
    char field_10740[0x1146c - 0x10740];
    tagBV *field_1146c;                             // 0x1146c
    tagBV *field_11470;                             // 0x11470
    char field_11474[0x11488 - 0x11474];
    int *defHash;                                   // 0x11488
    char field_1148c[0x114c8 - 0x1148c];
    int haveDead;                                   // 0x114c8
    USES *forward;                                  // 0x114cc
    char field_114d0[0x114e4 - 0x114d0];
    int field_114e4;                                // 0x114e4
};
extern __declspec(thread) TLSBLOCK tls_0;

struct tagSBVNEXTPOS { tagSBV *node; unsigned long bits[2]; };
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *SymKeyToSym(unsigned long key);
void SsaColor(tagFUNC *func);
void freemem(tagMEMPOOL pool);
char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
int SsaValidateCmovBlock(tagBLOCK *block, Tuple *t);
void SsaOptPushDef(Tuple *t, SSA_CONTEXT ctx, Tuple *leaf, int hash);
void SduMoveTreeBefore(Tuple *where, Tuple *t);
int PogoBiasedBranch(Tuple *t, int percent);
Tuple *SsaRewriteAliasedDef(Tuple *leaf, Tuple **out);

static __forceinline int InSet(unsigned char kind, int set)
{
    int mask = (1 << kind) & set;
    if (!mask)
        return 0;
    return mask;
}

// The start of the thread's variables. The original keeps it in a register or on the stack; the address of tls_0 would
// be computed with an addition.
static __forceinline TLSBLOCK *ThreadBlock()
{
    // volatile: the original reads the index first
    int index = *(volatile int *)&_tls_index;
    return ((TLSBLOCK **)__readfsdword(0x2c))[index];
}

#pragma optimize("t", on)      // the profile had it compiled for speed
// @ 0x10065d10 forced 0,1,2,11,12,13,16,17,18,19,20,21,22,23,24,14,15,3,4,5,6,7,8,9,10; frame align pad; reg _lists$1 edx
void SsaOptimizeEnd(tagFUNC *func)
{
    SsaColor(func);
    tls_0.field_114e4 = 0;
    for (tagBLOCK *block = func->blocks->head; block; block = block->next) {
        block->field_c8 = 0;
        block->field_84 = 0;
        block->field_88 = 0;
        block->field_8c = 0;
        block->field_90 = 0;
    }
    if (*(tagBV *volatile *)&tls_0.field_1146c) {     // volatile: the original compares it in memory
        tagSBVNEXTPOS pos;
        for (unsigned long i = SbvNextEx(tls_0.field_1146c, &pos); i != ~0UL; i = SbvNextEx(0, &pos))
            for (tagSYM *sym = SymKeyToSym(i)->first; sym; sym = sym->next)
                sym->bits9 &= ~2;
        for (unsigned long i = SbvNextEx(tls_0.field_11470, &pos); i != ~0UL; i = SbvNextEx(0, &pos))
            for (tagSYM *sym = SymKeyToSym(i)->first; sym; sym = sym->next)
                sym->bitsA &= ~0x80;
    }
    tls_0.field_1146c = 0;
    tls_0.field_11470 = 0;
    for (tagBLOCK *block = func->blocks->tail; block; block = block->prev)
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->kind == 0x17)
                for (Tuple *leaf = t->parameters; leaf; leaf = leaf->next)
                    leaf->link = 0;
            if (t->flags & 1) {
                int lists = 0;
                for (Tuple *leaf = t->dst; leaf || lists++ == 0 && (leaf = t->src); leaf = leaf->next)
                    leaf->link = 0;
            }
        }
    freemem((tagMEMPOOL)0x16);
    freemem((tagMEMPOOL)0x17);
    freemem((tagMEMPOOL)0x18);
    freemem((tagMEMPOOL)0x19);
    freemem((tagMEMPOOL)0x1a);
    freemem((tagMEMPOOL)0x1b);
}
#pragma optimize("", on)

#pragma optimize("t", on)      // the profile had it compiled for speed
// @ 0x10168f90 forced 0,1,2,3,5,6,7,8,9,10,17,18,19,20,22,27,28,32,33,34,35,36,37,23,24,25,21,26~,11,12,13,14,15,16,4~/29,30,31; prio _link$1 first; reg _link$1 ebx; reg _count$1 edi; frame align pad; cse L23#1 off; cse L23#2 off; reg _index$1 eax; reg t425 ecx
void SsaFillForwardVects(tagFUNC *func)
{
    for (tagBLOCK *block = func->blocks->tail; block; block = block->prev)
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            unsigned char kind = t->kind;
            if (kind == 0x15 && t->opcode == 0x555)
                continue;
            unsigned opcode = t->opcode;
            if (opcode != 0x577) {
                if (opcode == 0x547 || opcode == 0x54e || opcode == 0x54d || opcode == 0x54c)
                    continue;
                if (kind == 0x14 && opcode != 0x574 && opcode != 0x58f && opcode != 0x583 && opcode != 0x571
                    && opcode != 0x56f && opcode != 0x573)
                    continue;
            }
            TLSBLOCK *thread = ThreadBlock();
            if (thread->haveDead && t->state == 0x12)
                continue;
            Tuple *leaf;
            for (Tuple **link = &t->src; (leaf = *link) != 0; link = &leaf->next) {
                unsigned char kind = leaf->kind;
                if (!((InSet(kind, 6) || InSet(kind, 0x60)) && !(kind == 1 && leaf->reg && leaf->reg->kind == 1 && RegAttrib[leaf->reg->number] & 4) || leaf->kind == 7))
                    continue;
                Tuple *def = leaf->link;
                if (!def)
                    continue;
                USES *uses = &thread->forward[def->defNo];
                int count = uses->count;
                if (count == uses->capacity) {
                    int capacity = count == 0 ? 1 : count * 2;
                    USE *grown = (USE *)getmem(0x1a, capacity * sizeof(USE));
                    memcpy(grown, uses->uses, count * sizeof(USE));
                    uses->uses = grown;
                    uses->capacity = capacity;
                }
                uses->count = count + 1;
                USE *list = uses->uses;
                list[count].link = link;
                list[count].t = t;
            }
        }
}
#pragma optimize("", on)

// Whether the branch may stand before a conditional move: any conditional one, or one of these.
static __forceinline bool IsPlainBranch(Tuple *branch)
{
    unsigned opcode = branch->opcode;
    if (opcode == 0x54d)
        return true;
    if (opcode <= 0x5bb)
        return false;
    __assume(opcode != 0);      // keeps the two bounds from becoming one test of a range
    return opcode < 0x71d && opcode != 0x627 && opcode != 0x63f && opcode != 0x6ae && opcode != 0x6af;
}

// @ 0x101ad000 forced 0,48,49,1,2,3,4,5,6,7,8,9,10,11,19,22,23,24,25,26,27,28,29,34,35,36,37,38,40,41,42,44,45,46,47,30,31,32,33,39/12,13,14,15,16,17,18,20,21,43; reg _index$1 ecx; reg _end$1 edx; reg _value$1 ecx; reg _def$1#1 ecx; reg _block$1#2 ecx; cse L11#1 off; cse L11#2 off; cse L11#3 off; cse L11#4 off; cse L11#5 off; cse L11#6 off; cse L11#7 off; reg t612 eax; reg t573 eax; reg t599 eax
int SsaRewriteAndStoreForward(Tuple *t, Tuple *load, Tuple *dst, int hash, Tuple **out)
{
    if (!(load->byte_3d & 1))
        return 0;
    tagBLOCK *block = Tuple::FindBlock(t);
    if (block->incoming->nextIn || block->outgoing->nextOut)
        return 0;
    if (t->opcode != 0x510 || load->kind != 6 || load->next)
        return 0;
    Tuple *value = t->src;
    // The last test reads the operand even when there is none.
    if (value->kind == 6 || Read_next(value) && !(Read_next(value)->leafFlags & 0x80) || Read_next(value)->next)
        return 0;
    Tuple *branch = block->incoming->source->last->link;
    if (branch->kind != 0x11 || !branch->field_3c && !IsPlainBranch(branch))
        return 0;
    TLSBLOCK *thread = ThreadBlock();
    if (thread->field_1073c == 2 && thread->favorSpeed && PogoBiasedBranch(branch, 0x5a))
        return 0;
    if (load->dst || !SsaValidateCmovBlock(block, t))
        return 0;
    Tuple *src = t->src;
    Tuple::UnlinkSrc(t, src);
    Tuple *copy = Tuple::MakeUnary(0x510, dst->type, dst, src, Tuple::InsertAfter, t);
    SsaOptPushDef(copy, SSA_CONTEXT_2, dst, hash);
    Tuple::Unlink(t);
    Tuple *phi = 0;
    tagBLOCK *join = block->outgoing->destination;
    int stack = thread->defHash[load->defNo];
    Tuple *p = join->first->next;
    Tuple *end = join->last;
    for (; p != end; p = p->next) {
        if (!(p->flags & 1) || p->kind == 0x1a)
            continue;
        if (p->opcode != 0x529)
            break;
        Tuple *leaf = p->dst;
        if (leaf->kind == 7 && leaf->value == stack)
            phi = p;
        leaf = leaf->next;
        if (leaf && leaf->kind == 7 && leaf->value == stack)
            phi = p;
    }
    load->tag &= ~3;
    load->set_ssa_DefNo(0);
    load->link = 0;
    Tuple *def = phi->dst;
    if (def->kind == 7)
        def = SsaRewriteAliasedDef(def, out);
    Tuple *use = Tuple::Copy(def, MEMPOOL_NONE);
    use->set_ssa_DefNo(0);
    use->tag &= ~3;
    use->link = def;
    Tuple::InsertBefore(p, t);
    Tuple::PrependSrc(t, use);
    Tuple *address = load->src;
    if (1 << address->kind & 6 && address->sym->def)
        SduMoveTreeBefore(t, address->sym->def);
    return 1;
}
