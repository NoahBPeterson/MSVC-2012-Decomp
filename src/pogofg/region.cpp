// Generate block and arc counts for a scaled flow region.
struct tagBLOCK;
struct tagBV;
struct tagARC {
    tagARC *next, *nextPred;
    tagBLOCK *from, *to;
    char field_10[8];
    __int64 count;
    unsigned char counted;
};
struct tagPROBEINFO {
    int field_0, kind;
    char field_8[0x18];
    __int64 taken, notTaken;
    __int64 probability, defaultProbability;
};
struct SwitchCase {
    int field_0;
    SwitchCase *next;
    char field_8[16];
    class Tuple *label;
    int field_1c;
    tagARC *arc;
};
class Tuple {
public:
    int field_0;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[10];
    Tuple *prev;
    char field_1c[12];
    union { tagBLOCK *block; tagPROBEINFO *probe; };
    char field_2c[12];
    __int64 *factor;
    Tuple *field_3c;
    SwitchCase *cases;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *pred, *succ;
    char field_10[8];
    unsigned flags;
    Tuple *first, *last;
    char field_24[0x78];
    tagBV *dominators;
    char field_a0[24];
    int number;
    unsigned char counted;
    char field_bd[0x13];
    __int64 count;
};
struct tagGRAPHNODE;
struct tagGRAPHEDGE;
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
unsigned char FbvTestBit(tagBV *, unsigned long);
void FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);
__int64 PogoFgBackArcCount(tagARC *);
extern __declspec(thread) int tls_10774;

static __forceinline bool isConditional(Tuple *t)
{
    unsigned op = t->opcode;
    return t->field_3c || op == 0x54d ||
        (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af);
}

static __forceinline __int64 scaled(__int64 probability, __int64 count)
{
    return (probability * count / 10000000 + 5) / 10;
}

static __forceinline tagARC *findArc(tagBLOCK *b, tagBLOCK *to)
{
    return (tagARC *)GrFindEdge((tagGRAPHNODE *)b, (tagGRAPHNODE *)to);
}

// @ 0x1020c430 open 92% regalloc: region and edge counters spill differently
void __fastcall PogoFgGenCountsRegion(tagBLOCK *first, tagBLOCK *end, __int64 scale)
{
    int exits;
    // The open-ended path has no boundary against which to count exits.
    int limit = 0x7fffffff;
    __int64 remaining, count;
    if (!end) {
        exits = -1;
        remaining = count = scale;
    } else {
        limit = first->number;
        tagBLOCK *boundary = 0;
        for (tagBLOCK *b = first; b != end; b = b->next) {
            for (tagARC *a = b->pred; a; a = a->nextPred) {
                if (a->counted)
                    continue;
                int n = b->number;
                tagBLOCK *from = a->from;
                int source = from->number;
                if (n <= source && FbvTestBit(from->dominators, n) && source > limit) {
                    boundary = a->from;
                    limit = boundary->number;
                }
            }
        }
        if (!boundary) {
            boundary = end;
            limit = end->number;
        }
        exits = 0;
        for (tagBLOCK *b = first; b != boundary; b = b->next) {
            Tuple *last = b->last->prev;
            if (last->kind == 0x11 && isConditional(last) && last->opcode != 0x54d) {
                tagARC *taken, *other;
                FgTakenNotTaken(b, &taken, &other);
                if (taken->to->number > limit)
                    ++exits;
            }
        }
        Tuple *last = boundary->last->prev;
        if (last->kind == 0x11 && isConditional(last) && last->opcode != 0x54d && last->probe->notTaken)
            ++exits;
        remaining = exits ? scale : 0;
    }

    for (tagBLOCK *b = first; b; b = b->next) {
        if (end || b != first) {
            int back = 0;
            count = 0;
            for (tagARC *a = b->pred; a; a = a->nextPred) {
                if (a->counted)
                    count += a->count;
                else if (a->from->flags & 1) {
                    ++back;
                    a->count = PogoFgBackArcCount(a);
                }
            }
            if (back) {
                Tuple *marker = b->first->next;
                __int64 extra = 0;
                if (*marker->factor > 100000000) {
                    extra = scaled(*marker->factor, count) - count;
                    if (extra < 0)
                        tls_10774 = 1;
                }
                count += extra;
                marker->factor = 0;
            }
        }
        b->count = count;
        b->counted = 1;
        for (Tuple *t = b->first; t != b->last; t = t->next) {
            if ((t->flags & 1) && t->probe && t->probe->kind == 0x12) {
                tagPROBEINFO *probe = t->probe;
                probe->notTaken = scaled(probe->probability, count);
                count -= probe->notTaken;
            }
        }

        Tuple *last = b->last->prev;
        if (last->opcode == 0x54d) {
            tagARC *taken, *other;
            if (b->succ && !b->succ->next)
                other = b->succ;
            else {
                FgTakenNotTaken(b, &taken, &other);
                taken->count = count;
                taken->counted = 1;
            }
            other->count = 0;
            other->counted = 1;
        } else if (last->kind == 0x11 && isConditional(last)) {
            tagPROBEINFO *probe = last->probe;
            tagARC *taken, *other;
            FgTakenNotTaken(b, &taken, &other);
            if (taken->to->number > limit) {
                if (--exits == 0) {
                    taken->count = remaining;
                    taken->counted = 1;
                }
            } else if (other->to->number > limit && probe->notTaken) {
                exits = 0;
                taken->count = count - remaining;
                taken->counted = 1;
            }
            __int64 value;
            if (taken->counted)
                value = taken->count;
            else {
                __int64 weight = probe->taken;
                __int64 sum = weight + probe->notTaken;
                value = sum ? (__int64)((double)weight * 10.0 / (double)sum * (double)count / 10.0) : 0;
            }
            taken->count = value;
            count -= value;
            probe->taken = value;
            other->count = count;
            probe->notTaken = count;
            other->counted = taken->counted = 1;
            if (taken->to->number > limit)
                remaining -= value;
            else if (other->to->number > limit)
                remaining -= count;
        } else if (last->kind == 0x13) {
            Tuple *def = last->field_3c;
            tagPROBEINFO *probe = last->probe;
            int live = 0;
            if (def && probe->defaultProbability)
                live = 1;
            for (SwitchCase *c = last->cases; c; c = c->next)
                if (c->arc->count)
                    ++live;
            __int64 left = count;
            if (def) {
                tagARC *arc = findArc(b, def->block);
                __int64 value = scaled(probe->defaultProbability, count);
                left -= value;
                if (probe->defaultProbability)
                    --live;
                arc->count = value;
                arc->counted = 1;
            }
            for (SwitchCase *c = last->cases; c; c = c->next) {
                tagARC *old = c->arc;
                tagBLOCK *to = c->label->block;
                tagARC *arc = findArc(b, to);
                while (arc->counted || arc->to != to)
                    arc = arc->next;
                __int64 value = 0;
                if (old->count) {
                    value = live == 1 ? left : scaled(old->count, count);
                    left -= value;
                    --live;
                }
                arc->count = value;
                arc->counted = 1;
            }
        } else if (b->succ) {
            b->succ->count = count;
            b->succ->counted = 1;
        }
        if (b == end)
            break;
    }
}
