// Loop hoisting and block-splitting helpers.
#include "context.h"
struct tagBV { void *head; };
struct tagCOMPONENT {
    tagCOMPONENT *next, *parent;
    unsigned long bit;
};
struct tagFUNC;
struct tagBLOCK;
struct tagLOOP;
enum tagMEMPOOL { Permanent };
struct RegInfo { unsigned long bit; };
struct tagSYM {
    char pad[4];
    tagSYM *base;
    unsigned char kind;
    char pad_9[3];
    tagSYM *root;
    char pad_10[4];
    union {
        tagSYM *field_14;
        tagSYM *assigned;
        unsigned mask;
    };
    tagSYM *nextList;
    char pad_1c[4];
    unsigned long bit;
    tagBV *components;
    char pad_28[4];
    tagBLOCK *first, *last;
    char pad_34[4];
    RegInfo *reg;
    char pad_3c[0xc];
    unsigned order;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_e[0xa];
    Tuple *prev;
    unsigned operandFlags;
    char pad_20[4];
    union { tagSYM *sym; tagBV *clobbers; };
    union { tagSYM *reg; tagBV *split; };
    int field_2c;                        // 0x2c
    Tuple *src, *dst;
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertBefore(Tuple *, Tuple *);
};
struct tagARC {
    tagARC *nextSucc, *nextPred;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[4];
    tagARC *pred, *succ;
    char pad_10[8];
    unsigned flags;
    Tuple *first, *last;
    unsigned liveIn, liveOut;
    char pad_2c[8];
    unsigned kill;
    union { tagCOMPONENT *in; unsigned field_38; };
    union { tagCOMPONENT *out; unsigned field_3c; };
    tagBV *bv40, *bv44, *bv48, *bv4c, *ranges;
    char pad_54[0x58];
    tagLOOP *loop;                       // 0xac
    char pad_b0[0xe];
    unsigned short field_be;             // 0xbe
};
struct LoopExit {
    tagBLOCK *block;
    LoopExit *next;
};
struct tagLOOP {
    char pad[8];
    tagLOOP *parent;
    char pad_c[0x18];
    LoopExit *exits;                     // 0x24
    char pad_28[0x10];
    tagBV *bv38;
};
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
tagBV *SbvCreateFrom(tagBV *);
tagBLOCK *FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);

static __forceinline bool HasCopy(tagBLOCK *block, tagSYM *sym, tagSYM *reg)
{
    for (Tuple *q = block->first; q != block->last; q = q->next) {
        if (!(q->flags & 1))
            continue;
        for (Tuple *src = q->src; src; src = src->next)
            if (src->kind == 2 && src->sym == sym)
                return false;
        if (q->opcode == 0x519 && q->dst->sym == sym && q->src->reg == reg)
            return true;
    }
    return false;
}

// @ 0x101b9090 forced 0,1,2,3,4,5,6,7,8,9,10,12,13,14,15,16,17,18,19,11,20,21,22,23,24,25,26,27,28,29,30,31,35,32,33,34,36,37,38,39,40,41,42,43; copyprop L11#5 off; copyprop L12#2 off; reg _src edx
int __fastcall HoistOutOfLoop(tagLOOP *loop, Tuple *t, tagSYM *sym, tagFUNC *func)
{
    tagSYM *reg = t->src->reg;
    if (loop->parent) {
        unsigned long bit = sym->reg->bit;
        for (tagLOOP *parent = loop->parent; parent; parent = parent->parent) {
            if (SbvTestBit(parent->bv38, bit))
                break;
            loop = parent;
        }
    }
    LoopExit *exits = loop->exits;
    for (LoopExit *p = exits; p; p = p->next)
        if (!SbvTestBit(p->block->bv4c, reg->bit))
            return 0;

    for (LoopExit *p = exits; p; p = p->next) {
        tagBLOCK *from = p->block;
        tagARC *next;
        for (tagARC *arc = from->succ; arc; arc = next) {
            tagBLOCK *to = arc->to;
            next = arc->nextSucc;
            if (to->loop == loop)
                continue;
            if (to->pred->nextPred) {
                tagBLOCK *airlock = FgInsertAirlockBlock(func, arc, from, to);
                airlock->bv40 = SbvCreateFrom(to->bv40);
                airlock->bv44 = SbvCreateFrom(to->bv40);
                airlock->field_be = to->field_be;
                airlock->loop = to->loop;
                to = airlock;
            }

            if (HasCopy(to, sym, reg))
                continue;
            Tuple *first = to->first;
            while (!(first->flags & 1) && first->kind != 0x18 && first != to->last)
                first = first->next;
            Tuple::InsertBefore(first, Tuple::Copy(t, Permanent));
            SbvSetBit(to->bv40, reg->field_14->bit);
        }
    }
    return 1;
}

