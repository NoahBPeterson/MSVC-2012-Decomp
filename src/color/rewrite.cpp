// build: ltcg /Ob1 /Zc:wchar_t-
// Rewriting pseudo-registers and split global registers.
enum tagMEMPOOL { MEMPOOL_9 = 9 };
struct tagBV { void *head; unsigned char pool; };
struct RegInfo { unsigned long bit; };
struct tagSYM {
    int field_0;
    tagSYM *variable;                    // 0x04
    unsigned char kind, flags;           // 0x08, 0x09  flag 2: the globreg is split
    char pad_a[0xa];
    tagSYM *real;                        // 0x14
    tagSYM *original;                    // 0x18  of a globreg made by a split: the one it was split from
    int field_1c;
    unsigned long number;                // 0x20
    tagBV *splits;                       // 0x24  of a split globreg: the numbers of its pieces
    char pad_28[0x10];
    RegInfo *reg;                        // 0x38
    char pad_3c[0xc];
    int field_48;                        // 0x48
};
struct tagGLOBLIST { tagGLOBLIST *next; tagSYM *sym; };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_e[2];
    unsigned type;
    int field_14;                        // 0x14
    Tuple *prev;
    unsigned flags2;
    unsigned short line, field_22;       // 0x20, 0x22
    tagSYM *sym, *reg;
    tagGLOBLIST *splits;                 // 0x2c  of a split point (kind 0x1b): the globregs to split
    Tuple *src, *dst;
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
    __forceinline unsigned short Size() const { return type & 0xfff; }
};
struct LoopExit { void *block; LoopExit *next; };
struct tagLOOP {
    char pad[0x24];
    LoopExit *exits;
    char pad_28[0x10];
    tagBV *bv38;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *first, *last;
    char pad_24[0x24];
    tagBV *liveIn, *liveOut, *live;      // 0x48, 0x4c, 0x50
    char pad_54[0x58];
    tagLOOP *loop;                       // 0xac
};
struct tagCOBLOCKLIST { tagCOBLOCKLIST *next, *prev; tagBLOCK *block; };
struct tagFUNC {
    char pad[8];
    tagBLOCK **blocks;
    char pad_c[0x3c];
    unsigned baseLine;                   // 0x48
};
// The thread's state starts at offset 8 of its block. The standalone link shows offsets in the block, so the block is
// laid out here as in the original. The offsets below count from the start of the block.
struct RewriteState {
    char pad_8[0xca00];
    tagCOBLOCKLIST *freeBlocks;          // 0xca08
    char pad_ca0c[0x12a4];
    unsigned absoluteLine;               // 0xdcb0
    char pad_dcb4[8];
    unsigned line;                       // 0xdcbc
    char pad_dcc0[0x48];
    int favorSpeed;                      // 0xdd08
};
struct ThreadBlock {
    int field_0[2];
    RewriteState state;
};
__declspec(thread) ThreadBlock tls_0;
#define tls tls_0.state
__declspec(noreturn) void assert(const unsigned short *, int);
unsigned char SbvTestBit(tagBV *, unsigned long);
int HoistOutOfLoop(tagLOOP *, Tuple *, tagSYM *, tagFUNC *);
tagSYM *RegGetSubReg(tagSYM *, int, int);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFree(tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned long SbvFirstBitCommon(tagBV *, tagBV *);
void FreeGlobList(tagGLOBLIST *);
tagSYM *ColGetGlobreg(unsigned long);
tagSYM *GrgNewGlobreg(tagSYM *);
Tuple *GrgGetOpeqSrc(Tuple *, unsigned char);
Tuple *GrgChangeRegToImmed(Tuple *, Tuple *, tagSYM *);
void GrgAirlockEnterloads(tagFUNC *, tagBLOCK *, int);
void GrgUpdateLoopRefs(tagLOOP *, tagSYM *);
Tuple *CmdInsertEnter(tagSYM *, tagSYM *, Tuple *);

// The linked Remove discards its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// Read through a pointer to the state (docs/codegen.md, Thread-local state).
static __forceinline int FavorSpeed()
{
    RewriteState *state = &tls;
    __assume(state != 0);
    return state->favorSpeed;
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls.line = t->line;
    if (t->line)
        tls.absoluteLine = t->line + func->baseLine;
}

// @ 0x101baf40 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,34,35,36,37,29,30,31,32,33,41,42,38,39,40; reg _sym$1 eax
void __fastcall RewriteAsReal(tagFUNC *func)
{
    for (tagBLOCK *b = *func->blocks; b; b = b->next) {
        Tuple *next;
        for (Tuple *t = b->first; t != b->last; t = next) {
            next = t->next;
            if (t->flags & 1) {
                if (t->opcode == 0x519) {
                    tagSYM *sym = t->dst->sym;
                    tagLOOP *loop = b->loop;
                    if (loop && sym->reg && !SbvTestBit(loop->bv38, sym->reg->bit) &&
                        (FavorSpeed() || (loop->exits && !loop->exits->next)) &&
                        !(t->dst->flags2 & 0x2000) && HoistOutOfLoop(loop, t, t->dst->sym, func)) {
                        Tuple::Remove(t, 0);
                        continue;
                    }
                }
                for (int pass = 0; pass < 2; ++pass) {
                    for (Tuple *p = pass == 0 ? t->dst : t->src; p; p = p->next) {
                        if (p->kind == 1 && p->reg->kind == 2) {
                            int size = (unsigned short)p->type & 0xfff;
                            p->reg = RegGetSubReg(p->reg->real, size * 8, 0);
                        }
                    }
                }
                // No load or store of a globreg may be left.
                if (t->opcode == 0x518) {
                    SetLine(func, t);
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x78);
                }
                if (t->opcode == 0x519) {
                    SetLine(func, t);
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x80);
                }
            } else if (t->kind == 0x1b) {
                Tuple::Remove(t, 0);
            }
        }
    }
}

