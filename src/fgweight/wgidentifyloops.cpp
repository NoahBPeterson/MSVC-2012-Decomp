// Marks the blocks that are entered by an arc from outside their loop and finds the exits of every loop.
struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;
    char field_c[0x40];
    unsigned char flags;
};
struct tagARC;
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[0x9c];
    tagLOOP *loop;
    char field_b0[8];
    int id;
    char field_bc[0x14];
    unsigned __int64 count;
};
struct tagARC {
    tagARC *next, *nextIncoming;
    tagBLOCK *from, *to;
    char field_10[8];
    unsigned __int64 count;
};
struct tagGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
};
struct ThreadState {
    char field_0[0xdc70];
    unsigned char *volatile field_dc70;
};
extern __declspec(thread) ThreadState tls_0;
struct tagGRAPH;
int LgIsParentLoop(tagLOOP *, tagLOOP *);
void GrInitUnvisited(tagGRAPH *);
void WGIdentifyLoopExits(tagARC *, tagLOOP *, tagLOOP *);
void WGIdentifyZeroTripTest(tagARC *, tagLOOP *);
// @ 0x10065680 forced 0,21,1,2,19,20,22,3,4,5,13,14,18,7,10,11,12~,6,16,17,15/8,9; shrinkwrap off
void WGIdentifyLoops(tagFUNC *func, int zeroTrip)
{
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        for (tagARC *a = b->outgoing; a; a = a->next) {
            tagLOOP *from = a->from->loop;
            tagLOOP *to = a->to->loop;
            if (from == to)
                continue;
            if (!from || LgIsParentLoop(to, from) || (to && !LgIsParentLoop(from, to))) {
                tls_0.field_dc70[a->to->id] = 1;
                if (zeroTrip && !(to->flags & 1))
                    WGIdentifyZeroTripTest(a, from);
            }
            if (to && (!from || LgIsParentLoop(to, from)))
                continue;
            tagLOOP *inner = from;
            if (LgIsParentLoop(from, to)) {
                while (from->parent && to != from->parent)
                    from = from->parent;
            }
            GrInitUnvisited(func->graph);
            WGIdentifyLoopExits(a, inner, from);
        }
    }
}
