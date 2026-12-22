// Enters an arc into the exit lists of the loops it leaves, or follows the arcs before it to find the exits.
struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;
};
struct tagARC;
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[8];
    unsigned flags;
    char field_1c[0x90];
    tagLOOP *loop;
    char field_b0[8];
    int id;
};
struct tagARC {
    tagARC *next, *nextIncoming;
    tagBLOCK *from, *to;
    char field_10[0x14];
    int id;
};
struct tagGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
};
char *getmem(unsigned, unsigned);
extern __declspec(thread) unsigned char *tls_dc70;
extern __declspec(thread) tagLOOP **tls_dc74;
extern __declspec(thread) unsigned char *tls_dc78;
struct ExitArc {
    ExitArc *next;
    tagARC *arc;
    int isLast;
};
struct LoopExitStruct {
    LoopExitStruct *next;
    tagLOOP *loop;
    ExitArc *arcs;
};
extern __declspec(thread) LoopExitStruct *tls_dc6c;
LoopExitStruct *WGFindLoop(tagLOOP *);
// @ 0x10199210 forced 0,3,4,1,5,6,7,9,16,2,10,11,12,13,14,15~,8; frame align on
void WGIdentifyLoopExits(tagARC *arc, tagLOOP *loop, tagLOOP *outer)
{
    arc->to->flags |= 1;
    for (tagARC *a = arc->from->outgoing; a; a = a->next) {
        if (!(a->to->flags & 1)) {
            for (;;) {
                LoopExitStruct *exits = WGFindLoop(loop);
                if (!exits) {
                    exits = (LoopExitStruct *)getmem(6, sizeof(LoopExitStruct));
                    exits->next = tls_dc6c;
                    exits->arcs = 0;
                    exits->loop = loop;
                    tls_dc6c = exits;
                }
                ExitArc *item = (ExitArc *)getmem(6, sizeof(ExitArc));
                item->next = exits->arcs;
                item->isLast = 0;
                item->arc = arc;
                exits->arcs = item;
                if (loop == outer) {
                    item->isLast = 1;
                    tls_dc78[arc->id] = 1;
                    return;
                }
                loop = loop->parent;
            }
        }
    }
    for (tagARC *a = arc->from->outgoing; a; a = a->next)
        tls_dc78[a->id] = 0;
    for (tagARC *a = arc->from->incoming; a; a = a->nextIncoming)
        WGIdentifyLoopExits(a, loop, outer);
}
