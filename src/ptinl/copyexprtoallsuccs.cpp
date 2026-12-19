// Recursively copies an expression tuple into all marked successor blocks.
class Tuple;

struct tagBLOCK {
    char pad_00[0x0c];
    struct tagARCLIST *succs; // 0x0c
    char pad_10[0x08];
    unsigned int flags;       // 0x18
};

struct tagARCLIST {
    tagARCLIST *next;         // 0x00
    char pad_04[0x08];
    tagBLOCK *target;         // 0x0c
};

void __fastcall PtInlCopyExprOneBlock(Tuple *t, tagBLOCK *b);

// @ 0x1017deb0 open 78% frame: whole body; every instruction matches except original aligns esp to 8 bytes with a push ecx slot and splits the loop test
void __fastcall PtInlCopyExprToAllSuccs(Tuple *t, tagBLOCK *b, tagBLOCK *stop)
{
    for (tagARCLIST *arc = b->succs; arc; arc = arc->next) {
        tagBLOCK *succ = arc->target;
        unsigned int flags = succ->flags;
        if (flags & 2) {
            if (flags & 1)
                PtInlCopyExprToAllSuccs(t, succ, stop);
        } else if ((flags & 1) && b == stop) {
            PtInlCopyExprOneBlock(t, succ);
        }
    }
}
