// build: /O2
// The global renaming walk: it goes down the flow graph, block by block, and renames the operands of each instruction.
#include "decls.h"

// The end of a block's record, which only the global walk reads.
struct FlowBlock : tagBLOCK {
    int field_24[30];                                   // 0x24
    tagBV *dominators;                                  // 0x9c, by block number
    int field_a0[6];                                    // 0xa0
    unsigned number;                                    // 0xb8
};

// The thread's state from its offset 8 on: some reads go through a pointer to that.
struct RenameState : MEMALLO {
    char field_3b4[0x114b8 - 0x3b4];
    int renamesParts;                                   // 0x114b8, the same as tls_114b8
};

extern __declspec(thread) unsigned tls_dc50;            // the number of blocks
extern const unsigned long RegAttrib[];                 // bit 2: a register the compiler does not follow

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
int SsaIgnoreSrcMd(Tuple *t, Tuple *leaf);
tagOPTRENAME *SsaOptCheckAssociateDef(tagOPTRENAME *ren, Tuple *leaf, Tuple *t, tagBLOCK *block, int hash);
void SsaGoptRenameRval(tagBLOCK *block, Tuple *t, Tuple *leaf, int unused);
void SsaGoptRenameRvals(tagBLOCK *block, Tuple *t, SSACLASS cls);
void SsaGoptRenameLvals(tagBLOCK *block, Tuple *t, SSACLASS cls);
void SsaGoptRenameOperation(Tuple *t, tagBLOCK *block);
void SsaGoptRenamePhis(tagARC *arc, SSACLASS cls);
void SsaGoptPageInPhis(tagBLOCK *block, tagBLOCK *from, SSACLASS cls);
void SsaGoptPushPhiLval(Tuple *phi, tagBLOCK *block);
void SsaOptPop(tagBLOCK *block, SSACLASS cls);
tagSBV *SbvAlloc(tagBV *bv);

// ---- which operands are renamed ----