tagCOMPONENT *GetNewComponent();
void MakeComponentsEquivalent(tagCOMPONENT *, tagCOMPONENT *);
tagSYM *GrgNewGlobreg(tagSYM *);
void SbvFreeList(tagBV *);

static __forceinline tagCOMPONENT *JoinSuccessors(tagBLOCK *b, tagCOMPONENT *out)
{
    for (tagARC *arc = b->succ; arc; arc = arc->nextSucc) {
        tagCOMPONENT *other = arc->to->in;
        if (other) {
            if (out) {
                if (out != other)
                    MakeComponentsEquivalent(out, other);
            } else {
                out = other;
            }
        }
    }
    return out;
}

static __forceinline tagCOMPONENT *NewComponent(tagCOMPONENT *&list)
{
    tagCOMPONENT *c = GetNewComponent();
    c->next = list;
    list = c;
    return c;
}

// @ 0x101baab0 exact
void __fastcall NewLiveRanges(tagSYM *sym)
{
    for (; sym; sym = sym->nextList) {
        unsigned mask = sym->mask;
        if (!mask)
            break;
        tagCOMPONENT *list = 0;
        for (tagBLOCK *b = sym->first; ; b = b->next) {
            if (!(b->flags & 1))
                continue;
            // Initializing these before the masks keeps liveOut in edx.
            tagCOMPONENT *in = 0, *out = 0;
            unsigned liveIn = b->liveIn & mask;
            unsigned liveOut = b->liveOut & mask;

            if (liveIn) {
                for (tagARC *arc = b->pred; arc; arc = arc->nextPred) {
                    tagCOMPONENT *other = arc->from->out;
                    if (other) {
                        if (in) {
                            if (in != other)
                                MakeComponentsEquivalent(in, other);
                        } else {
                            in = other;
                            b->in = in;
                        }
                    }
                }
                if (liveOut && !(b->kill & mask)) {
                    out = JoinSuccessors(b, in);
                    if (out)
                        in = out;
                    else {
                        // The same component spans both sides of the block.
                        out = in = GetNewComponent();
                        in->next = list;
                        list = in;
                    }
                    b->in = in;
                } else if (!in) {
                    in = GetNewComponent();
                    in->next = list;
                    list = in;
                    b->in = in;
                }
            }
            if (liveOut && (!liveIn || (b->kill & mask))) {
                out = JoinSuccessors(b, out);
                if (!out)
                    out = NewComponent(list);
            }
            b->out = out;
            if (b == sym->last)
                break;
        }

        SbvFreeList(sym->components);
        if (!list)
            continue;
        for (tagCOMPONENT *c = list; c; c = c->next) {
            if (!c->parent) {
                tagSYM *reg = GrgNewGlobreg(sym->base);
                reg->order = sym->order;
                c->bit = reg->bit;
                reg->nextList = sym;
                SbvSetBit(sym->components, reg->bit);
            }
        }

        // Give equivalent pieces the root's bit, then recycle the whole chain.
        tagCOMPONENT *tail = list;
        for (;;) {
            tagCOMPONENT *root = tail->parent;
            if (root) {
                while (root->parent)
                    root = root->parent;
                tail->bit = root->bit;
            }
            if (!tail->next)
                break;
            tail = tail->next;
        }
        tail->next = tlsContext.components;
        tlsContext.components = list;

        for (tagBLOCK *b = sym->first; ; b = b->next) {
            if (b->in) {
                SbvSetBit(b->bv48, b->in->bit);
                SbvSetBit(b->ranges, b->in->bit);
                b->in = 0;
            }
            if (b->out) {
                SbvSetBit(b->bv4c, b->out->bit);
                SbvSetBit(b->ranges, b->out->bit);
                b->out = 0;
            }
            if (b == sym->last)
                break;
        }
    }
}

