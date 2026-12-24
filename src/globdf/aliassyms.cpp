// Mark referenced symbols live and remove the whole alias chain from the kill set.
#include "accessors.h"

CHECKED_READ(count)

typedef unsigned __int64 BitWord;

#pragma pack(push, 4)
struct tagSBV {
    unsigned firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
    signed char pool;
};

tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);

struct SymbolInfo {
    char pad_0[0x20];
    unsigned flags;
};

struct AliasLink;

struct tagSYM {
    char pad_0[4];
    SymbolInfo *info;
    unsigned char kind;
    char pad_9[3];
    tagSYM *base;
    tagSYM *next;
    int field_14;
    void *definition;
    int field_1c;
    unsigned index;
    char pad_24[0x14];
    union { AliasLink *children; unsigned char marked; };
};

static __forceinline bool IgnoreBase(tagSYM *base)
{
    return base->base->info && base->info && (base->info->flags & 0x400);
}

struct AliasLink {
    AliasLink *next;
    tagSYM *symbol;
};
struct AliasIndex {
    unsigned index;
    char pad_4[12];
};
struct AliasTable {
    char pad_0[0xebf0];
    AliasLink **groups;
    char pad_ebf4[0xec1c - 0xebf4];
    AliasIndex *extra;
    char pad_ec20[0xec48 - 0xec20];
    unsigned count;
};
extern __declspec(thread) AliasTable tls_0;

extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

static __forceinline void SetBit(tagBV *v, unsigned index)
{
    unsigned wordBit = index & ~63u;
    tagSBV **place = &v->head;
    tagSBV *node = *place;
    while (node && node->firstBit < wordBit) {
        place = &node->next;
        node = *place;
    }
    if (!node || node->firstBit != wordBit) {
        node = SbvAlloc(v);
        node->firstBit = wordBit;
        node->next = *place;
        *place = node;
    }
    node->bits |= BIT_masks[index & 63];
}

static __forceinline void ClearBit(tagBV *v, unsigned index)
{
    unsigned base = index & ~63u;
    for (tagSBV *word = v->head; word; word = word->next) {
        if (word->firstBit >= base) {
            if (word->firstBit == base) {
                word->bits &= BIT_clear_masks[index & 63];
                if (!word->bits)
                    SbvFreeNode(v, word);
            }
            return;
        }
    }
}

static __forceinline bool TestBit(tagBV *v, unsigned index)
{
    unsigned base = index & ~63u;
    for (tagSBV *word = v->head; word; word = word->next) {
        if (word->firstBit >= base) {
            if (word->firstBit == base && (word->bits & BIT_masks[index & 63]))
                return true;
            break;
        }
    }
    return false;
}

// @ 0x1016e980 forced 0,1,2,3,4,11,12,5,6,7,28,34,35,13,29,30,36,37,14,15,16,21,22,25,26,27,31,32,33,23,24,17,18,19,20,8,9,10,38,41,42,46,47,48,43,49,50,44,51,39,40,45; counts entry=1000 L2=999/1 L9=950/50 L22=990/10 L21=990/10 fill; shrinkwrap off; reg _alias$1 ebx; prio _node$1 first; reg _node$1 edx; reg _wordBit$1 edi; prio _wordBit$1 2; prio _place$1 last; prio _live$1 last; reg _place$1 eax; reg t482 eax; reg t491 ecx; blockmove L0#1 off
void GdfSetAliasSymsLive(unsigned index, tagBV *live, tagBV *kill)
{
    if (index >= Read_count(&tls_0))
        index = tls_0.extra[index - Read_count(&tls_0)].index;

    AliasLink *alias = tls_0.groups[index];
    AliasLink *parent = 0;
    while (alias) {
        tagSYM *symbol = alias->symbol;
        if (symbol->kind == 0xc) {
            parent = alias;
            alias = symbol->children;
            // The empty-child path advances directly through the parent link.
            if (!alias) {
                alias = parent->next;
                continue;
            }
            symbol = alias->symbol;
        }

        if (!IgnoreBase(symbol->base)) {
            unsigned char marked = symbol->definition ? symbol->marked : TestBit(live, symbol->index);
            if (!marked)
                SetBit(live, symbol->index);
            for (tagSYM *s = symbol->base; s; s = s->next)
                ClearBit(kill, s->index);
        }

        alias = alias->next;
        if (!alias) {
            alias = parent;
            if (alias) {
                alias = alias->next;
                parent = 0;
            }
        }
    }
}
