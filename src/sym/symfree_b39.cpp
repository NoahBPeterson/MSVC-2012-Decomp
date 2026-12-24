// SymFree: frees a back-end symbol and the ones chained behind it, and takes the first out of the front end's symbol map.
//
// The map and the symbol table are thread-local variables of their own here: c2 cannot fold the address of the map into
// the bucket's offset, which gives the original's `add ebx, 8`.

#include "tuple.h"

// A front-end symbol: only what this function reads.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long hash;         // 0x28
};
#pragma pack(pop)

// One entry of the front-end symbol map at thread offset 0x858.
struct FESymMapEntry {
    FESymMapEntry *next;        // 0x00
    tagSYMBOL *sym;             // 0x04
    void *beSym;                // 0x08
    char field_c[0x18 - 0xc];
};

// A back-end symbol (the fields read here).
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;          // +4: the front end's symbol
    unsigned char kind;         // +8
    char field_9[3];
    tagSYM *base;               // +0xc
    tagSYM *part;               // +0x10: the next symbol freed with this one
    char field_14[0x20 - 0x14];
    unsigned long number;       // +0x20: the key
    char field_24[8];
    tagSYM *freeNext;           // +0x2c
};

// The symbol table of the function being compiled.
struct tagBESYMTAB {
    char field_0[0x2c];
    tagSYM *freeTemps;          // +0x2c
    tagSYM *freeFrame;          // +0x30
    tagSYM *freeGlobals;        // +0x34
    tagSYM *freeOther;          // +0x38
    char field_3c[4];
    struct tagBV *frameKeys;    // +0x40
    struct tagBV *globalKeys;   // +0x44
    struct tagBV *field_48;     // +0x48
};

// The sparse bit vector and its chunks (src/bitvect/storage.h has the same).
typedef unsigned __int64 BitWord;
extern const BitWord BIT_clear_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { BitWord *words; tagSBV *head; };
    int pool : 8;
    unsigned bitCount : 24;
};

char *getmem(unsigned pool, unsigned bytes);
void __fastcall SbvFreeNode(tagBV *bv, tagSBV *node);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);

static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

// SbvClrBit's body, inlined where the original's profile inlined it.
static __forceinline void ClrBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (node) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(bv, node);
    }
}

// The front-end symbol map, at thread offset 8.
struct FeSymMapBlock {
    char field_0[0x850];
    FESymMapEntry *buckets[0x400];
    __forceinline FESymMapEntry *Entry(tagSYMBOL *symbol);
};

__forceinline FESymMapEntry *FeSymMapBlock::Entry(tagSYMBOL *symbol)
{
    unsigned index = symbol->hash & 0x3ff;
    FESymMapEntry *entry = buckets[index];
    while (entry && entry->sym != symbol)
        entry = entry->next;
    if (!entry) {
        entry = (FESymMapEntry *)getmem(0, sizeof(FESymMapEntry));
        entry->sym = symbol;
        entry->next = buckets[index];
        buckets[index] = entry;
    }
    return entry;
}

extern __declspec(thread) FeSymMapBlock tls_8;
extern __declspec(thread) tagBESYMTAB *tls_11534;  // the symbol table of the function being compiled

// @ 0x10060ef0 forced 0,7,8,25,26,27,9,13,14,15,16,17,20,18,19,21,22,24,1,2,4,6,23,3/5,10,11,12; reg _kind$1 al; reg _next$1#2 ecx; reg __tls_index$1#1 edi; reg __tls_array$1#1 ecx; reg __tls_index$1#2 eax; reg __tls_array$1#2 ebx
void __fastcall SymFree(tagSYM *s)
{
    tagSYMBOL *symbol = s->symbol;
    unsigned char kind = s->kind;
    if (symbol)
        tls_8.Entry(symbol)->beSym = 0;
    do {
        tagSYM *next = s->part;
        unsigned long number = s->number;
        s->kind = 16;
        switch (kind) {
        case 3:
            s->freeNext = tls_11534->freeTemps;
            tls_11534->freeTemps = s;
            break;
        case 4: case 5:
            ClrBit(tls_11534->frameKeys, number);
            s->freeNext = tls_11534->freeFrame;
            tls_11534->freeFrame = s;
            break;
        case 7: case 8:
            SbvClrBit(tls_11534->globalKeys, number);
            SbvClrBit(tls_11534->field_48, number);
            s->freeNext = tls_11534->freeGlobals;
            tls_11534->freeGlobals = s;
            break;
        case 9: case 10: case 11:
            s->freeNext = tls_11534->freeOther;
            tls_11534->freeOther = s;
            break;
        default:
            __assume(0);
        }
        s = next;
    } while (s);
}