static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = 9;
    return bv;
}

// A new piece of a split globreg, for the reference `opr` and what follows it.
static __forceinline tagSYM *NewPiece(tagSYM *reg, Tuple *opr, tagBLOCK *block)
{
    tagSYM *piece = GrgNewGlobreg(opr->sym);
    piece->field_48 = reg->field_48;
    piece->original = reg;
    SbvSetBit(reg->splits, piece->number);
    SbvSetBit(block->live, piece->number);
    return piece;
}

// The line number read through an accessor with an assert, as in spill_pseudo.cpp. The original reads the line twice here
// and in RewriteAsReal; only here is the second read copied to another register before the base line is added.
static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t->flags & 1);
    return t->line;
}

static __forceinline void SetLineChecked(tagFUNC *func, Tuple *t)
{
    tls.line = LineOf(t);
    if (LineOf(t))
        tls.absoluteLine = LineOf(t) + func->baseLine;
}

// The flags are read into a local: they are a value of their own until the registers are chosen, which keeps `block` from
// being held in eax around the instruction loop. The original loads it at the loop's test only.
static __forceinline bool IsInstr(Tuple *t)
{
    unsigned char flags = t->flags;
    return (flags & 1) != 0;
}

// Gives every reference of a split globreg the piece that is live there, and makes the pieces. `available` has the
// numbers of all the pieces that may be live into a block.
// @ 0x101bb100 forced counts entry=0 fill; speed off
void __fastcall RewriteSplitGlobregs(tagFUNC *func, tagCOBLOCKLIST *list, tagBV *available)
{
    tagBV *live = NewSet();
    tagBV *unused = NewSet();
    tagCOBLOCKLIST *next = 0;
    for (tagCOBLOCKLIST *p = list; p; p = next) {
        next = p->next;
        tagBLOCK *block = p->block;
        GrgAirlockEnterloads(func, block, 1);
        SbvCopy(live, available);
        SbvAnd(live, block->liveIn);
        for (Tuple *t = block->first; t != block->last; t = t->next) {
            if (!IsInstr(t)) {
                if (t->kind != 0x1b)
                    continue;
                for (tagGLOBLIST *g = t->splits; g; g = g->next) {
                    SbvMinus(live, g->sym->splits);
                    if (block->loop)
                        GrgUpdateLoopRefs(block->loop, g->sym->variable);
                }
                FreeGlobList(t->splits);
                t = t->prev;
                Tuple::Remove(t->next, 0);
                continue;
            }
            SetLineChecked(func, t);
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind != 1)
                    continue;
                tagSYM *reg = src->reg;
                if (reg->kind != 2 || !(reg->flags & 2))
                    continue;
                unsigned long bit = SbvFirstBitCommon(reg->splits, live);
                if (bit == ~0UL) {
                    tagSYM *piece;
                    if (src->flags2 & 0x10000) {
                        piece = ColGetGlobreg(SbvFirstBitCommon(reg->splits, block->liveOut));
                        SbvSetBit(live, piece->number);
                    } else {
                        if ((src->flags2 & 0x4000) && !(src->flags2 & 15)) {
                            if (src->sym->kind != 0xd) {
                                if (src->flags2 & 0x20000) {
                                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x1ac);
                                }
                                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x252);
                            }
                            src = GrgChangeRegToImmed(t, src, src->sym);
                            continue;
                        }
                        piece = NewPiece(reg, src, block);
                        if (!(src->flags2 & 0x4000))
                            SbvSetBit(live, piece->number);
                    }
                    src->reg = piece;
                    if (CmdInsertEnter(src->sym, piece, t)->Size() == 1)
                        piece->flags |= 0x80;
                } else {
                    src->reg = ColGetGlobreg(bit);
                    if (src->flags2 & 0x4000)
                        SbvClrBit(live, bit);
                }
            }
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (dst->kind != 1)
                    continue;
                tagSYM *reg = dst->reg;
                if (reg->kind != 2 || !(reg->flags & 2))
                    continue;
                SbvMinus(live, reg->splits);
                tagSYM *piece;
                if (dst->flags2 & 15)
                    piece = GrgGetOpeqSrc(t, dst->flags2 & 15)->reg;
                else if (dst->flags2 & 0x10000)
                    piece = ColGetGlobreg(SbvFirstBitCommon(reg->splits, block->liveOut));
                else
                    piece = NewPiece(reg, dst, block);
                dst->reg = piece;
                SbvSetBit(live, piece->number);
            }
        }
    }
    SbvFree(unused);
    SbvFree(live);
    while (list) {
        tagCOBLOCKLIST *next = list->next;
        list->next = tls.freeBlocks;
        tls.freeBlocks = list;
        list = next;
    }
}
