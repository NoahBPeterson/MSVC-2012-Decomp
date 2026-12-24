// build: ltcg
// Redirects an arc to a new block: rewrites the branch that reaches the old
// destination (or breaks the fall-through and inserts a jump).
struct tagFUNC;

class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
    char pad_0e[0x0a];
    Tuple *prev;            // 0x18
    static Tuple *__fastcall FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *__fastcall FindPrevInstrBB(Tuple *t);
    static void __fastcall ReplaceBranchTarget(Tuple *branch, Tuple *label, int flag);
};

struct tagARC {
    char pad_00[8];
    struct tagBLOCK *source;        // 0x08
    struct tagBLOCK *destination;   // 0x0c
};

struct tagGRAPHNODE {
    tagARC *succs;
};

struct tagBLOCK {
    tagGRAPHNODE n;         // 0x00
    char pad_04[0x14];
    int flags;              // 0x18
    Tuple *marker;          // 0x1c
    Tuple *last;            // 0x20
};

struct tagSYMBOL;

Tuple *__fastcall FgIsTransferTarget(Tuple *t, Tuple *lbl);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *sym, tagBLOCK *b);
tagBLOCK *__fastcall FgBreakFallThrough(tagBLOCK *, tagBLOCK *, Tuple *, tagFUNC *);
void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);

// Kept a call: PtInlRedirect relies on edx surviving it.
__declspec(noinline) Tuple *Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & 1)
            return t;
        if (t->kind == 0x1b)
            break;
    }
    return 0;
}

// The local keeps the original's `and`; a plain test of the mask is a `test`.
static __forceinline int IsBranchKind(Tuple *t)
{
    int mask = (1 << t->kind) & 0xa0000;
    if (!mask) return 0;
    return mask;
}
// @ 0x10044c30 forced 0,1,2,3,11,12,13,14,15,4,5/6,7,8,9,10; reg t233 eax; reg t232 eax
void __fastcall PtInlRedirect(tagFUNC *f, tagARC *e, tagBLOCK *nb)
{
    Tuple *t = Tuple::FindNextBB(e->destination->marker, 0x1a);
    if (t) {
        Tuple *last = e->source->last;
        Tuple *p = Tuple::FindPrevInstrBB(last);
        Tuple *br = 0;
        if (p && IsBranchKind(p))
            br = FgIsTransferTarget(p, t);
        if (!br) {
            if (e->source->n.succs == (tagARC *)&nb->n) {
                FgChangeSink(e, nb, f);
                return;
            }
            tagBLOCK *ft = FgBreakFallThrough(e->source, e->destination, last->prev, f);
            if (e->source->flags & 1)
                ft->flags |= 1;
            if (e->source->flags & 2)
                ft->flags |= 2;
            br = FgIsTransferTarget(Tuple::FindPrevInstrBB(ft->last), t);
        }
        Tuple *label = Tuple::FindNextBB(nb->marker, 0x1a);
        if (!label)
            label = FgMakeLabelInBlock(newlabel(), nb);
        Tuple::ReplaceBranchTarget(br, label, 1);
    }
    FgChangeSink(e, nb, f);
}