void SbvFree(tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvClrBit(tagBV *, unsigned long);
Tuple *ColMakeSplitPointOne(Tuple *, unsigned long);

enum { LastUse = 0x4000, SplitChanged = 0x40000 };

// Reads of a field that c2 repeats at every use, because of the __assume.
static __forceinline unsigned char KindOf(Tuple *opr)
{
    unsigned char kind = opr->kind;
    __assume(kind < 32);
    return kind;
}

static __forceinline tagSYM *RegOf(Tuple *opr)
{
    __assume(opr->kind == 1);
    return opr->reg;
}

// A complete definition of sym resets the available registers and ends the first pass.
static __forceinline bool StopsAtDefinition(Tuple *t, tagSYM *sym, tagBV *live, tagBV *avail, int pass, tagBV *all)
{
    if (t->opcode != 0x518) {
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (KindOf(dst) == 1 && dst->reg == sym) {
                if (dst->operandFlags & 15)
                    return false;
                SbvCopy(avail, all);
                SbvMinus(avail, live);
                if (!pass)
                    return true;
            }
        }
    }
    return false;
}

// @ 0x101b6cd0 forced speed off; reg s405 ecx; reg s412 eax; reg t784 eax; reg t785 eax; reg t788 eax; reg t790 eax
int __fastcall BlockSplitsOne(tagSYM *sym, tagBLOCK *block, tagBV *bv, int pass, tagBV *all)
{
    tagBV *live = SbvCreateFrom(block->bv40);
    tagBV *avail = SbvCreateFrom(bv);
    int result = 0;
    for (Tuple *t = block->first; ; t = t->next) {
        if (t == block->last) {
            if (!pass)
                block->field_3c = block->field_38;
            if (!avail->head) {
                if (t->prev->kind == 0x1b)
                    SbvSetBit(t->prev->split, sym->bit);
                else
                    ColMakeSplitPointOne(t->prev, sym->bit);
                block->flags |= SplitChanged;
                result = 0;
            } else {
                SbvCopy(bv, avail);
                result = 1;
            }
            break;
        }
        if (!(t->flags & 1)) {
            if (KindOf(t) == 0x1b && SbvTestBit(t->split, sym->bit)) {
                if (!pass) {
                    SbvFree(live);
                    SbvFree(avail);
                    return 0;
                }
                SbvFreeList(avail);
            }
            continue;
        }
        if (t->opcode != 0x519) {
            for (Tuple *src = t->src; src; src = src->next) {
                if (KindOf(src) == 1 && src->reg == sym) {
                    if (!avail->head) {
                        SbvCopy(avail, all);
                        SbvMinus(avail, live);
                        ColMakeSplitPointOne(t->prev, sym->bit);
                        block->flags |= SplitChanged;
                        if (!pass) {
                            SbvFree(live);
                            SbvFree(avail);
                            return 0;
                        }
                    } else {
                        SbvCopy(bv, avail);
                    }
                }
            }
        }
        for (Tuple *src = t->src; src; src = src->next) {
            if (KindOf(src) != 1)
                continue;
            if (RegOf(src)->kind == 2) {
                if (RegOf(src)->assigned && (src->operandFlags & LastUse) && !(src->operandFlags & 0x200))
                    SbvClrBit(live, RegOf(src)->assigned->bit);
            } else if (RegOf(src)->kind == 1) {
                if (src->sym->kind == 3) {
                    if ((src->operandFlags & LastUse) && !(src->operandFlags & 0x200))
                        SbvClrBit(live, RegOf(src)->root->bit);
                } else {
                    SbvClrBit(avail, RegOf(src)->root->bit);
                }
            }
        }
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (KindOf(dst) == 1) {
                if (RegOf(dst)->kind == 2) {
                    if (RegOf(dst)->assigned) {
                        SbvClrBit(avail, RegOf(dst)->assigned->bit);
                        SbvSetBit(live, RegOf(dst)->assigned->bit);
                    }
                } else if (RegOf(dst)->kind == 1) {
                    SbvClrBit(avail, RegOf(dst)->root->bit);
                    if (dst->sym->kind == 3)
                        SbvSetBit(live, RegOf(dst)->root->bit);
                }
            } else if (dst->kind == 0xa) {
                SbvMinus(avail, dst->clobbers);
            }
        }
        if (StopsAtDefinition(t, sym, live, avail, pass, all))
            break;
    }
    SbvFree(live);
    SbvFree(avail);
    // The separate return of 0 keeps result in memory, as in the original.
    if (!result)
        return 0;
    return result;
}
