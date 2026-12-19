// Comparator for sorting unwind wrapper list entries by location and symbol offset.
struct tagWRAPSYM {
    char pad_00[0x04];
    int offset;            // 0x04
};

struct tagWRAPLOC {
    char pad_00[0x04];
    int offset;            // 0x04
    char pad_08[0x04];
    int seg;               // 0x0c
};

struct tagWRAPITEM {
    char pad_00[0x1c];
    tagWRAPLOC *loc;       // 0x1c
    tagWRAPSYM *sym;       // 0x20
};

struct tagWRAPLST {
    int field_00;          // 0x00
    tagWRAPITEM *item;     // 0x04
};

// @ 0x10192c40 open 89% layout: whole body; original orders null checks and cmp/sub branches differently across the exit block
int __fastcall UWSortWrapItems(tagWRAPLST *a, tagWRAPLST *b)
{
    tagWRAPITEM *ia = a->item;
    tagWRAPITEM *ib = b->item;
    tagWRAPLOC *la = ia->loc;
    tagWRAPLOC *lb = ib->loc;
    if (!la)
        return lb != 0 ? 1 : 0;
    if (!lb)
        return -1;
    if (la->seg != lb->seg)
        return la->seg - lb->seg;
    if (la->offset != lb->offset)
        return la->offset - lb->offset;
    return ia->sym->offset - ib->sym->offset;
}
