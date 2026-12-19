// Propagates the alloca flag from callees to a call-graph node.
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0x3b];
    unsigned long flags;  // 0x3b
    char pad_3f[0x1d];
    unsigned long flags2; // 0x5c
};
#pragma pack(pop)

struct tagCALLGRAPHNODE;

struct CallEdge {
    CallEdge *next;           // 0x00
    char pad_04[0x08];
    tagCALLGRAPHNODE *callee; // 0x0c
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char pad_00[0x04];
    tagSYMBOL *sym;     // 0x04
    char pad_08[0x04];
    CallEdge *edges;    // 0x0c
    char pad_10[0xa3];
    unsigned int flags; // 0xb3
};
#pragma pack(pop)

// @ 0x1019d1f0 layout
void __fastcall WpaBUPropagateAlloca(tagCALLGRAPHNODE *node)
{
    for (CallEdge *e = node->edges; e; e = e->next) {
        tagCALLGRAPHNODE *callee = e->callee;
        if (callee && (callee->flags & 1)) {
            tagSYMBOL *sym = callee->sym;
            if ((sym->flags & 0x8000u) && (sym->flags2 & 0x2000u)) {
                node->flags |= 1u;
                return;
            }
        }
    }
}
