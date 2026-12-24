// Mark referenced symbols live and remove the whole alias chain from the kill set.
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

static __forceinline tagSBV *FindWord(tagBV *v, unsigned base)
{
    for (tagSBV *word = v->head; word; word = word->next) {
        if (word->firstBit < base)
            continue;
        if (word->firstBit == base)
            return word;
        break;
    }
    return 0;
}

static __forceinline void SetBit(tagBV *v, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV **link = &v->head;
    tagSBV *word = *link;
    while (word && word->firstBit < base) {
        link = &word->next;
        word = *link;
    }
    if (!word || word->firstBit != base) {
        word = SbvAlloc(v);
        word->firstBit = base;
        word->next = *link;
        *link = word;
    }
    word->bits |= BIT_masks[index & 63];
}

static __forceinline void ClearBit(tagBV *v, unsigned index)
{
    tagSBV *word = FindWord(v, index & ~63u);
    if (word) {
        word->bits &= BIT_clear_masks[index & 63];
        if (!word->bits)
            SbvFreeNode(v, word);
    }
}

static __forceinline bool TestBit(tagBV *v, unsigned index)
{
    tagSBV *word = FindWord(v, index & ~63u);
    if (word && (word->bits & BIT_masks[index & 63]))
        return true;
    return false;
}

// @ 0x1016e980 open 89% regalloc: frame size matches but the alias cursor takes esi instead of ebx and the allocation path is laid out differently
void GdfSetAliasSymsLive(unsigned index, tagBV *live, tagBV *kill)
{
    if (index >= tls_0.count)
        index = tls_0.extra[index - tls_0.count].index;

    AliasLink *link = tls_0.groups[index];
    AliasLink *parent = 0;
    while (link) {
        tagSYM *symbol = link->symbol;
        if (symbol->kind == 0xc) {
            parent = link;
            link = symbol->children;
            // The empty-child path advances directly through the parent link.
            if (!link) {
                link = parent->next;
                continue;
            }
            symbol = link->symbol;
        }

        if (!IgnoreBase(symbol->base)) {
            unsigned char marked = symbol->definition ? symbol->marked : TestBit(live, symbol->index);
            if (!marked)
                SetBit(live, symbol->index);
            for (tagSYM *s = symbol->base; s; s = s->next)
                ClearBit(kill, s->index);
        }

        link = link->next;
        if (!link && parent) {
            link = parent->next;
            parent = 0;
        }
    }
}
