// The inheritance graph of the metadata types: giving it its System.Object and
// System.ValueType nodes, and handing the inherited marks down.
// build: /Oi /Zc:wchar_t-
#include <wchar.h>

struct tagGRAPHNODE;
struct tagGRAPHEDGE;
struct tagOONODE;

struct OOEDGE {
    OOEDGE *next;
    unsigned field_4, field_8;
    tagOONODE *sink;
};
struct tagOONODE {
    char field_0[0xc];
    OOEDGE *out;                    // +0x0c: the types derived from this one
    char field_10[0xc];
    tagOONODE *nextInBucket;        // +0x1c
    unsigned token;                 // +0x20
    unsigned definition;            // +0x24: the typedef a typeref resolves to
    unsigned long typeFlags;        // +0x28
    unsigned short *name;           // +0x2c
    unsigned char kind;             // +0x30
    char field_31[3];
    unsigned hasCctor : 1;          // +0x34
    unsigned isValueType : 1;
    unsigned hasShortcut : 1;
    unsigned isMarshalByRef : 1;
};
struct tagGRAPH {
    char field_0[0x34];
    tagOONODE *root;
};
struct tagOOHASH {
    tagOONODE *buckets[1000];
    tagGRAPH *graph;
};

tagGRAPHNODE *GrAllocNode(tagGRAPH *graph);
tagGRAPHNODE *GrInsertNode(tagGRAPH *graph, tagGRAPHNODE *node);
tagGRAPHEDGE *GrAddEdge(tagGRAPH *graph, tagGRAPHNODE *source, tagGRAPHNODE *sink);
void GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);

// Hands the marks of a type down to everything derived from it.
// @ 0x1013d8d0 forced 0,10,1,2,4,5,7,8,9,3,6
void sub_1013d8d0(tagOONODE *node, int hasCctor, int isMarshalByRef)
{
    for (OOEDGE *edge = node->out; edge; edge = edge->next) {
        tagOONODE *derived = edge->sink;
        derived->hasCctor = hasCctor ? 1 : derived->hasCctor;
        derived->isMarshalByRef = isMarshalByRef ? 1 : derived->isMarshalByRef;
        sub_1013d8d0(derived, derived->hasCctor, derived->isMarshalByRef);
    }
}

// Finds or makes the nodes of System.Object and System.ValueType, puts the second below the first, and
// moves the value types that hang from the root below System.ValueType.
// @ 0x1013d940 forced 0,1,2,3,4,5,6,8,10,11,12,13,14,15,17,19,20,21,23,24,26,27,29,30,31,32,33,28,7,16,18,9,25/22; prio t282 first; reg t282 ecx; reg t287 eax
void sub_1013d940(tagGRAPH *graph)
{
    tagOONODE *valueType = 0;
    tagOONODE *object = 0;
    OOEDGE *next;
    for (OOEDGE *edge = graph->root->out; edge; edge = next) {
        next = edge->next;
        tagOONODE *type = edge->sink;
        if (!wcscmp(type->name, L"System.ValueType")) {
            valueType = edge->sink;
            GrDeleteEdge(graph, (tagGRAPHEDGE *)edge);
        } else if (!wcscmp(type->name, L"System.Object")) {
            object = type;
        }
    }
    if (object) {
        object->hasCctor = 0;
        object->isValueType = 0;
    } else {
        object = (tagOONODE *)GrAllocNode(graph);
        GrInsertNode(graph, (tagGRAPHNODE *)object);
        object->token = 0;
        object->hasCctor = 0;
        object->isValueType = 0;
        object->name = L"System.Object";
        GrAddEdge(graph, (tagGRAPHNODE *)graph->root, (tagGRAPHNODE *)object);
    }
    if (valueType) {
        valueType->hasCctor = 0;
        valueType->isValueType = 1;
    } else {
        valueType = (tagOONODE *)GrAllocNode(graph);
        GrInsertNode(graph, (tagGRAPHNODE *)valueType);
        valueType->token = 0;
        valueType->name = L"System.ValueType";
        valueType->hasCctor = 0;
        valueType->isValueType = 1;
    }
    GrAddEdge(graph, (tagGRAPHNODE *)object, (tagGRAPHNODE *)valueType);
    for (OOEDGE *edge = graph->root->out; edge; edge = next) {
        tagOONODE *type = edge->sink;
        next = edge->next;
        if (type->isValueType) {
            GrDeleteEdge(graph, (tagGRAPHEDGE *)edge);
            GrAddEdge(graph, (tagGRAPHNODE *)valueType, (tagGRAPHNODE *)type);
        } else if (type != object && type != valueType) {
            type->hasCctor = 1;
            type->isMarshalByRef = 1;
        }
    }
}
