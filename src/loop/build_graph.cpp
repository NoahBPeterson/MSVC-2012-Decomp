struct tagBLOCK;
struct Edge {
    int field_0;
    Edge *next;
    tagBLOCK *from;
};
struct Dominators { unsigned __int64 *words; };
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    Edge *pred;
    tagBLOCK *first;
    int field_10;
    tagBLOCK *orderNext;
    char field_18[0x84];
    Dominators *dom;
    char field_a0[0x10];
    int field_b0;
    int field_b4;
    unsigned index;
};
struct tagNATURALLOOP;
struct tagFUNC {
    int field_0[2];
    tagBLOCK *entry;
    int field_c[2];
    tagNATURALLOOP *loops;
};
extern const unsigned __int64 BIT_masks[];
extern __declspec(thread) int tls_ed58;
tagNATURALLOOP *LpFindNaturalLoop(tagFUNC *, tagBLOCK *, tagBLOCK *);

// @ 0x101084c0 forced 0,1,2,3,11,12,4,5,10,6,7,9,13,8; shrinkwrap off
void LpBuildLoopGraph(tagFUNC *func)
{
    tagBLOCK *b = func->entry;
    while (b = b->next)
        b->field_b0 = 0;
    func->loops = 0;
    for (b = func->entry->first; b; b = b->orderNext) {
        if (b->index == ~0u)
            continue;
        for (Edge *e = b->pred; e; e = e->next) {
            tagBLOCK *from = e->from;
            if (from->index != ~0u && (from->dom->words[b->index >> 6] & BIT_masks[b->index & 63]))
                LpFindNaturalLoop(func, b, e->from);
        }
    }
    tls_ed58 = 0;
}
