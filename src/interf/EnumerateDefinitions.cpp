// Numbering the definitions of a tuple list: each destination symbol gets its number and the number goes into its bit vector.
struct tagBV;

struct SbvNode {                        // one 64-bit chunk of a sparse bit vector
    unsigned firstBit;                  // 0x00
    unsigned bits_lo;                   // 0x04
    unsigned bits_hi;                   // 0x08
    SbvNode *next;                      // 0x0c
};
struct SbvHead {                        // the start of tagBV
    SbvNode *head;
};

SbvNode *__fastcall SbvAlloc(tagBV *bv);
struct MaskWord {                       // 64-bit table entry, one half read at a time
    unsigned word;
    unsigned other;
};
extern const MaskWord BIT_masks[];
extern const MaskWord g_100013b4[];
extern __declspec(thread) char tls_8[0x13000];

struct DefSym {
    char pad_0[9];
    unsigned char flags_9;
    char pad_a;
    unsigned char flags_b;
    char pad_c[0x2c];
    tagBV **bv;                         // 0x38
};
struct DefDst {
    char pad_0[4];
    DefDst *next;                       // 0x04
    char pad_8[4];
    unsigned char kind;                 // 0x0c
    char pad_d[0xb];
    unsigned number;                    // 0x18
    char pad_1c[8];
    DefSym *sym;                        // 0x24
};
class Tuple {
public:
    char pad_0[4];
    Tuple *next;                        // 0x04
    char pad_8[4];
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    char pad_e[0x26];
    DefDst *dst;                        // 0x34
};


// @ 0x10052430 open 87% regalloc: the original keeps n in ebx and tls_index (hoisted out of the inner loop) in edi, spilling the tuple pointer; this build keeps n in a slot. It also threads the bit-vector chunk search (null exit goes straight to the alloc, jae reuses the cmp flags); here the test is repeated after the loop.
unsigned __fastcall EnumerateDefinitions(Tuple *t, unsigned n)
{
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (DefDst *d = t->dst; d; d = d->next) {
            if (d->kind != 2) {
                d->number = 0;
                continue;
            }
            DefSym *sym = d->sym;
            if (!(sym->flags_9 & 8))
                continue;
            d->number = n;
            unsigned key = n & ~0x3fu;
            unsigned bit = n & 0x3f;
            tagBV *bv = *sym->bv;
            SbvNode **link = &((SbvHead *)bv)->head;
            SbvNode *node = *link;
            while (node && node->firstBit < key) {
                link = &node->next;
                node = *link;
            }
            if (!node || node->firstBit != key) {
                SbvNode *fresh = SbvAlloc(bv);
                fresh->firstBit = key;
                fresh->next = *link;
                *link = fresh;
                node = fresh;
            }
            node->bits_lo |= BIT_masks[bit].word;
            node->bits_hi |= g_100013b4[bit].word;
            if (d->sym->flags_b & 0x20) {
                char *state = tls_8;
                __assume(state != 0);   // keeps the original's `add eax, 8` (docs/codegen.md, Thread-local state)
                tagBV *bv2 = *(tagBV **)&state[0xec84];
                SbvNode **link2 = &((SbvHead *)bv2)->head;
                SbvNode *node2 = *link2;
                while (node2 && node2->firstBit < key) {
                    link2 = &node2->next;
                    node2 = *link2;
                }
                if (!node2 || node2->firstBit != key) {
                    SbvNode *fresh = SbvAlloc(bv2);
                    fresh->firstBit = key;
                    fresh->next = *link2;
                    *link2 = fresh;
                    node2 = fresh;
                }
                node2->bits_lo |= BIT_masks[bit].word;
                node2->bits_hi |= g_100013b4[bit].word;
            }
            n++;
        }
    }
    return n;
}
