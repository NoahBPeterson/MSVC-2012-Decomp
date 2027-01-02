// build: /Zc:wchar_t-
// Combining segments of the layout graph.
#include "accesscontrolled.h"
struct tagCALLGRAPHNODE;
struct tagLOGNODE {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    tagCALLGRAPHNODE *sym;                          // +0x1c
    tagLOGNODE *field_20;
    tagLOGNODE *component;                          // +0x24
    tagLOGNODE *field_28;
    int field_2c;
    __int64 weight;                                 // +0x30
    int field_38;                                   // +0x38
    int field_3c;                                   // +0x3c
};

struct tagLOGEDGE;
struct tagLOGGRAPH {
    tagLOGEDGE *head;                               // +0
    tagLOGEDGE *tail;                               // +4
    int field_8;
    int field_c;
    int edge_pool;                                  // +0x10
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int edge_count;                                 // +0x28
    int field_2c;
    int field_30;
    tagLOGNODE *first_node;                         // +0x34
    int node_count;                                 // +0x38
};

__declspec(noreturn) void assert(const unsigned short *, int);
#define SOURCE_FILE L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\layout.c"

extern AccessControlled<tagLOGGRAPH *, ValidateNoWorkerWrite> LogGraph;

// @ 0x10212d90 forced 0,3,5,6,7,8,9,11,10,2,4,1; reg _a$1 esi
void LayoutCombineSegment(tagLOGNODE *a, tagLOGNODE *b)
{
    tagLOGNODE *bn = b->field_28;
    tagLOGNODE *an = a->field_28;
    if (a != a->component)
        assert(SOURCE_FILE, 0x45);
    if (b != b->component)
        assert(SOURCE_FILE, 0x46);
    if (!an || !bn)
        assert(SOURCE_FILE, 0x47);
    int position = an->field_38 + an->field_3c;
    tagLOGNODE *node = b;
    do {
        node->field_3c = position;
        position += node->field_38;
        node->component = a;
        node = node->field_20;
    } while (node);
    an->field_20 = b;
    a->field_28 = bn;
    b->field_28 = 0;
    LogGraph.value->node_count--;
}
