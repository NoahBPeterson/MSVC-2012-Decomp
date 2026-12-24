// Allocate or recycle a symbol and add its bit to the register class's sparse set.
struct tagSYM {
    unsigned type;                          // 0x00
    tagSYM *source;                         // 0x04
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *representative;                 // 0x0c
    char pad_10[0x10];
    unsigned number;                        // 0x20
    char pad_24[0x10];
    tagSYM *next;                           // 0x34
    char pad_38[4];
    tagSYM *canonical;                      // 0x3c
    char pad_40[0x24];
};
#pragma pack(push, 4)
struct tagSBV {
    unsigned base;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;
};
extern const int RegClass[];
extern const unsigned __int64 BIT_masks[64];
struct TlsState {
    char pad_0[0xca20];
    tagSYM *byNumber[1024];                    // 0xca20
    char pad_da20[0x4e0];
    tagBV *byClass[8];                         // 0xdf00
    tagSYM *freeGlobreg;                       // 0xdf20
    char pad_df24[0x74];
    unsigned counter;                          // 0xdf98
};
extern __declspec(thread) TlsState tls_0;

char *__fastcall getmem(unsigned pool, unsigned size);
tagSBV *__fastcall SbvAlloc(tagBV *set);

// The word that holds `base`, added in front of the first larger one if the set has none.
static __forceinline tagSBV *WordOf(tagBV *set, unsigned base)
{
    tagSBV **link = &set->head;
    tagSBV *block = *link;
    while (block) {
        if (block->base >= base) {
            if (block->base == base)
                return block;
            break;
        }
        link = &block->next;
        block = *link;
    }
    block = SbvAlloc(set);
    block->base = base;
    block->next = *link;
    *link = block;
    return block;
}

static __forceinline void SetBit(tagBV *set, unsigned number)
{
    tagSBV *word = WordOf(set, number & ~63u);
    word->bits |= BIT_masks[number & 63];
}

// @ 0x10188eb0 forced 0,2,4,5,6,9,12,7,8,10,11,3,1; cse L6#5 off; reg _node$1#1 edi; prio _set$1 last
tagSYM *__fastcall GrgNewGlobreg(tagSYM *sym)
{
    if (sym->canonical)
        sym = sym->canonical;
    tagSYM *node;
    if (tls_0.freeGlobreg != 0) {
        node = tls_0.freeGlobreg;
        tls_0.freeGlobreg = node->next;
    } else {
        node = (tagSYM *)getmem(0xf, sizeof(tagSYM));
        node->number = tls_0.counter;
        ++tls_0.counter;
    }
    node->flags |= 1;
    node->source = sym;
    node->representative = node;
    node->kind = 2;

    unsigned number = node->number;
    tagBV *set = tls_0.byClass[RegClass[(sym->type >> 12) & 31]];
    SetBit(set, number);

    unsigned bucket = node->number & 1023;
    node->next = tls_0.byNumber[bucket];
    tls_0.byNumber[bucket] = node;
    return node;
}