static __forceinline int KindMask(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// volatile: the original reads the symbol again after the test of its base.
static __forceinline tagSYM *SymOf(Tuple *leaf)
{
    return *(tagSYM *volatile *)&leaf->sym;
}

// Whether nothing but its own name can touch the operand.
static __forceinline bool IsUnaliased3456(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (NoCodeGenPass)
        return kind == 1 || kind == 2 && (leaf->sym->field_44 & 4);
    if (kind == 1)
        return true;
    if (kind != 2 || SymOf(leaf)->base->field_10)
        return false;
    tagSYM *sym = SymOf(leaf);
    return (Read_kind(sym) == 3 || Read_kind(sym) == 4 || Read_kind(sym) == 5 || Read_kind(sym) == 6)
        && (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}

// Whether the instruction is one whose operands are renamed.
static __forceinline int IsRenamedInstr(Tuple *t)
{
    if (!(t->flags & 1))
        return 0;
    if (t->kind == 0x15 && t->opcode == 0x555)
        return 0;
    if (t->opcode != 0x577) {
        if (t->opcode == 0x547 || t->opcode == 0x54e || t->opcode == 0x54d || t->opcode == 0x54c)
            return 0;
        if (t->kind == 0x14 && t->opcode != 0x574 && t->opcode != 0x58f && t->opcode != 0x583 &&
            t->opcode != 0x571 && t->opcode != 0x56f && t->opcode != 0x573)
            return 0;
    }
    if (tls_114c8) {
        unsigned char state = t->state;
        __assume(t != 0);
        if (state == 0x12)
            return 0;
    }
    return 1;
}

// ---- a new definition on a rename stack ----

static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

// The assertion keeps this read apart from the comparison in front of it.
static __forceinline unsigned Capacity()
{
    unsigned *capacity = &tls_114a8;
    __assume(capacity != 0);
    return *capacity;
}

// SsaOptPushDefRename (0x1005dbf0), inlined.
static __forceinline void PushDefRename(Tuple *t, Tuple *leaf, int hash, tagBLOCK *block)
{
    if (!leaf->ssaKind) {
        // The assertion makes the increment one instruction, with a read of its own behind it.
        auto *lastDef = &tls_114dc;
        __assume(lastDef != 0);
        ++*lastDef;
        leaf->defNo = *lastDef;
        leaf->ssaKind = SSA_CONTEXT_TWO;
        leaf->ud_link = t;
        if (tls_114dc >= tls_114a8)
            SsaRealloc(Capacity(), 1);
    }
    tls_11488[leaf->defNo] = hash;
    tagBV *inUse;
    tagOPTRENAME **stack = &SsaObtainStackAndBv(t, leaf, &inUse)[hash];
    tagOPTRENAME *old = *stack;
    tagOPTRENAME *ren = (tagOPTRENAME *)PoolAlloc(MEMPOOL_18, sizeof(tagOPTRENAME));
    ren->def = leaf;
    ren->prev = old;
    ren->state = 1;
    ren->hash = hash;
    ren->block = block;
    ren->uses = 0;
    if (tls_114b8)
        ren = SsaOptMaintainAssociateSet(leaf, t, hash, ren, old, block);
    tagOPTRENAME *below = *stack;
    ren->prev = below;
    *stack = ren;
    GetOrAddNode(inUse, hash)->bits |= BIT_masks[hash & 63];
    if (t->opcode == 0x529)
        ren->killActions = below->killActions;
    tls_11484[leaf->defNo] = ren;
}

// SsaGoptPushPhiLval (0x1005e850), inlined.
static __forceinline void PushPhiLval(Tuple *phi, tagBLOCK *block)
{
    Tuple *leaf = phi->dst;
    leaf->ud_link = phi;
    int hash;
    if (leaf->kind == 7)
        hash = leaf->hash;
    else
        hash = SsaOptHshLeaf(leaf);
    PushDefRename(phi, leaf, hash, block);
}

static __forceinline void RenameInstr(tagBLOCK *block, Tuple *t, SSACLASS cls)
{
    if (cls == SSACLASS_ONE || cls == SSACLASS_TWO) {
        if (t->opcode == 0x529) {
            if (cls == SSACLASS_TWO || !IsUnaliased3456(t->dst))
                SsaGoptPushPhiLval(t, block);
        } else {
            SsaGoptRenameRvals(block, t, cls);
            if (cls == SSACLASS_TWO)
                SsaGoptRenameOperation(t, block);
            SsaOptKillReaching(t, block, cls);
            SsaGoptRenameLvals(block, t, cls);
        }
    } else if (t->opcode == 0x529) {
        PushPhiLval(t, block);
    } else {
        SsaGoptRenameRvals(block, t, cls);
        SsaGoptRenameLvals(block, t, cls);
    }
}

// @ 0x1005bf80 open 85% regalloc: whole body; with the aligned frame, the dead arguments of SsaGoptPageInPhis and SsaOptKillReaching, 4 cse, tail merge and code motion sites off and 20 register, spill and priority lines forced (cls first in ebx, block next in edi, the thread block last) 64 lines differ, 42 without registers; left are the registers where the new record is filled (leaf in ecx, hash in eax and below in ecx there; asking for these changes nothing) and the block order
void SsaGoptOptimize(tagFUNC *func, int, SSACLASS cls)
{
    // The arcs still to be followed, for each block on the way down to this one.
    tagARC **arcs = (tagARC **)getmem(MEMPOOL_17, tls_dc50 * sizeof(tagARC *));
    tagBLOCK *block = func->blocks->first;
    arcs[0] = block->outgoing;
    int depth = 0;
    for (;;) {
        if (!(block->field_10[2] & 1)) {
            block->field_10[2] |= 1;
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (IsRenamedInstr(t) || (t->kind == 0x15 && t->opcode == 0x555))
                    RenameInstr(block, t, cls);
            }
        }
        tagARC *arc = arcs[depth];
        if (arc) {
            tagBLOCK *next = arc->destination;
            if (!(next->field_10[2] & 1))
                SsaGoptPageInPhis(next, block, cls);
            if (next->field_10[2] & 2)
                SsaGoptRenamePhis(arc, cls);
            if (!(next->field_10[2] & 1)) {
                block = next;
                arcs[++depth] = next->outgoing;
            } else {
                arcs[depth] = arcs[depth]->nextOut;
            }
        } else {
            SsaOptPop(block, cls);
            if (depth-- == 0)
                break;
            block = arcs[depth]->source;
            arcs[depth] = arcs[depth]->nextOut;
        }
    }
}
