// build: ltcg /O2
// The global renaming walk: it goes down the flow graph, block by block, and renames the operands of each instruction.
#include "decls.h"
#include "context.h"

void SsaGoptRenameRvals(tagBLOCK *block, Tuple *t, SSACLASS cls);
void SsaGoptRenameLvals(tagBLOCK *block, Tuple *t, SSACLASS cls);
void SsaGoptRenameOperation(Tuple *t, tagBLOCK *block);
void SsaGoptRenamePhis(tagARC *arc, SSACLASS cls);
void SsaGoptPageInPhis(tagBLOCK *block, tagBLOCK *from, SSACLASS cls);
void SsaGoptPushPhiLval(Tuple *phi, tagBLOCK *block);
void SsaOptPop(tagBLOCK *block, SSACLASS cls);
tagSBV *SbvAlloc(tagBV *bv);

// ---- which operands are renamed ----

// volatile: the original reads the symbol again after the test of its base.
static __forceinline tagSYM *SymOf(Tuple *leaf)
{
    return *(tagSYM *volatile *)&leaf->sym;
}

// Whether nothing but its own name can touch the operand.
static __forceinline bool IsUnaliased(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (NoCodeGenPass)
        return kind == 1 || kind == 2 && (leaf->sym->field_44 & 4);
    if (kind == 1)
        return true;
    if (kind != 2 || leaf->sym->base->field_10)
        return false;
    tagSYM *sym = SymOf(leaf);
    return (Read_kind(sym) == 4 || Read_kind(sym) == 3 || Read_kind(sym) == 5 || Read_kind(sym) == 6)
        && (!(sym->flags & 2) || !(sym->field_a & 0x80));
}

// SsaObtainStackAndBv (0x1005df70), from rename_t155.cpp. It is here because the callers rely on what it does not do: it
// keeps no pointer to bvOut, so a store on the stack it returns cannot change what it stored there.
__declspec(noinline) tagOPTRENAME **SsaObtainStackAndBv(Tuple *instr, Tuple *leaf, tagBV **bvOut)
{
    tagOPTRENAME **stacks;
    tagBV *inUse;
    if (IsUnaliased(leaf)) {
        stacks = ((tagOPTRENAME ***)&tlsContext.stacks)[1];
        inUse = ((tagBV **)&tlsContext.stacksInUse)[0];
    } else if (leaf->flags & 1) {
        stacks = ((tagOPTRENAME ***)&tlsContext.stacks)[2];
        inUse = ((tagBV **)&tlsContext.stacksInUse)[2];
    } else if (leaf->kind == 2 || leaf->kind == 6) {
        stacks = ((tagOPTRENAME ***)&tlsContext.stacks)[0];
        inUse = ((tagBV **)&tlsContext.stacksInUse)[1];
    } else if (leaf->kind == 5) {
        stacks = ((tagOPTRENAME ***)&tlsContext.stacks)[2];
        inUse = ((tagBV **)&tlsContext.stacksInUse)[2];
    } else if (instr->flags & 8) {
        stacks = ((tagOPTRENAME ***)&tlsContext.stacks)[0];
        inUse = ((tagBV **)&tlsContext.stacksInUse)[1];
    } else {
        stacks = ((tagOPTRENAME ***)&tlsContext.stacks)[2];
        inUse = ((tagBV **)&tlsContext.stacksInUse)[1];
    }
    *bvOut = inUse;
    return stacks;
}

// Whether the instruction is one whose operands are renamed.
static __forceinline int IsRenamedInstr(Tuple *t)
{
    if (!(t->flags & 1))
        return 0;
    if (t->kind == 0x15 && t->opcode_u32 == 0x555)
        return 0;
    if (t->opcode_u32 != 0x577) {
        if (t->opcode_u32 == 0x547 || t->opcode_u32 == 0x54e || t->opcode_u32 == 0x54d || t->opcode_u32 == 0x54c)
            return 0;
        if (t->kind == 0x14 && t->opcode_u32 != 0x574 && t->opcode_u32 != 0x58f && t->opcode_u32 != 0x583 &&
            t->opcode_u32 != 0x571 && t->opcode_u32 != 0x56f && t->opcode_u32 != 0x573)
            return 0;
    }
    if (tlsContext.haveDead) {
        unsigned char state = t->state;
        __assume(t != 0);                               // the original has the state in a register for one compare
        if (state == 0x12)
            return 0;
    }
    return 1;
}

// ---- a new definition on a rename stack ----

// getmem (0x10128440), inlined, for a new entry of a rename stack. It hands the entry out twice, as its result and in
// record: the caller fills the entry through the one while the other may already be exchanged for the head of a set. With
// one variable for both c2 stores ren once in each way through the pool, and the original once behind them.
static __forceinline tagOPTRENAME *NewRename(char *&record)
{
    const unsigned size = sizeof(tagOPTRENAME);
    pool_header *h = &(*(MEMALLO *)tlsContext.pools).pools[MEMPOOL_18];
    unsigned spareLeft = h->spareLeft;
    if (size <= spareLeft) {
        record = h->spare;
        h->spare = record + size;
        h->spareLeft = spareLeft - size;
        return (tagOPTRENAME *)record;
    }
    unsigned left = h->left;
    if (size <= left) {
        record = h->next;
        h->next = record + size;
        h->left = left - size;
        return (tagOPTRENAME *)record;
    }
    pool *b = MEMALLO::GetPool();
    if (0xff8 - size >= h->left) {
        // The new block has more room left than the current one: it becomes the current one.
        b->next = h->blocks;
        h->spareLeft = h->left;
        record = (char *)(b + 1);
        h->spare = h->next;
        h->blocks = b;
        h->next = record;
        h->left = b->size - size;
        memset(record, 0, b->size & ~3u);
        h->next += size;
        return (tagOPTRENAME *)record;
    }
    record = (char *)(b + 1);
    b->next = h->blocks->next;
    h->blocks->next = b;
    h->spareLeft = b->size - size;
    memset(record, 0, b->size & ~3u);
    h->spare = record + size;
    return (tagOPTRENAME *)record;
}

