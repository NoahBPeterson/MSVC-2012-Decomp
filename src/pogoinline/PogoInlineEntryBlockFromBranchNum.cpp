// PGO inlining: find the block that a numbered probe branch leads to.
// Local layouts, reconstructed from field offsets.
struct tagPROBEINFO;
struct tagBLOCK;

struct tagARC {
    char pad0[0xc];
    tagBLOCK *destination;                          // +0xc
};

struct PogoBranch {
    char pad0[8];
    unsigned opcode;                                // +8
    unsigned char kind;                             // +0xc, 0x11 = branch
    char pad_d[0x2f];
    int field_3c;                                   // +0x3c
};

struct PogoProbeInfo {
    char pad0[8];
    int base;                                       // +8
    char pad_c[8];
    unsigned char count;                            // +0x14
};

struct PogoBranchTuple {
    char pad0[0x28];
    PogoProbeInfo *probe;                           // +0x28
};

struct PogoTupleLink {
    char pad0[0x18];
    PogoBranchTuple *tuple;                         // +0x18
};

struct tagBLOCK {
    tagBLOCK *next;                                 // +0
    char pad4[0x1c];
    PogoTupleLink *last;                            // +0x20
    char pad24[0x94];
    int number;                                     // +0xb8
};

int __fastcall PogoGetBranchStatus(tagPROBEINFO *probe);
int __fastcall PogoBranchInverted(PogoBranchTuple *t);
void __fastcall FgTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken);

// @ 0x102105f0 open 96% other: same instructions now; only the empty-list guard differs: original hoists eax=0 after all pushes, ours shrink-wraps the guard before push ebx/esi
tagBLOCK *__fastcall PogoInlineEntryBlockFromBranchNum(tagBLOCK *block, unsigned branchNum)
{
    if (!block)
        return 0;
    do {
        if (branchNum == 0) {
            if (block->number == 1)
                return block;
            continue;
        }
        PogoBranchTuple *t = block->last->tuple;
        PogoBranch *br = (PogoBranch *)t;
        if (br->kind != 0x11)
            continue;
        if (br->field_3c == 0 && br->opcode != 0x54d) {
            if (br->opcode <= 0x5bb)
                continue;
            if (br->opcode >= 0x71d)
                continue;
            if (br->opcode == 0x627 || br->opcode == 0x63f || br->opcode == 0x6ae || br->opcode == 0x6af)
                continue;
        }
        unsigned id = t->probe->count * 2 + t->probe->base;
        int live = PogoGetBranchStatus((tagPROBEINFO *)t->probe) == 1;
        int flip = PogoBranchInverted(t) != live;
        tagARC *taken, *notTaken;
        tagARC *arc;
        if (branchNum == id + 1) {
            FgTakenNotTaken(block, &taken, &notTaken);
            arc = flip ? taken : notTaken;
        } else if (branchNum == id) {
            FgTakenNotTaken(block, &taken, &notTaken);
            arc = flip ? notTaken : taken;
        } else {
            continue;
        }
        if (arc)
            return arc->destination;
    } while ((block = block->next) != 0);
    return 0;
}
