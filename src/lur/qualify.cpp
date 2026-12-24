// Queue a linear assignment for block motion when its source is invariant or can move with it.
#include "lur.h"

enum LUR_ANALYSIS_RESULT { LUR_OK = 0, LUR_KILLED = 0x1d, LUR_MAY_CHANGE = 0x1e };
struct tagCONS_CELL;
struct QSym {
    char field_0[8];
    unsigned char storage;
};
extern __declspec(thread) tagCONS_CELL *tls_efc4;

int LurIsLinearAddress(tagLOOP *, Tuple *);
int LurTupIsRegionConstWithAnalysis(tagLOOP *, Tuple *, LUR_ANALYSIS_RESULT *, Tuple **);
Tuple *LurTempDefIsMoveCandidate(tagLOOP *, Tuple *);
int ItfPartialInterf(Tuple *, Tuple *);
void LurPushBMoveCandidate(Tuple *, tagBLOCK *, tagCONS_CELL **);

static __forceinline int RegionConstant(tagLOOP *loop, Tuple *src)
{
    LUR_ANALYSIS_RESULT result;
    Tuple *change;
    return LurTupIsRegionConstWithAnalysis(loop, src, &result, &change);
}

static __forceinline int HasSymbol(Tuple *src)
{
    unsigned mask = (1u << src->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100888f0 forced 0,16,1,2,3,4,5,6,7,14,15,8,9,10/11,12,13; shrinkwrap off
void LurQualifyAssign(tagLOOP *loop, Tuple *t, tagBLOCK *block)
{
    if (t->dst->kind != 6 || !LurIsLinearAddress(loop, t->dst) || Tuple::QuerySideEffectHelper(t, 1))
        return;
    Tuple *src = t->src;
    if (!RegionConstant(loop, src)) {
        Tuple *cand;
        if (HasSymbol(src) && ((QSym *)src->sym)->storage == 3 && (cand = LurTempDefIsMoveCandidate(loop, t))) {
            if (ItfPartialInterf(t->dst, cand))
                return;
        } else {
            unsigned base = (t->type.bits >> 12) & 0x1f;
            if (base != 6 && base != 7)
                return;
            if (t->src->kind != 6 || !LurIsLinearAddress(loop, t->src) || Tuple::QuerySideEffectHelper(t->src, 1))
                return;
            if (ItfPartialInterf(t->dst, t->src))
                return;
        }
    }
    LurPushBMoveCandidate(t, block, &tls_efc4);
}
