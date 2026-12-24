// Whether a tuple dominates an indirection, with nothing in between that may change the memory it reads.
struct tagBV;
class Tuple;
struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;            // 0x20
    char field_24[0x9c - 0x24];
    tagBV *dominators;      // 0x9c
    char field_a0[0xb8 - 0xa0];
    unsigned long number;   // 0xb8
};
class Tuple {
public:
    int field_0;
    Tuple *next;            // 0x04
    int opcode;
    unsigned char kind;     // 0x0c
    char field_d[0x2c - 0xd];
    tagBLOCK *block;        // 0x2c
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34
};
enum { KindReg = 1, KindSym = 2, KindIndir = 6, KindCall = 0xe };

unsigned char FbvTestBit(tagBV *, unsigned long);
int MscIsTupCopy(Tuple *, int);
int ItfPartialInterf(Tuple *, Tuple *);

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// A copy of a register to memory; the kind of what it writes.
static __forceinline int IsStore(Tuple *t, unsigned char &kind)
{
    return MscIsTupCopy(t, 0) && t->src->kind == KindReg && ((kind = t->dst->kind) == KindIndir || kind == KindSym);
}
// The barrier keeps this test at the end of the first one: without it c2 sends a kind it knows already past it.
static __forceinline int IsIndir(unsigned char kind)
{
    _ReadWriteBarrier();
    return kind == KindIndir;
}

// @ 0x10073580 forced 0,1,21,2,3,4,5,6,7,8,9,11,16,17,10,12,13,14,18,20,15,19; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1
int PpSsaTupDominatesIndir(Tuple *t, Tuple *use, unsigned long, Tuple *indir)
{
    if (t->block != use->block)
        return FbvTestBit(use->block->dominators, t->block->number);
    Tuple *last = t->block->last;
    unsigned char kind;
    for (unsigned i = 0; i < 100; ++i) {
        if (t == use)
            return 1;
        if (t == last)
            return 0;
        if (i && (IsStore(t, kind) && IsIndir(kind) || t->kind == KindCall))
            for (Tuple *dst = t->dst; dst; dst = dst->next)
                if (ItfPartialInterf(dst, indir))
                    return 0;
        t = t->next;
    }
    return 0;
}
