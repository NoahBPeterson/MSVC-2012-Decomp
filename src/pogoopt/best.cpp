// build: ltcg
// Growing a trace: the best successor and the best predecessor of a block (pogoopt.obj). The whole-program build
// is what lets the counts read before the FbvTestBit calls stay good after them, as in the original.

// A bit vector: 64-bit words, the bits numbered from bit 0 of the first word.
struct tagBV {
    unsigned __int64 *words;
};
struct tagBLOCK;

// An arc of the flow graph: on its source's successor list and its target's predecessor list.
struct tagARC {
    tagARC *nextSucc;               // 0
    tagARC *nextPred;               // 4
    tagBLOCK *src;                  // 8
    tagBLOCK *dst;                  // c
    char pad_10[0x18 - 0x10];
    __int64 count;                  // 18: profile count
};

enum {
    BLK_USED = 1,                   // already in a trace
    BLK_LOOP_CLOSING = 0x100000,    // set by PogoOptPrepTraceFormation: a block that closes a loop
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0
    tagBLOCK *prev;                 // 4
    tagARC *preds;                  // 8
    tagARC *succs;                  // c
    char pad_10[0x18 - 0x10];
    union {
        unsigned flags;             // 18
        unsigned char flags0;       // 18: its low byte
    };
    char pad_1c[0x9c - 0x1c];
    tagBV *dom;                     // 9c: the blocks that dominate this one, by number
    char pad_a0[0xb8 - 0xa0];
    int number;                     // b8: lexical position
    char pad_bc[0xd0 - 0xbc];
    __int64 count;                  // d0: profile count
};

extern const unsigned __int64 BIT_masks[64];

// A stand-in with FbvTestBit's code (src/bitvect/operations.cpp): what matters is that it writes no memory.
__declspec(noinline) unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit)
{
    if (!(bv->words[bit >> 6] & BIT_masks[bit & 63]))
        return 0;
    return 1;
}

// The block that continues b's trace forwards, or 0. Candidates are unused blocks between first and last that do not
// close a loop. With a count, the heaviest arc wins (the first of equal ones) whose target has a count and takes no
// heavier arc from another unused block that is not a back arc into it; a block with exactly two successors and no
// back arc keeps it only when the arc carries minPct percent of its count. Without a count, a never-run successor
// with b as its only predecessor, reached by a forward arc: the one that follows b if it qualifies, else the last.
// @ 0x10214590 forced prio s#1 5; prio a 6; prio nsucc 26
tagBLOCK *__fastcall PogoOptFindBestSuccessorFull(tagBLOCK *b, tagBLOCK *first, tagBLOCK *last, unsigned minPct)
{
    int sawBack = 0;
    tagARC *bestArc = 0;
    int nsucc = 0;
    __int64 count = b->count;
    tagARC *a;
    if (count == 0) {
        for (a = b->succs; a; a = a->nextSucc) {
            tagBLOCK *s = a->dst;
            if (s->count == 0 && s->preds && !s->preds->nextPred && !(s->flags & BLK_USED) &&
                s->number >= first->number && s->number <= last->number &&
                (s->number > b->number || (!(s->flags & BLK_LOOP_CLOSING) && !FbvTestBit(b->dom, s->number)))) {
                if (b->next == s)
                    return s;
                bestArc = a;
            }
        }
        if (bestArc)
            return bestArc->dst;
        return 0;
    }
    for (a = b->succs; a; a = a->nextSucc) {
        tagBLOCK *s = a->dst;
        nsucc++;
        int num = s->number;
        if (num <= b->number && ((s->flags & BLK_LOOP_CLOSING) || FbvTestBit(b->dom, num))) {
            sawBack = 1;
            continue;
        }
        if ((s->flags & BLK_USED) || s->number < first->number || s->number > last->number ||
            (s->flags & BLK_LOOP_CLOSING))
            continue;
        if (a->count <= 0 || s->count <= 0)
            continue;
        tagARC *best = a;
        for (tagARC *p = s->preds; p; p = p->nextPred) {
            tagBLOCK *ps = p->src;
            if (!(ps->flags & BLK_USED) && p->count > best->count &&
                (num > ps->number || !FbvTestBit(ps->dom, num)))
                best = p;
        }
        if (best != a)
            continue;
        if (bestArc && a->count <= bestArc->count)
            continue;
        bestArc = a;
    }
    if (bestArc) {
        if (sawBack || nsucc != 2)
            return bestArc->dst;
        if (count > 0) {
            if (bestArc->count * 100 / count >= minPct)
                return bestArc->dst;
        }
    }
    return 0;
}

// The block that continues b's trace backwards, or 0: the mirror of PogoOptFindBestSuccessorFull over b's
// predecessors, where a qualifying predecessor that closes a loop is taken at once, and the share is of the
// predecessor's count.
// @ 0x10214310 exact
tagBLOCK *__fastcall PogoOptFindBestPredecessorFull(tagBLOCK *b, tagBLOCK *first, tagBLOCK *last, unsigned minPct)
{
    int sawBack = 0;
    tagARC *a;
    if (b->count == 0) {
        tagARC *found = 0;
        for (a = b->preds; a; a = a->nextPred) {
            tagBLOCK *p = a->src;
            if (p->count == 0 && p->succs && !p->succs->nextSucc && !(p->flags & BLK_USED) &&
                p->number >= first->number && p->number <= last->number &&
                (b->number > p->number || (!(b->flags & BLK_LOOP_CLOSING) && !FbvTestBit(p->dom, b->number)))) {
                if (p->next == b)
                    return p;
                found = a;
            }
        }
        if (found)
            return found->src;
        return 0;
    }
    tagARC *bestArc = 0;
    for (a = b->preds; a; a = a->nextPred) {
        int num = a->src->number;
        if (b->number <= num && ((b->flags & BLK_LOOP_CLOSING) || FbvTestBit(a->src->dom, b->number))) {
            sawBack = 1;
            continue;
        }
        // the used bit read as a byte: the dword read of the loop-closing test below is then made again, not reused
        if ((a->src->flags0 & BLK_USED) || num < first->number || num > last->number)
            continue;
        __int64 arcCount = a->count;
        if (arcCount <= 0)
            continue;
        tagARC *best = a;
        for (tagARC *s = a->src->succs; s; s = s->nextSucc) {
            unsigned flags = s->dst->flags;
            if (!(flags & BLK_USED) && s->count > best->count &&
                (s->dst->number > num || (!(flags & BLK_LOOP_CLOSING) && !FbvTestBit(a->src->dom, s->dst->number))))
                best = s;
        }
        if (best != a)
            continue;
        if (a->src->flags & BLK_LOOP_CLOSING)
            return a->src;
        if (bestArc && arcCount <= bestArc->count)
            continue;
        bestArc = a;
    }
    if (!bestArc)
        return 0;
    tagBLOCK *p = bestArc->src;
    int nsucc = 0;
    for (tagARC *s = p->succs; s; s = s->nextSucc)
        nsucc++;
    if (sawBack || nsucc != 2)
        return p;
    if (p->count > 0) {
        if (bestArc->count * 100 / p->count < minPct)
            return 0;
        return p;
    }
    return 0;
}
