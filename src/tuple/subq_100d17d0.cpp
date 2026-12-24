// As in AppendSrcSymSet, reuse an existing node and mark both active bit vectors on insertion.
// The destination path calls Tuple::operator new instead of taking a node from the free list.
enum tagMEMPOOL { MP_HEAP = 0 };

struct tagBV;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
    static void *operator new(unsigned, tagMEMPOOL);
    static __forceinline Tuple *MakeSymSet(unsigned index);
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                                // 04
    unsigned long opcode;                       // 08
    unsigned char kind, flags, field_e, condition;
    TupleType type;                             // 10
    unsigned field_14;
    Tuple *prev;                                // 18
    unsigned operandFlags;                      // 1c
    unsigned short line, field_22;
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *AppendDstSymSet(Tuple *t, unsigned index);
};
class SymSetTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned index;                             // 24
    SymSetTuple() : Tuple(0xb) {}
};
class OpTuple : public Tuple {
public:
    unsigned field_24, field_28, field_2c;
    Tuple *src, *dst;                           // 30, 34
};

// One 64-bit chunk of a sparse bit vector.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};

struct ThreadState {
    char field_0[0xebf8];
    tagBV *symSets;                             // ebf8
    char field_ebfc[4];
    tagBV *activeSymSets;                       // ec00
};
extern __declspec(thread) ThreadState tls_0;

extern const unsigned __int64 BIT_masks[];
extern TupleType g_103f3874;

tagSBV *SbvAlloc(tagBV *);

// The original loads each bit vector again after testing it: a read behind an assertion gives that.
static __forceinline tagBV *Vector(tagBV *&vector)
{
    __assume(&vector != 0);
    return vector;
}

static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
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

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

__forceinline Tuple *Tuple::MakeSymSet(unsigned index)
{
    SymSetTuple *t = new(MP_HEAP) SymSetTuple;
    t->opcode = 0x50c;
    t->type = g_103f3874;
    t->index = index;
    if (tls_0.activeSymSets)
        SetBit(Vector(tls_0.activeSymSets), index);
    if (tls_0.symSets)
        SetBit(Vector(tls_0.symSets), index);
    return t;
}

// @ 0x100d17d0 forced 0,4,1,2,3,5,6,8,9,12,10,11,14,16,17,18,21,19,20,23,25,26,27,29,28,13,15,22,24,7; reg _dst$1 esi; frame align pad
Tuple *Tuple::AppendDstSymSet(Tuple *t, unsigned index)
{
    Tuple *last = 0;
    Tuple *dst;
    for (dst = ((OpTuple *)t)->dst; dst; dst = dst->next) {
        if (dst->kind == 0xb && ((SymSetTuple *)dst)->index == index)
            return dst;
        last = dst;
    }
    dst = MakeSymSet(index);
    dst->operandFlags |= 0x40;
    if (last)
        last->next = dst;
    else
        ((OpTuple *)t)->dst = dst;
    return dst;
}
