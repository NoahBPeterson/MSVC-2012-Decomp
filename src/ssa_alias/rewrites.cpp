// SSA alias analysis: rewriting of aliased definitions, push of new definitions,
// range checks and the rename-stack initialisation.
#include "tuple.h"

extern char *__fastcall getmem(unsigned fixed, unsigned size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
enum tagMEMPOOL { MEMPOOL_17 = 0x17, MEMPOOL_18 = 0x18 };
struct tagBV { char pad[4]; unsigned char field_4; };
extern tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
extern void __fastcall freemem(tagMEMPOOL pool);
extern unsigned __fastcall MapOpcode(unsigned op);
extern void __fastcall set_ssa_DefNo(Tuple *t, unsigned no);
extern void __fastcall ReplaceAndUnlinkSrc(Tuple *t, Tuple *a, Tuple *def);

// The fields of a tuple the rewriting code uses, below the published layout.
struct SsaTuple { char pad[0x18]; Tuple *def18; };
struct SsaBlock {
    char pad[0x18];
    unsigned flags18;
    char pad1c[0x9c - 0x1c];
    void *bv9c;
    char pad2[0xac - 0xa0];
    unsigned keyAC;
    char pad3[0xb8 - 0xb0];
    unsigned bitB8;
    SsaBlock *next;
};
struct SsaFuncNode { SsaFuncNode *next; char pad[0x14]; unsigned flags; };
struct tagFUNC { char pad[8]; SsaFuncNode *field_8; };
struct SsaFuncBlock { char pad[8]; Tuple *first; int field_c; };
struct tagOPTRENAME { int state; int field_4; Tuple *field_8; int field_c; int field_10; };
enum SSA_CONTEXT { SSA_CONTEXT_1 = 1, SSA_CONTEXT_2 = 2 };
enum SSACLASS { SSACLASS_ONE = 1 };

extern __declspec(thread) void *tls_11480;
extern __declspec(thread) void *tls_11484;
extern __declspec(thread) void *tls_11488;
extern __declspec(thread) void *tls_1148c;
extern __declspec(thread) void *tls_11490;
extern __declspec(thread) void *tls_11494;
extern __declspec(thread) int tls_114a8;
extern __declspec(thread) int tls_1149c;
extern __declspec(thread) int tls_114a0;
extern __declspec(thread) int tls_114a4;
extern __declspec(thread) int tls_114dc;
extern __declspec(thread) void **tls_114c0;
extern __declspec(thread) void **tls_114c4;
extern int NoCodeGenPass;
extern int g_103f3394;

int SsaOptHshLeaf(Tuple *t);
int FbvTestBit(void *bv, unsigned bit);
int SbvTestBit(void *bv, unsigned bit);
int SsaDetermineRewrittenDef(Tuple *instr, Tuple *t, Tuple **store, Tuple **def);
Tuple *SsaRewriteRval(Tuple *instr, Tuple *t, Tuple *def, int hash);
Tuple *SsaRewritePhiLval(Tuple *instr, Tuple *t, Tuple *def, int hash, Tuple **store);
Tuple *SsaRewriteNonPhiLval(Tuple *instr, Tuple *t, Tuple *def, int hash, Tuple **store);
void __fastcall SsaOptPushDef(Tuple *t, SSA_CONTEXT ctx, Tuple *def, int hash);
void __fastcall SsaRealloc(int extra, int which);
Tuple *__fastcall MakePhi(TupleType type, Tuple *a, Tuple *b);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
void __fastcall AppendDst(Tuple *t, Tuple *dst);
void __fastcall AppendSrc(Tuple *t, Tuple *a, Tuple *b);
void __fastcall SsaMarkIndirPhi(Tuple *phi, Tuple *block);
void __fastcall SsaOptPutPhiInTupleStream(tagBLOCK *block, Tuple *phi, tagOPTRENAME *ren, SSACLASS cls);
void __fastcall SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *def, int hash, tagBLOCK *block);
Tuple *__fastcall Copy(Tuple *t, int pool);

// @ 0x10158770 forced 0,2,4,6,1,7,3,5; reg _t$1 edi; frame align on; reg _store$1 eax; reg t164 ecx; conv ?SsaRewritePhiLval@@YIPAVTuple@@PAV1@00HPAPAV1@@Z dead=1
Tuple *SsaRewriteAliasedDef(Tuple *t, Tuple **store)
{
    Tuple *instr = ((SsaTuple *)t)->def18;
    Tuple *def;
    Tuple **volatile saved = store;                     // volatile: the original has it on the stack after the first call
    if (SsaDetermineRewrittenDef(instr, t, store, &def))
        return def;
    int hash = SsaOptHshLeaf(def);
    if (instr->opcode == 0x529)
        return SsaRewritePhiLval(instr, t, def, hash, saved);
    if ((t->field_14 & 3) == 2)
        return SsaRewriteNonPhiLval(instr, t, def, hash, saved);
    return SsaRewriteRval(instr, t, def, hash);
}

void __fastcall SsaOptPushDef(Tuple *t, SSA_CONTEXT ctx, Tuple *def, int hash);

// @ 0x1018e2a0 forced shrinkwrap off; order 0 31 < 32
void SsaOptRenameInit(tagFUNC *func, int n)
{
    freemem(MEMPOOL_18);
    tagBV *bv = BvAllocPbv(MEMPOOL_17);
    bv->field_4 = 0x17;
    tls_11480 = bv;
    unsigned size = 0x34c;
    tls_11490 = getmem(0x17, size);
    tls_1148c = getmem(0x17, size);
    tls_11494 = getmem(0x17, size);
    tls_11488 = getmem(0x17, (unsigned)tls_114a8 * 4);
    tls_114dc = 0;
    tls_1149c = 0;
    tls_114a0 = 0;
    tls_114a4 = 0;
    SsaFuncNode *node = func->field_8;
    while ((node = node->next) != 0) {
        *(unsigned *)((char *)node + 0x18) &= ~1u;
    }
}
