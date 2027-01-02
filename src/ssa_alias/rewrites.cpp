// SSA alias analysis: rewriting of aliased definitions, push of new definitions,
// range checks and the rename-stack initialisation.
#include "bitvector.h"
#include "tuple.h"
#include "context.h"
#include "func.h"

extern char *__fastcall getmem(unsigned fixed, unsigned size);
enum tagMEMPOOL { MEMPOOL_17 = 0x17, MEMPOOL_18 = 0x18 };
extern tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
extern void __fastcall freemem(tagMEMPOOL pool);

// The fields of a tuple the rewriting code uses, below the published layout.
struct SsaTuple { char pad[0x18]; Tuple *def18; };
struct SsaFuncNode { SsaFuncNode *next; char pad[0x14]; unsigned flags; };
enum SSA_CONTEXT { SSA_CONTEXT_1 = 1, SSA_CONTEXT_2 = 2 };

int SsaOptHshLeaf(Tuple *t);
int SsaDetermineRewrittenDef(Tuple *instr, Tuple *t, Tuple **store, Tuple **def);
Tuple *SsaRewriteRval(Tuple *instr, Tuple *t, Tuple *def, int hash);
Tuple *SsaRewritePhiLval(Tuple *instr, Tuple *t, Tuple *def, int hash, Tuple **store);
Tuple *SsaRewriteNonPhiLval(Tuple *instr, Tuple *t, Tuple *def, int hash, Tuple **store);
void __fastcall SsaOptPushDef(Tuple *t, SSA_CONTEXT ctx, Tuple *def, int hash);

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
    bv->pool = 0x17;
    ((void *&)tlsContext.undefined) = bv;
    unsigned size = 0x34c;
    ((void *&)tlsContext.tls_11490) = getmem(0x17, size);
    ((void *&)tlsContext.tls_1148c) = getmem(0x17, size);
    ((void *&)tlsContext.tls_11494) = getmem(0x17, size);
    ((void *&)tlsContext.definitionHash) = getmem(0x17, (unsigned)tlsContext.tls_114a8 * 4);
    tlsContext.lastDefinition = 0;
    tlsContext.lastOperand = 0;
    tlsContext.lastSymbol = 0;
    tlsContext.tls_114a4 = 0;
    SsaFuncNode *node = (SsaFuncNode *)func->graph;
    while ((node = node->next) != 0) {
        *(unsigned *)((char *)node + 0x18) &= ~1u;
    }
}
