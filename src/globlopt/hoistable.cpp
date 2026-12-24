// Marking the conversions in a loop that can be hoisted out of it (globlopt.obj).
class Tuple;

enum tagMEMPOOL { MEMPOOL_LOPT = 9 };

struct tagBV {
    void *first;
    unsigned char pool;                     // 0x04
};

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    void *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};

struct tagHASHENTRY {                       // the expression a symbol stands for
    char pad_0[0xc];
    Tuple *src;                             // 0x0c
};

struct tagSYM {
    char pad_0[0x1c];
    tagHASHENTRY *expression;               // 0x1c
    unsigned long bit;                      // 0x20  its number in the loop's bit vectors
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // 0x04
    unsigned long opcode;                   // 0x08
    unsigned char kind;                     // 0x0c  1, 2: a symbol, 7: a constant, 0x19: the first of a chain
    unsigned char flags;                    // 0x0d  4: a conversion that can be hoisted
    char pad_e[2];
    TupleType type;                         // 0x10
    char pad_14[4];
    Tuple *prev;                            // 0x18
    char pad_1c[8];
    tagSYM *sym;                            // 0x24
    __int64 value;                          // 0x28
    Tuple *src;                             // 0x30
    Tuple *dst;                             // 0x34
};

struct tagBLOCK;

struct BlockList {
    char pad_0[4];
    BlockList *next;                        // 0x04
    tagBLOCK *block;                        // 0x08
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[4];
    BlockList *preds;                       // 0x08
    char pad_c[0x10];
    Tuple *first;                           // 0x1c
    Tuple *last;                            // 0x20
    char pad_24[0x34];
    tagBV *converted;                       // 0x58  the symbols whose conversion is available at the block's end
};

struct tagLOOP {
    char pad_0[0x10];
    tagBLOCK *preheader;                    // 0x10
    tagBLOCK *first;                        // 0x14
    tagBLOCK *last;                         // 0x18
};

extern __declspec(thread) tagBV *tls_dda4;
extern __declspec(thread) Tuple *tls_ddf0;  // the end of the scratch chain that LoptGenExpression writes to

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvFree(tagBV *bv);
void SbvSetBit(tagBV *bv, unsigned long bit);
void SbvCopy(tagBV *dst, tagBV *src);
void SbvAnd(tagBV *dst, tagBV *src);
void SbvOr(tagBV *dst, tagBV *src);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
tagBV *SbvCreateFrom(tagBV *bv);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *SymKeyToSym(unsigned long key);
unsigned char LoptIsHoistableConvertCandidate(Tuple *t);
void LoptScratchClear();
void LoptCalcClear();
void LoptScratchPartialClear(Tuple *t);
Tuple *LoptGenExpression(TupleType type, Tuple *t, Tuple *where, unsigned char outside);
Tuple *LoptCalcBinary(Tuple *a, Tuple *b, unsigned long opcode);

static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv(MEMPOOL_LOPT);
    bv->pool = MEMPOOL_LOPT;
    return bv;
}

// @ 0x101935a0 open 92% layout: block order, the padding, and the register of `wanted`
unsigned char LoptMarkHoistableConverts(tagLOOP *loop)
{
    tagSBVNEXTPOS outer, pos;
    if (!tls_dda4->first)
        return 0;

    // The symbols that a candidate in the loop defines.
    tagBV *marks = NewSet();
    for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next)
        for (Tuple *t = block->first->next; t != block->last; t = t->next)
            if (LoptIsHoistableConvertCandidate(t))
                SbvSetBit(marks, t->dst->sym->bit);
    if (!marks->first) {
        SbvFree(marks);
        return 0;
    }

    loop->preheader->converted = NewSet();
    for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
        if (!block->converted) {
            block->converted = NewSet();
            for (BlockList *pred = block->preds; pred; pred = pred->next) {
                tagBLOCK *from = pred->block;
                if (!from->converted)
                    from->converted = SbvCreateFrom(marks);
            }
        }
    }

    // Before the loop, those are available whose expression is made of plain moves and conversions.
    tagBV *before = loop->preheader->converted;
    for (unsigned long bit = SbvNextEx(marks, &pos); bit != ~0UL; bit = SbvNextEx(0, &pos)) {
        LoptScratchClear();
        Tuple *src = SymKeyToSym(bit)->expression->src;
        LoptGenExpression(src->type, src, tls_ddf0, 0);
        bool ok = true;
        for (Tuple *t = tls_ddf0->prev; ok && t->kind != 0x19; t = t->prev) {
            switch (t->opcode) {
            case 0x510: case 0x52e:
                break;
            default:
                ok = false;
            }
        }
        if (ok)
            SbvSetBit(before, bit);
    }

    for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
        BlockList *pred = block->preds;
        tagBV *set = block->converted;
        if (pred) {
            SbvCopy(set, pred->block->converted);
            for (pred = pred->next; pred; pred = pred->next)
                SbvAnd(set, pred->block->converted);
        }
        for (Tuple *t = block->first->next; t != block->last; t = t->next)
            if (LoptIsHoistableConvertCandidate(t))
                SbvSetBit(set, t->dst->sym->bit);
    }

    // At the loop's end, those are available too that differ from an available one by something harmless.
    tagBV *after = loop->last->converted;
    tagBV *more = NewSet();
    for (unsigned long bit = SbvNextEx(after, &outer); bit != ~0UL; bit = SbvNextEx(0, &outer)) {
        LoptScratchClear();
        Tuple *src = SymKeyToSym(bit)->expression->src;
        Tuple *have = LoptGenExpression(src->type, src, tls_ddf0, 0);
        Tuple *end = tls_ddf0->prev;
        for (unsigned long other = SbvNextEx(marks, &pos); other != ~0UL; other = SbvNextEx(0, &pos)) {
            if (bit == other || SbvTestBit(after, other) || SbvTestBit(more, other))
                continue;
            Tuple *wanted = SymKeyToSym(other)->expression->src;
            if (!have->type.IsCompatibleWith(wanted->type))
                continue;
            bool ok = true;
            for (Tuple *t = LoptCalcBinary(LoptGenExpression(wanted->type, wanted, tls_ddf0, 0), have, 0x52d);
                 ok && t->kind != 0x19; t = t->prev) {
                switch (t->opcode) {
                case 0x510: case 0x52c: case 0x52e:
                    for (Tuple *operand = t->src; operand; operand = operand->next) {
                        if (operand->kind == 7) {
                            if (operand->value < 0)
                                ok = false;
                        } else if (!((1 << operand->kind) & 6) || (operand->type.bits & 0x1f000) != 0x2000) {
                            ok = false;
                        }
                    }
                    break;
                default:
                    ok = false;
                }
            }
            if (ok)
                SbvSetBit(more, other);
            LoptScratchPartialClear(end);
        }
    }
    LoptCalcClear();
    LoptScratchClear();
    SbvOr(after, more);
    SbvFree(more);

    unsigned char changed = 0;
    for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (LoptIsHoistableConvertCandidate(t) && SbvTestBit(after, t->dst->sym->bit)) {
                t->flags |= 4;
                changed = 1;
            }
        }
    }

    SbvFree(marks);
    SbvFree(loop->preheader->converted);
    loop->preheader->converted = 0;
    for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
        SbvFree(block->converted);
        block->converted = 0;
    }
    return changed;
}
