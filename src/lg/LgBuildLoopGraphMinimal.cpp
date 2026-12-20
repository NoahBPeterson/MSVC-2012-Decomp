// lg.obj: build the loop graph without the full set of options.

struct tagLOOP;
struct tagBLOCK;
struct tagARC {
    tagARC *nextOutgoing;  // +0
    tagARC *nextIncoming;  // +4
    tagBLOCK *source;      // +8
    tagBLOCK *sink;        // +c
};

struct tagBLOCK {
    tagBLOCK *next;        // +0
    tagBLOCK *prev;        // +4
    tagARC *incoming;      // +8
    tagARC *outgoing;      // +c
    char field_10[8];
    unsigned flags;        // +0x18
    char field_1c[0x9c];
    int number;            // +0xb8
};

struct FlowGraph { tagBLOCK *first; };

struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;      // +8
    tagLOOP *loops;        // +c
};

enum LG_OPTIONS { LG_MAKE_LANDING_PADS = 4 };

extern __declspec(thread) int tls_ed00; // maximum loop depth
void __fastcall LgFindLoops(tagFUNC *func, int arg);
void __fastcall LgFindExitBlocks(tagLOOP *loop, tagFUNC *func, int depth);
void __fastcall LgMakeLandingPad(tagLOOP *loop, tagFUNC *func);

// @ 0x10109910 open 92% layout: same instructions, but the original does not rotate the outer block loop (test at the top, jmp back at the bottom, the clear of func->loops placed after it) and the build rotates it; likely profile block order
void __fastcall LgBuildLoopGraphMinimal(tagFUNC *func, LG_OPTIONS options)
{
    bool makePads = (((unsigned char)options >> 2) & 1) != 0;

    tls_ed00 = 0;
    tagBLOCK *b = func->graph->first;
    while (b) {
        for (tagARC *a = b->incoming; a; a = a->nextIncoming) {
            if (a->source->number >= b->number) {
                LgFindLoops(func, 0);
                for (tagBLOCK *c = func->graph->first; c; c = c->next)
                    c->flags &= 0xe7ffffff;
                LgFindExitBlocks(func->loops, func, 1);
                if (makePads)
                    LgMakeLandingPad(func->loops, func);
                return;
            }
        }
        b = b->next;
    }
    func->loops = 0;
}
