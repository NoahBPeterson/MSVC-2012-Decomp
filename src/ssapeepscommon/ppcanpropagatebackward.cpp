// Whether a tuple can be moved back to an earlier one without crossing a use or definition on any path.
struct tagSYM;
struct tagBLOCK;
union tagYMMVALTYPE { unsigned words[8]; };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    unsigned short Size() const { return bits & 0xfff; }
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;
    unsigned field_14;
    Tuple *def;
    unsigned field_1c;
    int field_20;
    int field_24;
    union {
        tagSYM *reg;
        __int64 value;
        struct { int field_28; tagBLOCK *blk; };
        struct { int low; int high; };
    };
    Tuple *src;
    Tuple *dst;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9[0x17];
    unsigned number;
};
struct tagEDGE {
    tagEDGE *next;
    int field_4;
    int field_8;
    tagBLOCK *block;
};
struct tagBLOCK {
    int field_0;
    tagBLOCK *next;
    int field_8;
    tagEDGE *preds;
    int field_10;
    int field_14;
    unsigned flags;
    Tuple *first;
    Tuple *last;
};
Tuple *ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
int PpCanPropagateBackwardStep(Tuple *, tagBLOCK *, Tuple *(*)(Tuple *, Tuple *, Tuple *));
// @ 0x10185b60 forced 0,1,14/2,4,5,6,7,8,9,10,11,12,13,3
int PpCanPropagateBackward(Tuple *t, Tuple *to, Tuple *from, Tuple *start, Tuple *(*check)(Tuple *, Tuple *, Tuple *))
{
    tagBLOCK *block = to->blk;
    if (from->blk == block)
        return !ItfUseOrDefInRange(start, to->def, t);
    if (ItfUseOrDefInRange(start, from->blk->last, t))
        return 0;
    if (ItfUseOrDefInRange(block->first, to->def, t))
        return 0;
    for (tagBLOCK *b = block->next; b; b = b->next)
        b->flags &= ~0x100000;
    to->blk->flags |= 0x100000;
    for (tagEDGE *e = from->blk->preds; e; e = e->next)
        if (!(e->block->flags & 0x100000) && !PpCanPropagateBackwardStep(t, e->block, ItfUseOrDefInRange))
            return 0;
    return 1;
}
