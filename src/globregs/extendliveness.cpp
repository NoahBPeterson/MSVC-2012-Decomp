// Extending liveness across blocks in the global-register pass.

enum tagMEMPOOL { tagMEMPOOL_9 = 9 };
struct tagBV;
struct tagSBV;
struct tagBLOCK;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall DoExtendLivenessAux(tagBV *bv, tagBLOCK *a, tagBLOCK *b, tagBV *tmp);
int __fastcall CanExtendLivenessAux(unsigned long bit, tagBLOCK *a, tagBLOCK *b, tagBV *tmp);
void __fastcall SbvFree(tagBV *bv);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned long bit);

extern const unsigned __int64 BIT_masks[];

struct tagBV {
    tagSBV *head;
    signed char pool;
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *from;
};

struct tagBLOCK {
    tagBLOCK *prev;
    tagBLOCK *next;
    tagARC *incoming;
    char field_c[0x28];
    tagBV *kill;
    char field_38[0x10];
    tagBV *liveIn;
    tagBV *liveOut;
    char field_50[8];
    tagBV *field_58;
    char field_5c[0x5c];
    unsigned long number;
};

// Each predecessor is visited at most once, even when the graph has a back edge.
static __forceinline void MarkVisited(tagBV *visited, unsigned long number)
{
    tagSBV *node = SbvGetOrAddNode(visited, number);
    node->bits |= BIT_masks[number & 63];
}

// @ 0x1016bee0 exact
void DoExtendLiveness(tagBV *bv, tagBLOCK *a, tagBLOCK *b)
{
    tagBV *tmp = BvAllocPbv(tagMEMPOOL_9);
    tmp->pool = 9;
    DoExtendLivenessAux(bv, a, b, tmp);
    SbvFree(tmp);
}

// @ 0x1016ba50 exact
int CanExtendLiveness(unsigned long bit, tagBLOCK *a, tagBLOCK *b)
{
    tagBV *tmp = BvAllocPbv(tagMEMPOOL_9);
    tmp->pool = 9;
    unsigned long result = CanExtendLivenessAux(bit, a, b, tmp);
    SbvFree(tmp);
    return result;
}

// @ 0x100d1930 forced 0,1,2,6,7,8,9,10,11,13,14,12,3,4,5; frame align on
int __fastcall CanExtendLivenessAux(unsigned long bit, tagBLOCK *a, tagBLOCK *b, tagBV *tmp)
{
    tagARC *p = a->incoming;
    while (p) {
        tagBLOCK *q = p->from;
        if (q == b) {
            tagBV *own = b->field_58;
            if (own && SbvTestBit(own, bit))
                return 0;
        } else {
            unsigned long number = q->number;
            if (!SbvTestBit(tmp, number)) {
                if (SbvTestBit(q->kill, bit))
                    return 0;
                MarkVisited(tmp, number);
                if (!CanExtendLivenessAux(bit, q, b, tmp))
                    return 0;
            }
        }
        p = p->nextIn;
    }
    return 1;
}

// @ 0x1016bf20 forced 0,5,1,2,3,4,6; frame align on
void DoExtendLivenessAux(tagBV *bv, tagBLOCK *a, tagBLOCK *b, tagBV *tmp)
{
    tagARC *p = a->incoming;
    while (p) {
        tagBLOCK *q = p->from;
        if (q != b) {
            if (!SbvTestBit(tmp, q->number)) {
                SbvOr(q->liveIn, bv);
                SbvOr(q->liveOut, bv);
                unsigned long number = q->number;
                MarkVisited(tmp, number);
                DoExtendLivenessAux(bv, q, b, tmp);
            }
        }
        p = p->nextIn;
    }
}
