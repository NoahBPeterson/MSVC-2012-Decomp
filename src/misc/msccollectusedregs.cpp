// Collects into a new sparse bit vector every register an instruction of the function writes.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
enum tagMEMPOOL { MP_5 = 5 };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    unsigned char pool;
};
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvOr(tagBV *, tagBV *);
struct tagREGINFO { char field_0[0x20]; unsigned long number; };
struct Reg { char field_0[0xc]; tagREGINFO *info; };
struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct tagFUNC { tagSYM *sym; int field_4; tagBLOCK **graph; };
static __forceinline tagSBV *GetOrAdd(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}
// @ 0x1016d5f0 forced 0,19,20,21,1,2,5,6,7,10,13,14,11,15,17,18,12,8,9,3,4~,16,22; frame align pad; reg t306 ecx
tagBV *MscCollectUsedRegs(tagFUNC *func, int *)
{
    tagBV *used = BvAllocPbv(MP_5);
    used->pool = 5;
    for (Tuple *t = (*func->graph)->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0xe && t->src->kind == 4 && t->src->sym == func->sym)
            continue;
        for (Tuple *d = t->dst; d; d = d->next) {
            switch (d->kind) {
            case 1:
                {
                    unsigned long bit = ((Reg *)d->reg)->info->number;
                    GetOrAdd(used, bit)->bits |= BIT_masks[bit & 63];
                }
                break;
            case 10:
                SbvOr(used, (tagBV *)d->sym);
                break;
            }
        }
    }
    return used;
}
