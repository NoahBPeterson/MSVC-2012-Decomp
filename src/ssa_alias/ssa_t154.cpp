// SSA alias analysis: rename stack maintenance, use lists and hash tables.
// The compiler's per-thread SSA state lives at fixed offsets in the thread block.
#include "tuple.h"
#include "context.h"

extern char *__fastcall getmem(unsigned fixed, unsigned size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
extern "C" void __fastcall freemem(void *p);

struct tagBLOCK;
struct tagFUNC;
struct tagSYM;
struct tagKillAct;

extern int g_103f3394;
extern int NoCodeGenPass;

int SsaOptHshLeaf(Tuple *t);
int SsaDetermineIndirBucket(Tuple *t);
int SsaCmpTupleTrees(Tuple *a, Tuple *b);

void SsaIncreaseCurrentVarLimit();

struct ScalarList {
    int field_0;
    int field_4;
    int field_8;
    ScalarList *field_c;
    ScalarList *field_10;
};
int ItfPartialInterf(Tuple *a, Tuple *b);
tagSYM *SsaOptUnaliasedScalarSym(Tuple *t);
void SsaOptKillWith(tagKillAct *obj);

void SsaKillCurrentUnaliasedScalars(Tuple *t);

struct tagOPTRENAME {
    int state;                                         // 0: killed
    int field_4;
    Tuple *field_8;
    int field_c;
    int field_10;
};

enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1 };
enum SSACLASS { SSACLASS_ONE = 1 };

void SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
void SsaThreadKillActions(Tuple *t, tagOPTRENAME *ren, int flag);
void SsaOptPushDef(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash);
tagOPTRENAME *SsaOptTos(int hash, Tuple *t);
void SsaResetRenameStacks(SSACLASS cls);
void SsaLoptRename(tagFUNC *func, int n, SSACLASS cls);
void SsaGoptPushEntry(tagFUNC *func, SSACLASS cls);
void SsaGoptOptimize(tagFUNC *func, SSACLASS cls);
Tuple *SsaDetermineRewrittenDef(Tuple *t, Tuple **out);
Tuple *SsaRewritePhiLval(Tuple *t, Tuple *a, Tuple *b);
Tuple *SsaRewriteNonPhiLval(Tuple *t, Tuple *a, Tuple *b);
int SsaOptIgnoreOperation(Tuple *t);
int SsaOptHshInstr(Tuple *t);
int BvAllocPbv(int kind);
int FbvTestBit(void *bv, unsigned bit);
int SbvTestBit(void *bv, unsigned bit);
void TupleType_Set(TupleType &t, unsigned v);

struct SsaSym { int field_0; int field_4; unsigned char kind; unsigned char field_9;
                unsigned char field_a; unsigned char field_b; void *field_c; int field_10;
                int field_14; int field_18; int field_1c; unsigned field_20; };
struct SsaFuncNode { SsaFuncNode *next; char pad[0x14]; int flags; };
struct tagFUNC { char pad[8]; SsaFuncNode *field_8; };

struct HshEntry { HshEntry *field_0; int field_4; Tuple *field_8; };
int SsaOptHshEa(Tuple *t);

// @ 0x1017b750 forced 0,1,2,3,4,5,6,8,11,10,7,9; counts entry=1000 fill; speed off
int SsaOptHshConst(Tuple *t)
{
    unsigned bucket = t->kind == 7 ? (unsigned)t->field_28 % 0xd3 : (unsigned)t->field_24 % 0xd3;
    for (HshEntry *e = ((HshEntry **)((void **&)tlsContext.tls_11494))[bucket]; e; e = e->field_0) {
        Tuple *cand = e->field_8;
        if ((cand->kind == 7 || cand->kind == 8) && SsaCmpTupleTrees(t, cand))
            return e->field_4;
    }
    HshEntry *n = (HshEntry *)getmem(0x17, 0xc);
    ++tlsContext.tls_114a4;
    n->field_4 = tlsContext.tls_114a4;
    n->field_8 = t;
    n->field_0 = ((HshEntry **)((void **&)tlsContext.tls_11494))[bucket];
    ((HshEntry **)((void **&)tlsContext.tls_11494))[bucket] = n;
    return tlsContext.tls_114a4;
}

// @ 0x101ae450 forced 0,2,1; reg _total$1 eax; order 0 12 < 8; order 0 10 < 13; order 0 11 < 13; order 0 12 < 13
void SsaRealloc(int extra, int which)
{
    int old = tlsContext.tls_114a8;
    void *oldArray = ((void *&)tlsContext.definitionHash);
    int total = old + extra;
    tlsContext.tls_114a8 = total;
    tlsContext.nameCount += extra;
    ((void *&)tlsContext.definitionHash) = getmem(0x17, total * 4);
    memcpy(((void *&)tlsContext.definitionHash), oldArray, old * 4);
    if (which) {
        void *oldArray2 = ((void *&)tlsContext.renames);
        ((void *&)tlsContext.renames) = getmem(0x18, tlsContext.tls_114a8 * 4);
        memcpy(((void *&)tlsContext.renames), oldArray2, old * 4);
    }
}

void SsaGoptRename(tagFUNC *func, int n, SSACLASS cls);
