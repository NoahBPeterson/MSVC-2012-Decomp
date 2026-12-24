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

// A copy of a register to memory.
static __forceinline int IsStore(Tuple *t)
{
    return MscIsTupCopy(t, 0) && t->src->kind == KindReg && (t->dst->kind == KindIndir || t->dst->kind == KindSym);
}

// @ 0x10073580 open 98% layout: one byte is left with `layout 0,1,21,2,3,4,5,6,7,8,9,11,16,17,10,12,13,14,18,20,15,19; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1`: the first `cmp al, 6 / je` goes to the second test of the same value, ours past it. About 60 spellings of the two tests (accessors, flags, switches, inverted ifs) and guessed profiles go past it too; with an asserted read for the second test the jump is the original's, but that test then reads memory (`cmp byte ptr [ecx + 0xc], 6`)
int PpSsaTupDominatesIndir(Tuple *t, Tuple *use, unsigned long, Tuple *indir)
{
    if (t->block != use->block)
        return FbvTestBit(use->block->dominators, t->block->number);
    Tuple *last = t->block->last;
    for (unsigned i = 0; i < 100; ++i) {
        if (t == use)
            return 1;
        if (t == last)
            return 0;
        if (i && (IsStore(t) && t->dst->kind == KindIndir || t->kind == KindCall))
            for (Tuple *dst = t->dst; dst; dst = dst->next)
                if (ItfPartialInterf(dst, indir))
                    return 0;
        t = t->next;
    }
    return 0;
}
