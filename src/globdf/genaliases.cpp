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
    tagSBV *out = dst->head;
    tagSBV *in = src->head;
    while (out && in) {
        if (out->firstBit > in->firstBit) {
            in = in->next;
            continue;
        }
        if (out->firstBit == in->firstBit) {
            out->bits &= ~in->bits;
            in = in->next;
            if (!out->bits) {
                tagSBV *empty = out;
                out = out->next;
                SbvFreeNode(dst, empty);
                continue;
            }
        }
        out = out->next;
    }
}

// @ 0x1017cb20 open 97% regalloc: the 0x14 frame matches but the TLS base takes esi and the first merge cursor spills in a different slot
void GdfGenAliases(unsigned index)
{
    tagBV *direct = tls_0.direct[index];
    tagBV *indirect = tls_0.indirect[index];
    UnionInto(tls_0.live, direct);
    SubtractFrom(tls_0.kill, direct);
    UnionInto(tls_0.aliasLive, indirect);
    SubtractFrom(tls_0.aliasKill, indirect);
}
