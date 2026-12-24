// vect_vnf.obj: can a loop become a do-loop? The answer is 0, or a number that says why not. No public name.
#include "tuple.h"

enum { KIND_SYMBOL = 2, KIND_CBRANCH = 0x11 };
enum LUR_ANALYSIS_RESULT { LUR_UNKNOWN = 1 };

struct tagLUR;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                                  // 0x1c
    Tuple *end;                                     // 0x20
};
struct BlockEdge {
    char field_0[8];
    tagBLOCK *block;                                // 0x08
};
struct LoopEntry {
    char field_0[8];
    BlockEdge *edge;                                // 0x08
};
struct tagLOOP {
    char field_0[0xc];
    LoopEntry *preheader;                           // 0x0c
    LoopEntry *guard;                               // 0x10
    tagBLOCK *header;                               // 0x14
    tagBLOCK *latch;                                // 0x18
    int field_1c;                                   // 0x1c
    char field_20[0x20];
    tagLUR *lur;                                    // 0x40
    char field_44[8];
    unsigned char flags_4c;                         // 0x4c
};
struct tagLUR {
    char field_0[0x48];
    Tuple *iv;                                      // 0x48
};
struct SymInfo { char field_0[0x10]; int field_10; };
struct tagSYM { char field_0[0xc]; SymInfo *info; };

int LurCanonicalBottomTestedWithAnalysis(tagLOOP *, Tuple *, unsigned char, LUR_ANALYSIS_RESULT *);
Tuple *LurDeriveTestFromSsa(Tuple *);
int LurLinearTestWithAnalysis(tagLOOP *, Tuple *, __int64 *, LUR_ANALYSIS_RESULT *, Tuple **);
void LurObtainSecondaryIvs(tagLOOP *);
void LurSecondaryIvPositions(tagLOOP *);
int LurReductionsPresent(tagLOOP *);
int LurMultipleExits(tagLOOP *);
int LurAdmissibleTuple(tagLOOP *, Tuple *);
void VNF_MatchSrcs(Tuple *, tagSYM *, bool *, bool *, bool *);

static __forceinline bool HasCondition(Tuple *t)
{
    unsigned op = t->opcode;
    return t->field_3c || op == 0x54d ||
           op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

static __forceinline Tuple *GuardBranch(tagLOOP *loop) { return loop->guard->edge->block->end->prev; }

// @ 0x10087d90 open 95%
int __fastcall sub_10087d90(tagLOOP *loop, Tuple **limit, Tuple **culprit)
{
    LUR_ANALYSIS_RESULT result = LUR_UNKNOWN;
    *culprit = 0;
    if (!loop->preheader || !loop->preheader->edge)
        return 0x10;
    if (loop->guard && !loop->guard->edge)
        return 0x10;
    if (loop->flags_4c & 2) {
        Tuple *guard = ((BlockEdge *)loop->guard->edge)->block->end->prev;
        if (guard->kind != KIND_CBRANCH || !HasCondition(guard))
            return 8;
    }
    Tuple *branch = loop->latch->end->prev;
    if (!LurCanonicalBottomTestedWithAnalysis(loop, branch, 0, &result))
        return result;
    Tuple *test = LurDeriveTestFromSsa(branch);
    if (!test || branch->prev != test)
        return 6;
    __int64 step;
    if (!LurLinearTestWithAnalysis(loop, test, &step, &result, limit))
        return result;
    LurObtainSecondaryIvs(loop);
    LurSecondaryIvPositions(loop);
    LurReductionsPresent(loop);
    if (LurMultipleExits(loop))
        return 9;
    tagLUR *lur = loop->lur;
    tagBLOCK *header = loop->header;
    if (Tuple::FindBlock(lur->iv->ud_link) != header)
        return 0x17;
    for (Tuple *t = header->marker; t != loop->latch->end->next; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t->opcode == 0x54f) {
            *culprit = t;
            return 0x26;
        }
        if (!LurAdmissibleTuple(loop, t)) {
            bool bad = (t->flags & TUPLE_IS_INSTR) && t->kind != 0xe && t->kind != 0x1f && t->kind != 0x12;
            if (t->opcode == 0x514) {
                if ((1 << t->dst->type.BaseType()) & 0x1e)
                    bad &= (t->src->type.bits & 0x1f000) != 0x5000;
            }
            if (t->opcode == 0x579) {
                *culprit = t;
                return 0x27;
            }
            if (bad) {
                *culprit = t;
                return 0x25;
            }
        }
    }
    if (loop->flags_4c & 2) {
        bool first, second, either;
        VNF_MatchSrcs(GuardBranch(loop)->prev, lur->iv->sym, &first, &second, &either);
        if (!first && !second)
            return 0x11;
    }
    if (!loop->field_1c)
        return 0x12;
    Tuple *iv = loop->lur->iv;
    if (iv->kind == KIND_SYMBOL && iv->sym->info->field_10)
        return 0x1b;
    return 0;
}
