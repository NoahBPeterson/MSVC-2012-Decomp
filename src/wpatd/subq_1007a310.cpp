// wpatd.obj: collect the SSA based information: restrict facts, constants, ranges and memory reference
// alignment. The per-instruction analysis passes are shared with other callers, so they stay out of line.
#include "tuple.h"

struct tagBV;
struct tagWPACONSTINFO {
    unsigned char kind;             // +0
    char field_1[15];
};
struct GRNODE {
    GRNODE *next;                   // +0
};
struct BLOCK {
    GRNODE g;                       // +0
    char pad_4[0x18];
    Tuple *first;                   // +0x1c
    Tuple *end;                     // +0x20
};
struct FG {
    GRNODE *first;                  // +0
};
struct tagFUNC {
    char pad_0[8];
    FG *fg;                         // +8
    int loops;                      // +0xc
    char pad_10[0xd4];
    unsigned field_e4;              // +0xe4
};
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;            // +0x398
};


extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_123f4;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagWPACONSTINFO *, ValidateNoWorkerWrite> g_103f985c;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

void WpaTDPrepareFuncForConstPropAnalysis(tagFUNC *);
void WpaTDPrepareFuncForRangePropAnalysis(tagFUNC *);
void WpaTDPrepareFuncForMemRefAlignAnalysis(tagFUNC *);
unsigned char WpaAnalyzeConstInfo(Tuple *, tagWPACONSTINFO *, int);
void WpaSSAConstPropOptOnFly(unsigned);
int WpaTDCollectSSAConstInfoInstr(Tuple *, int);
int WpaTDCollectMemRefAlignInfoInstr(Tuple *);

static __forceinline unsigned SsaNumber(Tuple *t)
{
    return (unsigned)t->field_14 >> 2;
}

// The constant analysis of one instruction: propagate a known constant, and
// note the SSA name for the on-the-fly pass when its record says it is one.
static __forceinline int CollectConstInfo(Tuple *t, int mode)
{
    int r = WpaAnalyzeConstInfo(t, g_103f985c.value, mode);
    if (r) {
        unsigned n = SsaNumber(t->dst);
        unsigned char kind = g_103f985c.value[n].kind;
        if (kind == 1 || kind == 2)
            WpaSSAConstPropOptOnFly(n);
    }
    return r;
}

// @ 0x1007a310 forced 0,2,3,4,5,6,7,8,9,27,10,11,12,13,17,19,20,21,22,25,26,18,23,24,28,29,30,53,14,16,15,31,33,34,35,48,36,37,38,39,40,42,43,44,45,47,46,49,50,51,52~,41,32~/1; copyprop L7#13 off
// The structure was first decoded from the listing and the 2005 wpatd.c.
// The second pass runs over the function again until neither analysis finds anything new.
void __fastcall WpaTDCollectSSABasedInfo(tagFUNC *f, int, int doConst, int, int doRange)
{
    int doAlign = 1;
    int changed = 0;
    int alignChanged = 0;
    if (tls_123f4)
        // The all-ones mask keeps alignment off when the mode flag says so.
        doAlign &= ~(tls_850->flags & 0x1 ? -1 : 0);
    if (doConst)
        WpaTDPrepareFuncForConstPropAnalysis(f);
    if (doRange)
        WpaTDPrepareFuncForRangePropAnalysis(f);
    if (doAlign)
        WpaTDPrepareFuncForMemRefAlignAnalysis(f);
    for (GRNODE *g = f->fg->first; g; g = g->next) {
        BLOCK *b = (BLOCK *)g;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (doConst && PogoMasterFlag.value != 1)
                changed = CollectConstInfo(t, !((f->field_e4 >> 11) & 1)) || changed;
            if (doAlign && PogoMasterFlag.value != 1)
                alignChanged = WpaTDCollectMemRefAlignInfoInstr(t) || alignChanged;
        }
    }
    if (f->loops != 0 && (changed || alignChanged)) {
        do {
            int thisConst = 0;
            int thisAlign = 0;
            for (GRNODE *g = f->fg->first; g; g = g->next) {
                BLOCK *b = (BLOCK *)g;
                for (Tuple *t = b->first->next; t != b->end; t = t->next) {
                    if (!(t->flags & 1))
                        continue;
                    if (changed)
                        thisConst = WpaTDCollectSSAConstInfoInstr(t, !((f->field_e4 >> 11) & 1)) || thisConst;
                    if (alignChanged)
                        thisAlign = WpaTDCollectMemRefAlignInfoInstr(t) || thisAlign;
                }
            }
            changed = thisConst;
            alignChanged = thisAlign;
        } while (changed || alignChanged);
    }
}
