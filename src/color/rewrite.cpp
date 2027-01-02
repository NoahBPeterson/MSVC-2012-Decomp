// build: ltcg /Ob1 /Zc:wchar_t-
// Rewriting pseudo-registers and split global registers.
#include "loop.h"
#include "func.h"
#include "block.h"
#include "bitvector.h"
#include "context.h"
#include "symbol.h"
#include "tuple.h"
enum tagMEMPOOL { MEMPOOL_9 = 9 };
struct RegInfo { unsigned long bit; };
struct tagGLOBLIST { tagGLOBLIST *next; tagSYM *sym; };
struct tagCOBLOCKLIST { tagCOBLOCKLIST *next, *prev; tagBLOCK *block; };
// The thread's state starts at offset 8 of its block. The standalone link shows offsets in the block, so the block is
// laid out here as in the original. The offsets below count from the start of the block.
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

// The size of the tuple's type, in bytes (the file's former member Tuple::Size).
static __forceinline unsigned short TupleSize(Tuple *t)
{
    return t->type.bits & 0xfff;
}

// Read through a pointer to the state (docs/codegen.md, Thread-local state).
static __forceinline int FavorSpeed()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->favorSpeed;
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tlsContext.line = t->line;
    if (t->line)
        tlsContext.sourceLine = t->line + func->baseLine_u;
}

// @ 0x101baf40 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,34,35,36,37,29,30,31,32,33,41,42,38,39,40; reg _sym$1 eax
void __fastcall RewriteAsReal(tagFUNC *func)
{
    for (tagBLOCK *b = *func->blocks_block; b; b = b->next) {
        Tuple *next;
        for (Tuple *t = b->first; t != b->last; t = next) {
            next = t->next;
            if (t->flags & 1) {
                if (t->opcode_u32 == 0x519) {
                    tagSYM *sym = t->dst->sym;
                    tagLOOP *loop = b->loop;
                    if (loop && (RegInfo *)sym->id_38 && !SbvTestBit(loop->field_38, ((RegInfo *)sym->id_38)->bit) &&
                        (FavorSpeed() || (loop->exits && !loop->exits->next)) &&
                        !(t->dst->flags2 & 0x2000) && HoistOutOfLoop(loop, t, t->dst->sym, func)) {
                        Tuple::Remove(t, 0);
                        continue;
                    }
                }
                for (int pass = 0; pass < 2; ++pass) {
                    for (Tuple *p = pass == 0 ? t->dst : t->src; p; p = p->next) {
                        if (p->kind == 1 && p->reg->kind == 2) {
                            int size = (unsigned short)p->type.bits & 0xfff;
                            p->reg = RegGetSubReg(p->reg->real, size * 8, 0);
                        }
                    }
                }
                // No load or store of a globreg may be left.
                if (t->opcode_u32 == 0x518) {
                    SetLine(func, t);
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x78);
                }
                if (t->opcode_u32 == 0x519) {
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
    tlsContext.line = LineOf(t);
    if (LineOf(t))
        tlsContext.sourceLine = LineOf(t) + func->baseLine_u;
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
                    if (TupleSize(CmdInsertEnter(src->sym, piece, t)) == 1)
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
        list->next = tlsContext.freeBlockLists;
        tlsContext.freeBlockLists = list;
        list = next;
    }
}
