// build: /O2
// Killing a complete subrange updates both live/kill pairs. The two sets
// are sparse chains of 64-bit words with their own per-pool free lists.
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


struct SymbolInfo {
    char pad_0[0x20];
    unsigned flags;
};

struct SymList {
    int field_0;
    unsigned opcode;
};
struct tagSYM {
    char pad_0[4];
    SymbolInfo *info;
    int field_8;
    tagSYM *base;
    tagSYM *next;
    char pad_14[8];
    SymList *list;
    unsigned index;
    int size, offset;
};

static __forceinline bool IgnoreBase(tagSYM *base)
{
    return base->base->info && base->info && (base->info->flags & 0x400);
}

void GdfKillSymList(tagSYM *);

char *getmem(unsigned pool, unsigned bytes);

struct VectorState {
    char pad_0[0x450];
    tagSBV *first[47];
    tagSBV *last[47];
    char pad_5c8[0xdd54 - 0x5c8];
    tagBV *live, *kill, *aliasKill, *aliasLive;
};
extern __declspec(thread) VectorState tls_0;

// The first node goes to the caller and the other nine replenish the pool.
static __forceinline tagSBV *AllocateWord(tagBV *v)
{
    VectorState *state = &tls_0;
    __assume(state != 0);
    int pool = v->pool;
    tagSBV *word = state->first[pool];
    if (word)
        state->first[pool] = word->next;
    else {
        word = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *last = word + 9;
        state->first[pool] = word + 1;
        for (tagSBV *p = word + 1; p < last; ++p)
            p->next = p + 1;
        state->last[pool] = last;
        last->next = 0;
    }
    word->next = 0;
    word->bits = 0;
    return word;
}

static __forceinline void ReleaseWord(tagBV *v, tagSBV *word)
{
    VectorState *state = &tls_0;
    __assume(state != 0);
    int pool = v->pool;
    tagSBV *prev = v->head;
    while (prev && prev->next != word)
        prev = prev->next;
    if (prev)
        prev->next = word->next;
    else
        v->head = word->next;
    word->next = 0;
    if (state->first[pool])
        state->last[pool]->next = word;
    else
        state->first[pool] = word;
    state->last[pool] = word;
}

extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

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
        word = AllocateWord(v);
        word->firstBit = base;
        word->next = *link;
        *link = word;
    }
    word->bits |= BIT_masks[index & 63];
}

static __forceinline void ClearBit(tagBV *v, unsigned index)
{
    unsigned base = index & ~63u;
    for (tagSBV *word = v->head; word; word = word->next) {
        if (word->firstBit < base)
            continue;
        if (word->firstBit == base) {
            word->bits &= BIT_clear_masks[index & 63];
            if (!word->bits)
                ReleaseWord(v, word);
        }
        break;
    }
}

// @ 0x10179400 open 69% regalloc: with `frame align on` and `counts entry=1000 fill` 90% of the instructions agree. The rest: the original loads the thread block from fs:[0x2c] and _tls_index again at nearly every access where ours spills one pointer to it, and the weights of the profile. Tried without effect: _ReadWriteBarrier at every step, volatile lists and sets, each cse site off (L12#3 and L10#2 help a little). Reading s->index again for each set scores 73%, but the original reads it once
void GdfKillSym(tagSYM *sym)
{
    tagSYM *base = sym->base;
    if (IgnoreBase(base))
        return;
    for (tagSYM *s = base; s; s = s->next) {
        if (sym->offset > s->offset || sym->offset + sym->size < s->offset + s->size)
            continue;
        unsigned index = s->index;
        SetBit(tls_0.kill, index);
        ClearBit(tls_0.live, index);
        SetBit(tls_0.aliasKill, index);
        ClearBit(tls_0.aliasLive, index);
    }
    if (sym->list && sym->list->opcode == 0x4fe)
        GdfKillSymList(sym);
}
