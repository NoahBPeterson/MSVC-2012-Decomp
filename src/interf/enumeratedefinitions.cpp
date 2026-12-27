// Number definition operands and remember their numbers in the symbol's sparse vector. The optional second vector collects flagged definitions.
#include "context.h"
#pragma pack(push, 4)
struct tagSBV {
    unsigned base;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};
struct DefInfo {
    tagBV *defs;
};
struct tagSYM {
    char pad_0[9];
    unsigned char flags;
    char pad_a;
    unsigned char flags_b;
    char pad_c[0x2c];
    DefInfo *info;
};
class Tuple {
public:
    char pad_0[4];
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[0xa];
    unsigned defNumber;
    char pad_1c[8];
    tagSYM *sym;
    char pad_28[0xc];
    Tuple *dst;
};
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
extern const unsigned __int64 BIT_masks[];
tagSBV *__fastcall SbvAlloc(tagBV *);

static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV **link = &bv->head;
    for (tagSBV *node; (node = *link) != 0; link = &node->next)
        if (node->base >= base) {
            if (node->base == base)
                return node;
            break;
        }
    tagSBV *node = SbvAlloc(bv);
    node->base = base;
    node->next = *link;
    *link = node;
    return node;
}
static __forceinline void AddDefinition(tagBV *bv, unsigned index)
{
    tagSBV *node = GetOrAddNode(bv, index);
    node->bits |= BIT_masks[index & 63];
}

// @ 0x10052430 forced 0,1,2,3,4,5,24,25,26,27,28,29,6,7,8,9,10,12,13,11,14,15,16,17,18,20,21,19,22,23
unsigned __fastcall EnumerateDefinitions(Tuple *t, unsigned next)
{
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *d = t->dst; d; d = d->next) {
            if (d->kind == 2 && (d->sym->flags & 8)) {
                DefInfo *info = d->sym->info;
                d->defNumber = next;
                AddDefinition(info->defs, next);
                if (d->sym->flags_b & 0x20)
                    AddDefinition(State()->tls_ec8c, next);
                ++next;
            } else {
                d->defNumber = 0;
            }
        }
    }
    return next;
}
