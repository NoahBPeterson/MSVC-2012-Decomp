// The class graph and its token hash table (1000 buckets and the graph at the end).
struct tagGRAPHNODE {
    char field_0[0x20];
    unsigned field_20;
    char field_24[0x14];
};
struct tagGRAPH {
    tagGRAPHNODE *first, *last;
    tagGRAPHNODE *orderFirst, *orderLast;
    unsigned pool, nodeSize, edgeSize;
    void *freeNodes, *freeEdges;
    char field_24[0x10];
    tagGRAPHNODE *root;
    struct tagOOHASH *hash;
};
struct tagOONODE;
struct tagOOHASH {
    tagOONODE *buckets[1000];
    tagGRAPH *graph;
};
char *getmem(unsigned pool, unsigned size);
tagGRAPHNODE *GrAllocNode(tagGRAPH *graph);
tagGRAPHNODE *GrInsertNode(tagGRAPH *graph, tagGRAPHNODE *node);

// @ 0x1013dae0 exact
tagOOHASH *__fastcall ooCreateGraph(int)
{
    tagGRAPH *graph = (tagGRAPH *)getmem(4, sizeof(tagGRAPH));
    graph->first = 0;
    graph->last = 0;
    graph->orderFirst = 0;
    graph->orderLast = 0;
    graph->pool = 4;
    graph->nodeSize = 0x38;
    graph->edgeSize = 0x10;
    graph->freeNodes = 0;
    graph->freeEdges = 0;
    tagOOHASH *hash = (tagOOHASH *)getmem(4, sizeof(tagOOHASH));
    for (int i = 0; i < 1000; i++)
        hash->buckets[i] = 0;
    graph->hash = hash;
    hash->graph = graph;
    tagGRAPHNODE *node = GrAllocNode(graph);
    GrInsertNode(graph, node);
    graph->root = node;
    node->field_20 = 0;
    return hash;
}
