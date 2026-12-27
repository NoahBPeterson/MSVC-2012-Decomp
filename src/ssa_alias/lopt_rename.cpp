// build: /O2
// The renaming walk over a function.
#include "decls.h"
#include "context.h"

static __forceinline void ReturnList(tagBV *bv)
{
    tagSBV *head = bv->head;
    if (head) {
        int pool = bv->pool;
        if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
            (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = head;
        else
            (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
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
    if (tlsContext.haveDead && t->state == 0x12)
        return 0;
    return 1;
}

// The same with the tests in the order the second call has them.
static __forceinline int IsRenamedInstr2(Tuple *t)
{
    if (!(t->flags & 1))
        return 0;
    if (t->kind == 0x15 && t->opcode == 0x555)
        return 0;
    if (t->opcode != 0x577) {
        if (t->opcode == 0x54e || t->opcode == 0x54c || t->opcode == 0x547 || t->opcode == 0x54d)
            return 0;
        if (t->kind == 0x14 && t->opcode != 0x574 && t->opcode != 0x58f && t->opcode != 0x583 &&
            t->opcode != 0x571 && t->opcode != 0x56f && t->opcode != 0x573)
            return 0;
    }
    if (tlsContext.haveDead && t->state == 0x12)
        return 0;
    return 1;
}

// Renames the operands of one instruction that other names can touch.
static __forceinline void RenameInstrAliased(Tuple *t, tagBLOCK *block, int isInstr)
{
    if (isInstr && t->opcode != 0x529) {
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (SsaOptIsAliasedRenameCandidate(leaf))
                SsaLoptRenameRval(leaf, t, block, SSACLASS_ONE);
        }
        if (t->kind == 0xc || t->kind == 0xe)
            SsaOptKillReaching(t, block, SSACLASS_ONE);
    }
    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
        if (SsaOptIsAliasedRenameCandidate(leaf) || (t->opcode == 0x529 && leaf->kind == 7))
            SsaLoptRenameLval(leaf, t, block, isInstr);
    }
}

// @ 0x1005bb60 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,35,36,37,38,39,40,41,42,43,44,45,46,47,84,48,85,49,50,51,52,53,54,55,56,57,58,59,60,28,29,30,31,32,33,34~,66,67,68,69,70,71,72,73,64,65,82,83,86,87,76,88,74,75,77,61,62,80,81,63,89,78,79,91,92,93,94/95,96,97,98,99,100,101,102,103,90,104; lines docs/forced/1005bb60.txt
void SsaLoptRename(tagFUNC *func, int arg, SSACLASS cls)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->kind == 0x17)
                SsaLoptPushEntryTup(t, block, cls);
            if (IsRenamedInstr(t) || (t->kind == 0x15 && t->opcode == 0x555)) {
                int isInstr = IsRenamedInstr2(t);
                if (cls == SSACLASS_ONE)
                    RenameInstrAliased(t, block, isInstr);
                else if (cls == SSACLASS_THREE)
                    SsaLoptRenameInstrUnaliased(t, block, isInstr);
                else
                    SsaLoptRenameInstrOperation(t, block, isInstr);
            }
        }
        if (tlsContext.renamesParts && cls == SSACLASS_THREE)
            SsaLoptTerminatePartials(block);
        SsaOptEnd(block, arg, 0, cls);
        if (cls == SSACLASS_THREE) {
            ReturnList(tlsContext.stacksInUse);
        } else if (cls == SSACLASS_ONE) {
            ReturnList(tlsContext.tls_11478);
        } else {
            SbvFreeList(tlsContext.stacksInUse);
            SbvFreeList(tlsContext.tls_11478);
            SbvFreeList(tlsContext.indirects);
        }
    }
    if (cls == SSACLASS_THREE && tlsContext.activeSymbols) {
        tagSBVNEXTPOS pos;
        for (unsigned long i = SbvNextEx(tlsContext.activeSymbols, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
            tagSYM *sym = SymKeyToSym(i);
            sym->field_9 |= 2;
            sym->field_a |= 0x80;
        }
    }
    freemem(MEMPOOL_19);
}
