// build: ltcg /Ob1
// Read a flow graph from the profile database.
struct tagFLOWGRAPH;
struct tagGRAPH;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;
struct tagBLOCK;
class Tuple;
#include "block.h"
enum _pogo_probe_type { PROBE_CALL = 0x12, PROBE_SIMPLE = 0x13 };

// One block as the database hands it out.
struct PgdSwitchCase {
    int value;
    int target;
};
struct PgdCallProbe {
    int first;
    int site;
    int callee;
    int valueFirst;
};
struct PgdBlock {
    unsigned number;                // 0x00
    int field_4[2];
    unsigned short instructions;    // 0x0c
    unsigned short field_e;
    unsigned short callCount;       // 0x10
    unsigned short field_12[3];
    int hasProbe;                   // 0x18
    int kind;                       // 0x1c
    int target;                     // 0x20
    union {
        int first;                  // 0x24
        unsigned short valueFirst;
    };
    union {
        unsigned caseCount;         // 0x28
        unsigned char count;
    };
    union {
        PgdSwitchCase *cases;       // 0x2c
        unsigned site;
    };
    int field_30;
    PgdCallProbe *calls;            // 0x34
};

struct tagPROBEINFO {
    int field_0[2];
    int first;                      // 0x08
    int field_c;
    unsigned site;                  // 0x10
    union {
        int valueFirst;             // 0x14
        struct {
            unsigned char count;
            unsigned char field_15;
            unsigned short field_16 : 11;
            unsigned short hasProbe : 1;
        };
    };
    tagPROBEINFO *value;            // 0x18
    int field_1c;
    int kind;                       // 0x20
    unsigned hasValue : 1;          // 0x24
};
struct ProbeLink {
    tagPROBEINFO *probe;
    int callee;
    ProbeLink *next;
    unsigned indirect : 1;
};
struct SwitchCase {
    int value;
    union {
        int target;                 // 0x04: the block's number while reading, then the block
        tagBLOCK *block;
    };
    int field_8[2];
    SwitchCase *next;               // 0x10
    int field_14;
};
struct BlockProbes {
    unsigned short instructions;
    unsigned short callCount;
    ProbeLink *calls;               // 0x04
    tagPROBEINFO *probe;            // 0x08
    int field_c[3];
    int kind;                       // 0x18
    union {
        int defaultTarget;          // 0x1c
        tagBLOCK *defaultBlock;
    };
    SwitchCase *cases;              // 0x20
    int field_24;
};
struct ArcNumber {
    ArcNumber *next;
    int field_4[2];
    int target;                     // 0x0c
};
struct tagFLOWGRAPH { tagBLOCK *first; };

extern "C" __declspec(dllimport) PgdBlock *__stdcall PogoDbReadFlowGraph(PgdBlock *previous);
char *getmem(unsigned pool, unsigned size);
tagFLOWGRAPH *FgInitialize(int pool);

// c2's own is in src/fg/queries.cpp. It leaves ecx alone, and the original counts on that between two calls.
__declspec(noinline) tagBLOCK *FgFindBlockInGraph(tagFLOWGRAPH *graph, int number)
{
    tagBLOCK *block = graph->first;
    while (block && block->number != number)
        block = block->next;
    return block;
}

tagGRAPHNODE *GrInsertNode(tagGRAPH *, tagGRAPHNODE *before);
tagGRAPHEDGE *GrAddEdge(tagGRAPH *, tagGRAPHNODE *from, tagGRAPHNODE *to);
void PogoPrepAddArcToList(tagBLOCK *, int number);
tagPROBEINFO *PogoAllocProbeInfoFromPool(_pogo_probe_type, int pool);
tagPROBEINFO *PogoAnnotateValueOpFromPool(Tuple *, __int64, unsigned, int pool);

static __forceinline tagBLOCK *InsertBlock(tagFLOWGRAPH *graph, tagBLOCK *before)
{
    return (tagBLOCK *)GrInsertNode((tagGRAPH *)graph, (tagGRAPHNODE *)before);
}

static __forceinline void AddEdge(tagFLOWGRAPH *graph, tagBLOCK *from, tagBLOCK *to)
{
    GrAddEdge((tagGRAPH *)graph, (tagGRAPHNODE *)from, (tagGRAPHNODE *)to);
}