// The part of a bit set that holds a bit; a new one is put in at its place when there is none.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    tagSBV **link = &bv->head;
    unsigned long first = bit & ~63UL;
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
    unsigned *capacity = &((unsigned &)tlsContext.tls_114a8);
    __assume(capacity != 0);
    return *capacity;
}

// The next definition number. With the assertion c2 counts in memory and reads the result back, as the original does.
static __forceinline unsigned NextNumber()
{
    unsigned *lastNumber = &tlsContext.lastDefinition;
    __assume(lastNumber != 0);
    ++*lastNumber;
    return *lastNumber;
}

// SsaOptPushDefRename (0x1005dbf0), inlined.
static __forceinline void PushDefRename(Tuple *t, Tuple *leaf, int hash, tagBLOCK *block)
{
    if (!leaf->ssaKind) {
        leaf->defNo = NextNumber();
        leaf->ssaKind = SSA_CONTEXT_TWO;
        leaf->ud_link = t;
        if (tlsContext.lastDefinition >= ((unsigned &)tlsContext.tls_114a8))
            SsaRealloc(Capacity(), 1);
    }
    tlsContext.definitionHash[leaf->defNo] = hash;
    tagBV *inUse;
    tagOPTRENAME **stack = &SsaObtainStackAndBv(t, leaf, &inUse)[hash];
    tagOPTRENAME *old = *stack;
    char *record;
    tagOPTRENAME *ren = NewRename(record);
    tagOPTRENAME *fresh = (tagOPTRENAME *)record;
    fresh->def = leaf;
    fresh->state = 1;
    fresh->hash = hash;
    fresh->prev = old;
    fresh->block = block;
    fresh->uses = 0;
    if (tlsContext.renamesParts)
        ren = SsaOptMaintainAssociateSet(leaf, t, hash, fresh, old, block);
    tagOPTRENAME *below = *stack;
    ren->prev = below;
    *stack = ren;
    GetOrAddNode(inUse, hash)->bits |= BIT_masks[hash & 63];
    if (t->opcode_u32 == 0x529)
        ren->killActions = below->killActions;
    tlsContext.renames[leaf->defNo] = ren;
}

// SsaGoptPushPhiLval (0x1005e850), inlined.
static __forceinline void PushPhiLval(Tuple *phi, tagBLOCK *block)
{
    Tuple *leaf = phi->dst;
    leaf->ud_link = phi;
    int hash;
    if (leaf->kind == 7)
        hash = leaf->field_28;
    else
        hash = SsaOptHshLeaf(leaf);
    PushDefRename(phi, leaf, hash, block);
}

static __forceinline void RenameInstr(tagBLOCK *block, Tuple *t, SSACLASS cls)
{
    if (cls == SSACLASS_ONE || cls == SSACLASS_TWO) {
        if (t->opcode_u32 == 0x529) {
            if (cls == SSACLASS_TWO || !IsUnaliased(t->dst))
                SsaGoptPushPhiLval(t, block);
        } else {
            SsaGoptRenameRvals(block, t, cls);
            if (cls == SSACLASS_TWO)
                SsaGoptRenameOperation(t, block);
            SsaOptKillReaching(t, block, cls);
            SsaGoptRenameLvals(block, t, cls);
        }
    } else if (t->opcode_u32 == 0x529) {
        PushPhiLval(t, block);
    } else {
        SsaGoptRenameRvals(block, t, cls);
        SsaGoptRenameLvals(block, t, cls);
    }
}

// @ 0x1005bf80 forced 0,1,2,3,4,5,6,7,8,11,12,13,81,14,15,16,17,18,19,20,21,22,26,27,28,56,31,32,23,29,30,9,10,59,60,61,62,63,64,65,66,42,43,44,45,46,77,85,48,49,50,51,68,69,52,53,54,55,57,58,24,25,34,35,36,37,38,71,39,40,73,74,84,33,70,67,80~,78,89,72,75,76,47,82/86,87,88,79,90,41,91,92,93,94,83~; lines docs/forced/1005bf80.txt
void SsaGoptOptimize(tagFUNC *func, int, SSACLASS cls)
{
    // The arcs still to be followed, for each block on the way down to this one.
    tagARC **arcs = (tagARC **)getmem(MEMPOOL_17, tlsContext.blockCount * sizeof(tagARC *));
    tagBLOCK *block = ((BlockList *)func->blocks)->first;
    arcs[0] = block->outgoing;
    int depth = 0;
    for (;;) {
        if (!(block->flags_int & 1)) {
            block->flags_int |= 1;
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (IsRenamedInstr(t) || (t->kind == 0x15 && t->opcode_u32 == 0x555))
                    RenameInstr(block, t, cls);
            }
        }
        tagARC *arc = arcs[depth];
        if (arc) {
            tagBLOCK *next = arc->destination;
            if (!(next->flags_int & 1))
                SsaGoptPageInPhis(next, block, cls);
            if (next->flags_int & 2)
                SsaGoptRenamePhis(arc, cls);
            if (!(next->flags_int & 1)) {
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
