// build: ltcg
// Remove a closed tuple window from a region, trim its loads and reconnect live exits.
#include "tuple.h"

struct tagSYM {
    char field_0[0xc];
    void *base;
    char field_10[0x14];
    int size;
    int offset;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    char pad_4[0xc];
    unsigned block;
    unsigned position;
    int field_18;
    unsigned char flags;
};
struct tagNCOLREGION {
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;
    char pad_14[0xc];
    tagNCOLLOAD *loads;
};
struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0xc];
};
struct AllocatorState {
    char pad_0[0xf648];
    BlockData *blocks;
    char pad_f64c[4];
    unsigned *blockOf;
    Tuple **tuples;
};
__declspec(thread) AllocatorState tls_0;

char *getmem(unsigned, unsigned);
void NColCleanupLoad(tagNCOLLOAD *);
int NColBlPostDominatesBl(unsigned, unsigned);
void NColExtraLoad(tagNCOLLIFETIME *, tagNCOLREGION *, unsigned, unsigned, tagNCOLLIFETIME *);
void NColAddTransferLoads(tagNCOLLIFETIME *, tagNCOLREGION *, unsigned, tagNCOLLIFETIME *, unsigned, unsigned);

// The original was linked knowing that FindSrcSym leaves edx alone (its own file: tuple/findsrcsym.cpp).
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base == sym->base && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// @ 0x100c6e50 forced 0,1,2,3,4,5,11,12,13,14,15,30,31,32,6,41,42,43,44,45,7,8,9,10,33,34,16,17,18,19,20,21,22,23,24,25,26,27,28,29,46,40,37,38,39,35,36,48,47/49; speed off; frame align pad; counts entry=10000000 fill @23=38930 @24=9961070 L19#1=14718596/148673 L22#1=8014275/80953 L40#1=2554/6809580 L56#1=2113142766/65354930 L67#1=522467459/16158787 @61=9200000 @62=2169297696 L76#1=10000000/0 @107=11801 @108=9988199 L81#1=37526/18725469 L81#2=15916649/2808820 L83#1=4994/9983205 @127=11677 @128=9988323 L6#1=2500/4997500 L6#2=4995001/2499 L23#1=44524/36429
void NColSubtractWindowFromRegion(tagNCOLLIFETIME *life, tagNCOLREGION *region,
                                  tagNCOLLIFETIME *other, unsigned first, unsigned *lastPos)
{
    unsigned last = *lastPos;
    Tuple *t = tls_0.tuples[last];
    unsigned reload;
    if ((1u << t->kind) & 0xa0000) {
        if (Tuple::FindSrcSym(t, other->sym) || Tuple::FindDstSym(t, other->sym)) {
            reload = 0;
        } else {
            reload = last;
            *lastPos = --last;
        }
    } else {
        reload = last + 1;
    }

    tagNCOLTUPRGN *prev = 0;
    for (tagNCOLTUPRGN *r = region->ranges, *next; r; r = next) {
        next = r->next;
        if (r->start > last)
            break;
        if (r->end >= first) {
            if (r->start >= first) {
                if (r->end > last) {
                    r->start = last + 1;
                } else {
                    if (prev)
                        prev->next = next;
                    else
                        region->ranges = next;
                    if (next)
                        next->prev = prev;
                    continue;
                }
            } else if (r->end > last) {
                tagNCOLTUPRGN *tail = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
                tail->start = last + 1;
                tail->end = r->end;
                r->end = first - 1;
                tail->next = r->next;
                if (r->next)
                    r->next->prev = tail;
                r->next = tail;
                tail->prev = r;
                r = tail;
            } else {
                r->end = first - 1;
            }
        }
        prev = r;
    }

    tagNCOLLOAD *prior = 0;
    for (tagNCOLLOAD *load = region->loads, *after; load; load = after) {
        after = load->next;
        unsigned pos = load->position;
        if (load->flags & 1) {
            unsigned finish = tls_0.blockOf[last];
            unsigned block = load->block;
            if (finish != block && !NColBlPostDominatesBl(finish, block)) {
                prior = load;
                continue;
            }
            pos = tls_0.blocks[block].start;
        }
        if (pos >= first && pos <= last) {
            NColCleanupLoad(load);
            if (prior)
                prior->next = after;
            else
                region->loads = after;
        } else {
            prior = load;
        }
    }

    if (!reload) {
        NColAddTransferLoads(life, region, last, other, 0, 0);
    } else {
        tagNCOLTUPRGN *r;
        for (r = region->ranges; r; r = r->next)
            if (r->start <= reload && r->end >= reload)
                break;
        if (r)
            NColExtraLoad(life, region, reload, tls_0.blockOf[last], other);
    }

    unsigned finish = tls_0.blockOf[last];
    unsigned start = tls_0.blockOf[first];
    for (unsigned block = start; block < finish; ++block)
        NColAddTransferLoads(life, region, tls_0.blocks[block].start, other, start, finish);
}
