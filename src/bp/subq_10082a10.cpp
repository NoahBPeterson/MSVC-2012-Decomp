// Branch probabilities of a block's outgoing arcs: the ten Ball & Larus
// branch-prediction heuristics combined pairwise with Dempster-Shafer.

#include "tuple.h"

struct tagBLOCK;
struct tagARC;

struct tagARC {
    tagARC *nextOut;        // 0x00
    tagARC *nextIn;         // 0x04
    tagBLOCK *source;       // 0x08
    tagBLOCK *destination;  // 0x0c
    char field_10[8];
    __int64 count;          // 0x18
    char field_20[8];
    __int64 probability;    // 0x28
    __int64 backFrequency;  // 0x30
};

struct tagBLOCK {
    tagBLOCK *next;         // 0x00
    char field_4[8];
    tagARC *succs;          // 0x0c
    char field_10[0x10];
    Tuple *last;            // 0x20
    char field_24[0x94];
    int number;             // 0xb8
    char field_bc[0x14];
    unsigned __int64 heuristicMask; // 0xd0
};

// The thread's state; PogoFlag lives at tls_1073c, 8 bytes into the block.
struct ThreadState {
    char field_0[0x10734];
    int pogoFlag;
};
extern __declspec(thread) char tls_0[];

// Tuple::kind values used here.
enum { KIND_BRANCH = 0x11, KIND_SWITCH = 0x13 };

struct BPheuristic {
    double probability;                                      // 0x00
    int (__fastcall *fn)(tagBLOCK *, tagBLOCK *, tagBLOCK *); // 0x08
    unsigned __int64 mask;                                   // 0x10
    const char *name;                                        // 0x18
};
extern const BPheuristic g_100061b8[10];

int BpLoopBranchHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpRareCallHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpLoopHeaderHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpPointerHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpCallHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpOpcodeHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpLoopExitHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpReturnHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpGuardHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpStoreHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
double DSCombine(double, double);
void BpAnnotateBranchTuple(Tuple *, tagBLOCK *);
void BpAnnotateSwitchTuple(Tuple *, tagBLOCK *);

#define ARC_PROB(a) (*(__int64 *)((char *)(a) + 0x28))

#define OPC(t) ((unsigned)(t)->opcode)
// A branch with a condition: a cc-setter list or one of the compare opcodes.
#define BP_IS_CONDBR(t) ((t)->kind == KIND_BRANCH && ((t)->condSetterList != 0 || OPC(t) == 0x54d || \
        (OPC(t) > 0x5bb && OPC(t) < 0x71d && OPC(t) != 0x627 && OPC(t) != 0x63f && OPC(t) != 0x6ae && OPC(t) != 0x6af)))

// @ 0x10082a10 forced 0,1,2,3,4,5,6,7,8,9,10,12,15,16,17,18,19,20,21,22,23,24,25,26,33,34,36,27,28,29,30,31,53,51,52,39,40,41,42,48,45,46,47,44,49,50,11~,35~,37,38,43,32/54,55,56,57,58,59,60,13,14,61,62,63,64,65,66,67,68,69,70; speed off; frame align pad; counts entry=10000 fill @5=1 @6=3 @9=1 @10=0 @13=1 @14=3 @21=0 @22=1 @25=1 @26=999 @29=1 @30=99 @37=1 @38=0 @67=3 @68=1 @69=9 @70=1 @73=3 @74=1 @85=9 @86=1 @107=1 @108=0 @133=99 @134=1 @145=1 @146=0 @177=999 @178=1; reg _last$1 ecx; order 24 3 < 2
void __fastcall BpBlockProbabilities(tagBLOCK *b)
{
    ThreadState *state = (ThreadState *)(tls_0 + 8);
    __assume(state != 0);
    int noPogo = state->pogoFlag == 0;
    int nsucc = 0;
    int nback = 0;
    Tuple *last = b->last->prev;
    tagARC *e;

    for (e = b->succs; e; e = e->nextOut) {
        if (e->source->number >= e->destination->number)
            nback++;
        nsucc++;
    }
    if (nsucc < 2) {
        if (nsucc == 1)
            ARC_PROB(b->succs) = 100000000;
        return;
    }

    unsigned __int64 mask;
    if (nback == 0 && nsucc <= 2) {
        tagBLOCK *s1 = b->next;
        tagBLOCK *s2 = 0;
        tagARC *arcA;
        tagARC *arcB;
        mask = 0;
        double p = 0.5;
        if (!BP_IS_CONDBR(last))
            s1 = b->succs->destination;
        for (e = b->succs; e; e = e->nextOut) {
            if (e->destination == s1)
                arcA = e;
            else {
                arcB = e;
                s2 = e->destination;
            }
        }
        if (s2) {
            unsigned i;
            int v;
            for (i = 0; i < 10; i++) {
                int r = g_100061b8[i].fn(b, s2, s1);
                if (r != -1) {
                    if (r == 1)
                        p = DSCombine(p, g_100061b8[i].probability);
                    else
                        p = DSCombine(p, 1.0 - g_100061b8[i].probability);
                    mask |= g_100061b8[i].mask;
                }
            }
            v = (int)(p * 100000000.0);
            ARC_PROB(arcB) = v;
            ARC_PROB(arcA) = (__int64)100000000 - ARC_PROB(arcB);
            if (noPogo)
                b->heuristicMask = mask;
        } else {
            for (e = b->succs; e; e = e->nextOut)
                ARC_PROB(e) = 100000000 / nsucc;
            return;
        }
    } else if (nback != 0 && nback < nsucc) {
        for (e = b->succs; e; e = e->nextOut) {
            int v;
            if (e->source->number < e->destination->number)
                v = 12000000 / (nsucc - nback);
            else
                v = 88000000 / nback;
            ARC_PROB(e) = v;
        }
        if (noPogo)
            b->heuristicMask = 0x80;
    } else {
        for (e = b->succs; e; e = e->nextOut)
            ARC_PROB(e) = 100000000 / nsucc;
    }
    if (noPogo) {
        if (BP_IS_CONDBR(last))
            BpAnnotateBranchTuple(last, b);
        else if (last->kind == KIND_SWITCH)
            BpAnnotateSwitchTuple(last, b);
    }
}