// @ 0x10219be0 forced frame align on; swap 213; swap 216; swap 218
tagFLOWGRAPH *PogoPrepReadFG()
{
    tagFLOWGRAPH *graph = FgInitialize(0x14);
    tagBLOCK *entry = InsertBlock(graph, 0);
    (*(BlockProbes **)&entry->field_24) = (BlockProbes *)getmem(0x14, sizeof(BlockProbes));
    (*(BlockProbes **)&entry->field_24)->calls = 0;
    (*(BlockProbes **)&entry->field_24)->instructions = 0;
    (*(BlockProbes **)&entry->field_24)->callCount = 0;
    (*(BlockProbes **)&entry->field_24)->probe = 0;
    (*(BlockProbes **)&entry->field_24)->kind = 5;

    tagBLOCK *exit = InsertBlock(graph, 0);
    (*(BlockProbes **)&exit->field_24) = (BlockProbes *)getmem(0x14, sizeof(BlockProbes));
    (*(BlockProbes **)&exit->field_24)->calls = 0;
    (*(BlockProbes **)&exit->field_24)->instructions = 0;
    (*(BlockProbes **)&exit->field_24)->callCount = 0;
    (*(BlockProbes **)&exit->field_24)->probe = 0;
    (*(BlockProbes **)&exit->field_24)->kind = 4;

    unsigned last = 0;              // only ever compared with itself
    for (PgdBlock *record = PogoDbReadFlowGraph(0); record; record = PogoDbReadFlowGraph(record)) {
        tagBLOCK *block = InsertBlock(graph, exit);
        (*(BlockProbes **)&block->field_24) = (BlockProbes *)getmem(0x14, sizeof(BlockProbes));
        block->number = record->number;
        if (last < record->number)
            last = record->number;
        (*(BlockProbes **)&block->field_24)->instructions = record->instructions;
        (*(BlockProbes **)&block->field_24)->callCount = record->callCount;
        (*(BlockProbes **)&block->field_24)->kind = record->kind;
        switch (record->kind) {
        case 3:
            (*(BlockProbes **)&block->field_24)->kind = 2;
        case 2: {
            tagPROBEINFO *info = PogoAnnotateValueOpFromPool(0, 0, 1, 0x14);
            (*(BlockProbes **)&block->field_24)->probe = info;
            info->first = record->valueFirst;
            info->kind = 2;
            info->hasValue = record->hasProbe;
            (*(BlockProbes **)&block->field_24)->defaultTarget = record->target;
            if (record->target != -1)
                PogoPrepAddArcToList(block, record->target);
            SwitchCase *previous = 0;
            (*(BlockProbes **)&block->field_24)->cases = 0;
            for (unsigned i = 0; i < record->caseCount; i++) {
                SwitchCase *c = (SwitchCase *)getmem(0x14, sizeof(SwitchCase));
                c->value = record->cases[i].value;
                c->target = record->cases[i].target;
                if (record->cases[i].target != -1)
                    PogoPrepAddArcToList(block, record->cases[i].target);
                if (previous)
                    previous->next = c;
                else
                    (*(BlockProbes **)&block->field_24)->cases = c;
                previous = c;
            }
            break;
        }
        case 0: {
            tagPROBEINFO *info = PogoAllocProbeInfoFromPool(PROBE_SIMPLE, 0x14);
            info->site = record->site;
            info->first = record->first;
            info->count = record->count;
            info->hasProbe = record->hasProbe;
            (*(BlockProbes **)&block->field_24)->probe = info;
        }
        case 1:
            PogoPrepAddArcToList(block, record->target);
            break;
        }

        ProbeLink *previous = 0;
        if ((*(BlockProbes **)&block->field_24)->callCount) {
            for (unsigned i = 0; i < (*(BlockProbes **)&block->field_24)->callCount; i++) {
                ProbeLink *link = (ProbeLink *)getmem(0x14, sizeof(ProbeLink));
                if (previous)
                    previous->next = link;
                else
                    (*(BlockProbes **)&block->field_24)->calls = link;
                previous = link;
                tagPROBEINFO *info = PogoAllocProbeInfoFromPool(PROBE_CALL, 0x14);
                link->probe = info;
                info->first = record->calls[i].first;
                info->site = record->calls[i].site;
                link->callee = record->calls[i].callee;
                info->valueFirst = record->calls[i].valueFirst;
                if (info->valueFirst) {
                    info->value = PogoAnnotateValueOpFromPool(0, 0, 1, 0x14);
                    info->value->first = info->valueFirst;
                }
                if (link->callee == -1)
                    link->indirect = 1;
            }
        }
        if (previous)
            previous->next = 0;
        else
            (*(BlockProbes **)&block->field_24)->calls = 0;
    }

    for (tagBLOCK *block = graph->first; block; block = block->next) {
        if (block->arcs) {
            ArcNumber *arc = (ArcNumber *)block->arcs;
            block->arcs = 0;
            for (; arc; arc = arc->next)
                AddEdge(graph, block, FgFindBlockInGraph(graph, arc->target));
        }
        BlockProbes *probes = (*(BlockProbes **)&block->field_24);
        switch (probes->kind) {
        case 0:
        case 5:
        case 6:
            if (block->next)
                AddEdge(graph, block, block->next);
            break;
        case 4:
            if (block != exit) {
                AddEdge(graph, block, exit);
                (*(BlockProbes **)&block->field_24)->kind = exit == block->next ? 5 : 1;
            }
            break;
        case 2:
            if (probes->defaultTarget == -1)
                probes->defaultBlock = 0;
            else
                probes->defaultBlock = FgFindBlockInGraph(graph, probes->defaultTarget);
            for (SwitchCase *c = (*(BlockProbes **)&block->field_24)->cases; c; c = c->next) {
                if (c->target == -1)
                    c->block = 0;
                else
                    c->block = FgFindBlockInGraph(graph, c->target);
            }
            break;
        }
    }
    return graph;
}
