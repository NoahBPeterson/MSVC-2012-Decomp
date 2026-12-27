// Block nesting state, indexed by the nesting depth stored in a tuple.
#include "fleet/tuple_s062.h"
#include "context.h"

struct tagBLKNEST;

// @ 0x101de6e0 exact
tagBLKNEST *__fastcall OtlGetBlkNestNode(Tuple *t)
{
    return tlsContext.nestLookup[(unsigned short)t->field_24];
}

struct tagBLKNEST {
    tagBLKNEST *next;
    tagBLKNEST *child;
    char pad_8[8];
    Tuple *field_10;
    Tuple *field_14;
};

// @ 0x101de560 exact
void __fastcall OtlFillBlkNestLookup(tagBLKNEST *node)
{
    do {
        tlsContext.nestLookup[(unsigned short)node->field_10->field_24] = node;
        tlsContext.nestLookup[(unsigned short)node->field_14->field_24] = node;
        if (node->child)
            OtlFillBlkNestLookup(node->child);
        node = node->next;
    } while (node);
}
