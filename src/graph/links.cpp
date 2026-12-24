// build: /Ob1
#include <string.h>

char *getmem(unsigned pool, unsigned size);
struct tagGRAPHNODE;
struct tagGRAPHEDGE {
    tagGRAPHEDGE *nextOut;
    tagGRAPHEDGE *nextIn;
    tagGRAPHNODE *source;
    tagGRAPHNODE *sink;
};

struct tagGRAPHNODE {
    tagGRAPHNODE *next;
    tagGRAPHNODE *prev;
    tagGRAPHEDGE *incoming;
    tagGRAPHEDGE *outgoing;
    // The DFS stack becomes the order list as each node finishes.
    union { tagGRAPHNODE *parent; tagGRAPHNODE *orderNext; };
    union { tagGRAPHEDGE *pending; tagGRAPHNODE *orderPrev; };
    unsigned flags;
};

struct tagGRAPH {
    tagGRAPHNODE *first, *last;
    tagGRAPHNODE *orderFirst, *orderLast;
    unsigned pool, nodeSize, edgeSize;
    tagGRAPHNODE *freeNodes;
    tagGRAPHEDGE *freeEdges;
};

// @ 0x10045910 forced 0,2,3,1
tagGRAPHNODE *GrAllocNode(tagGRAPH *graph)
{
    tagGRAPHNODE *node = graph->freeNodes;
    if (node) {
        graph->freeNodes = node->next;
        memset(node, 0, graph->nodeSize);
    } else {
        node = (tagGRAPHNODE *)getmem(graph->pool, graph->nodeSize);
    }
    return node;
}

// @ 0x100458e0 forced 0,1,3,2
tagGRAPHNODE *GrAddNode(tagGRAPH *graph)
{
    tagGRAPHNODE *node = GrAllocNode(graph);
    node->prev = graph->last;
    if (!graph->first)
        graph->first = node;
    else
        graph->last->next = node;
    graph->last = node;
    return node;
}

// @ 0x100458b0 forced 0,1,6,2,3,5,4; frame align pad
tagGRAPHNODE *GrInsertNode(tagGRAPH *graph, tagGRAPHNODE *before)
{
    if (!before)
        return GrAddNode(graph);
    tagGRAPHNODE *node = GrAllocNode(graph);
    node->next = before;
    node->prev = before->prev;
    if (node->prev)
        node->prev->next = node;
    else
        graph->first = node;
    before->prev = node;
    return node;
}

// @ 0x100b8c00 forced 0,1,3,4,6,2,5
void GrDeleteNode(tagGRAPH *graph, tagGRAPHNODE *node)
{
    if (node->prev)
        node->prev->next = node->next;
    else
        graph->first = node->next;
    if (node->next)
        node->next->prev = node->prev;
    else
        graph->last = node->prev;
    node->next = graph->freeNodes;
    graph->freeNodes = node;
}

// @ 0x10106a40 forced 0,3,1,5,2,4
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *source, tagGRAPHNODE *sink)
{
    for (tagGRAPHEDGE *edge = source->outgoing; edge; edge = edge->nextOut)
        if (edge->sink == sink)
            return edge;
    return 0;
}

// @ 0x10106550 forced 0,1,3,2; reg t155 eax; reg t156 eax
tagGRAPHEDGE *GrAddEdge(tagGRAPH *graph, tagGRAPHNODE *source, tagGRAPHNODE *sink)
{
    tagGRAPHEDGE *edge = graph->freeEdges;
    if (edge)
        graph->freeEdges = edge->nextOut;
    else
        edge = (tagGRAPHEDGE *)getmem(graph->pool, graph->edgeSize);
    edge->nextOut = source->outgoing;
    edge->nextIn = sink->incoming;
    edge->source = source;
    edge->sink = sink;
    source->outgoing = edge;
    sink->incoming = edge;
    return edge;
}

// @ 0x100b7340 forced 0,3,1,4,7,5,8,6,2
void GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge)
{
    tagGRAPHEDGE **out = &edge->source->outgoing;
    while (*out && *out != edge)
        out = &(*out)->nextOut;
    *out = edge->nextOut;
    tagGRAPHEDGE **in = &edge->sink->incoming;
    while (*in && *in != edge)
        in = &(*in)->nextIn;
    *in = edge->nextIn;
    edge->nextOut = graph->freeEdges;
    graph->freeEdges = edge;
}

// @ 0x101086b0 forced 0,1,2,3,4,5,6,7,8,9,11,12,10
void GrInitDFOWalk(tagGRAPH *graph)
{
    graph->orderLast = 0;
    for (tagGRAPHNODE *p = graph->first; p; p = p->next)
        p->flags &= ~1u;

    tagGRAPHNODE *node = graph->first;
    node->parent = 0;
    node->flags |= 1;
    node->pending = node->outgoing;
    for (;;) {
        for (tagGRAPHEDGE *edge = node->pending; ; ) {
            if (!edge) {
                tagGRAPHNODE *finished = node;
                node = node->parent;
                if (graph->orderLast) {
                    graph->orderLast->orderNext = finished;
                    finished->orderPrev = graph->orderLast;
                } else {
                    graph->orderFirst = finished;
                    finished->orderPrev = 0;
                }
                graph->orderLast = finished;
                if (!node)
                    return;
                break;
            }
            tagGRAPHNODE *child = edge->sink;
            edge = edge->nextOut;
            if (child->flags & 1)
                continue;
            node->pending = edge;
            child->flags |= 1;
            child->parent = node;
            child->pending = child->outgoing;
            node = child;
            break;
        }
    }
}
