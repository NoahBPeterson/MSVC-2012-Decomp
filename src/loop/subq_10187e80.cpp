// LpFindNaturalLoop from loop.obj: builds the natural loop of a back edge
// by walking predecessors from the latch. The worklist cells are recycled through TLS.
struct tagBLOCK; struct tagFUNC;
struct GREDGE { int field_0; GREDGE *next_pred; tagBLOCK *src; };
struct LoopBlock { tagBLOCK *block; LoopBlock *next; int field_8; };
struct tagNATURALLOOP {
    tagNATURALLOOP *outer;          // 0x00
    char field_4[8];
    LoopBlock *blocks;              // 0x0c
    int field_10;                   // 0x10
    tagBLOCK *field_14;             // 0x14
    int field_18;                  // 0x18
};
struct tagBLOCK {
    char field_0[8];
    GREDGE *preds;                  // 0x08
    char field_c[0xa4];
    tagNATURALLOOP *loop;           // 0xb0
    int field_b4;
    int number;                     // 0xb8
};
struct tagBLOCKSTACK { tagBLOCK *block; tagBLOCKSTACK *next; };

extern __declspec(thread) tagBLOCKSTACK *tls_ed58;

char *getmem(unsigned, unsigned);
void LpInitializeLoop(tagNATURALLOOP *, tagBLOCK *, tagBLOCK *);
void LpInsertBlockInLoop(tagNATURALLOOP *, tagBLOCKSTACK **, tagBLOCK *);
tagBLOCKSTACK *LpGetBlockStackElement();
void LpSortBlockList(tagNATURALLOOP *);
void LpMaintainLoopRelationships(tagFUNC *, tagNATURALLOOP *, tagNATURALLOOP *);

static __forceinline bool InLoop(tagBLOCK *block, tagNATURALLOOP *loop)
{
    for (tagNATURALLOOP *parent = block->loop; parent; parent = parent->outer)
        if (parent == loop)
            return true;
    return false;
}

// @ 0x10187e80 forced 0,7,2,3,4,9,10,13,6~,11,12,5,8,1; counts entry=1000 bi@13.0=0:0:0 fill; speed off; frame align pad; reg t252 edx
tagNATURALLOOP *__fastcall LpFindNaturalLoop(tagFUNC *f, tagBLOCK *header, tagBLOCK *latch)
{
    tagBLOCKSTACK *stack = 0;
    tagNATURALLOOP *lp = (tagNATURALLOOP *)getmem(3, sizeof(tagNATURALLOOP));
    tagNATURALLOOP *outer = header->loop;

    LpInitializeLoop(lp, header, latch);
    LpInsertBlockInLoop(lp, &stack, latch);
    // Only the initial insertion takes the address of the stack head.
    tagBLOCKSTACK *pending = stack;
    while (pending) {
        tagBLOCKSTACK *top = pending;
        tagBLOCK *b = top->block;

        pending = top->next;
        top->next = tls_ed58;
        tls_ed58 = top;
        for (GREDGE *e = b->preds; e != 0; e = e->next_pred) {
            tagBLOCK *p = e->src;
            if (p->number == -1)
                continue;
            if (!InLoop(p, lp)) {
                LoopBlock *nb = (LoopBlock *)getmem(3, sizeof(LoopBlock));
                nb->field_8 = 0;
                nb->block = p;
                nb->next = lp->blocks;
                lp->blocks = nb;
                p->loop = lp;
                tagBLOCKSTACK *entry = LpGetBlockStackElement();
                entry->block = p;
                entry->next = pending;
                pending = entry;
            }
        }
    }
    LpSortBlockList(lp);
    LpMaintainLoopRelationships(f, outer, lp);
    return lp;
}
