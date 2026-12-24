// Global data-flow: apply both sparse alias sets to the current block.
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
void SbvCopy(tagBV *, tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);

struct AliasState {
    char pad_0[0xdd54];
    tagBV *live, *kill, *aliasKill, *aliasLive;
    char pad_dd64[0xe29c - 0xdd64];
    tagBV **direct;
    tagBV **indirect;
};
extern __declspec(thread) AliasState tls_0;

static __forceinline void UnionInto(tagBV *dst, tagBV *src)
{
    tagSBV *out = dst->head;
    if (!out) {
        SbvCopy(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *in = src->head;
    while (out) {
        if (!in)
            return;
        unsigned base = in->firstBit;
        if (out->firstBit > base) {
            tagSBV *fresh = SbvAlloc(dst);
            fresh->firstBit = base;
            fresh->next = out;
            *link = fresh;
            out = fresh;
        } else if (out->firstBit < base) {
            link = &out->next;
            out = *link;
            continue;
        }
        out->bits |= in->bits;
        in = in->next;
        link = &out->next;
        out = *link;
    }
    for (; in; in = in->next) {
        tagSBV *tail = SbvAlloc(dst);
        tail->firstBit = in->firstBit;
        tail->bits = in->bits;
        *link = tail;
        link = &tail->next;
    }
}

static __forceinline void SubtractFrom(tagBV *dst, tagBV *src)
{
    tagSBV *a = dst->head;
    tagSBV *b = src->head;
    while (a && b) {
        unsigned long right = b->firstBit;
        unsigned long left = a->firstBit;
        if (left < right) {
            a = a->next;
        } else if (left > right) {
            b = b->next;
        } else {
            a->bits &= ~b->bits;
            b = b->next;
            if (!a->bits) {
                tagSBV *node = a;
                a = a->next;
                SbvFreeNode(dst, node);
            } else {
                a = a->next;
            }
        }
    }
}

// @ 0x1017cb20 forced 0,2,3,4,6,7,8,9,11,12,13,14,15,16,20,21,22,24,25,26,28,29,30,31,32,33,34,42,35,36,37,38,43,39,41,1,23,17,19,27,5,10,40,18; prio _link$1 first; reg _link$1 ebx; reg _a$1 esi; reg _b$1 edi; reg _out$1#1 esi; reg _out$1#2 edi; reg _in$1#1 edi; reg _in$1#2 esi; reg s641 ecx
void GdfGenAliases(unsigned index)
{
    tagBV *direct = tls_0.direct[index];
    tagBV *indirect = tls_0.indirect[index];
    UnionInto(tls_0.live, direct);
    SubtractFrom(tls_0.kill, direct);
    UnionInto(tls_0.aliasLive, indirect);
    SubtractFrom(tls_0.aliasKill, indirect);
}
