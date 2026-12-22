// Estimates how often the blocks and arcs of a function run.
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
enum tagMEMPOOL { FlowGraphPool = 6 };
char *getmem(unsigned, unsigned);
void freemem(tagMEMPOOL);
struct ThreadState {
    char field_0[0xdc48];
    int field_dc48;
    char pad_dc4c[0x4];
    int field_dc50;
    char pad_dc54[0x18];
    void *field_dc6c;
    unsigned char *field_dc70;
    char *field_dc74;
    char *field_dc78;
    char *field_dc7c;
    char pad_dc80[0x2abc];
    int field_1073c;
};
extern __declspec(thread) ThreadState tls_0;
void WGIdentifyLoops(tagFUNC *, int);
void WGIdentifyBackArcs(tagFUNC *);
void WGWeightFG(tagFUNC *, int);
// @ 0x10065770 forced 0,2,14,15,17,18,19,20,16,3/1,4,5,6,7,8,9,10,11,12,13; frame align pad
void FgWeightGraph(tagFUNC *func, tagARC **, int zeroTrip)
{
    tls_0.field_dc70 = (unsigned char *)getmem(6, tls_0.field_dc50);
    if (zeroTrip)
        tls_0.field_dc7c = getmem(6, tls_0.field_dc50);
    tls_0.field_dc74 = getmem(6, tls_0.field_dc48 * 4);
    tls_0.field_dc78 = getmem(6, tls_0.field_dc48);
    tls_0.field_dc6c = 0;
    WGIdentifyLoops(func, zeroTrip);
    WGIdentifyBackArcs(func);
    WGWeightFG(func, zeroTrip);
    if (tls_0.field_1073c == 1) {
        for (tagBLOCK *b = func->graph->first; b; b = b->next) {
            for (tagARC *a = b->outgoing; a; a = a->next) {
                tagARC *in = b->outgoing;
                tagBLOCK *to = a->to;
                if ((!in || in->next) && (!to->incoming || to->incoming->nextIncoming))
                    a->count *= 2;
            }
        }
    }
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        unsigned __int64 count = 0;
        for (tagARC *a = b->incoming; a; a = a->nextIncoming)
            count += a->count;
        b->count = count;
    }
    freemem(FlowGraphPool);
}
