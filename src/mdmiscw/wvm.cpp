// The managed-code (MSIL) back end, mdmiscw.obj of c2.dll.
//
// Reconstructions from the disassembly of the never-profiled part of the
// compiler.  They are left `open`: the bodies describe the control flow and
// the helper calls, but the exact register and block choices are not yet
// reproduced.
#include "tuple.h"
#include "mdmiscw.h"
#include <string.h>
#include <malloc.h>
#include "accessors.h"

CHECKED_READ(field_1c)
CHECKED_READ(field_14)

CHECKED_READ(line)

// Helpers in other object files, declared with their public names from
// data/functions.csv so that the addresses in the comparison resolve.
// The build uses /Gr, so these plain declarations get __fastcall mangling.
unsigned char SbvTestBit(tagBV *, unsigned);
unsigned char SbvTestAndClrBit(tagBV *, unsigned);
unsigned char SbvTestAndSetBit(tagBV *, unsigned);
void SbvSetBit(tagBV *, unsigned);
void SbvClrBit(tagBV *, unsigned);
void SbvOr(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
unsigned char SbvAnyCommon(tagBV *, tagBV *);
void SbvFree(tagBV *);
void SbvFreeList(tagBV *);
int SbvNextEx(tagBV *, void *);
unsigned SbvCount(tagBV *);
tagBV *BvAllocPbv(int);
tagBV *WvmGetDefLifetime(tagSYM *, unsigned);
void WvmRemoveLifetime(tagSYM *, tagBV *);
void *MakeIntConst(int, long long);
void *MakeDataAddr(int, unsigned, tagSYM *);
void *MakeUnary(unsigned, int, void *, void *, void *);
void *MakeTmpUnary(unsigned, int, void *, void *);
void *MakeTmpBinary(unsigned, int, void *, void *, void *);
void *MakeTmpReg(int);
void *Copy(void *, int);
void InsertBefore(void *, void *);
void InsertAfter(void *, void *);
void ReplaceDst(void *, void *, int);
void ReplaceSrc(void *, void *, int);
void ReplaceDstMemOpt(void *, void *, int);
void Remove(void *, int);
void Unlink(void *);
unsigned MapOpcode(unsigned);
void SymSetSyDef(tagSYM *, void *);
void *FindSrcSym(void *, tagSYM *);
void *FindNext(void *, unsigned char);
tagSYMBOL *GetFeSym(void *);

int WvmTupIsRPCandidate(void *, unsigned *);
tagBV *WvmUndoGetUndoInfo(void *, void *);
void WvmUndoAttemptUndo(tagSYM *, Tuple *, tagWVMUNDOINFO *, int);
int WvmUndoUsedInAddr(void *, void *);
void WvmUndoGetInfo(tagFUNC *);
void WvmFixLocalCorSigsTups(tagFUNC *, tagFUNC *, Tuple *);
void AddrTryToBuildAddr(void *);

int IMetaHasSecurityCheck(tagCILMETASCOPE *, unsigned);
int IMetaHasSecurityCustomAttribute(tagCILMETASCOPE *, unsigned, int);
int IMetaCanInlineSecurity(tagCILMETASCOPE *, unsigned, unsigned);
int IMetaGetClassFromMember(tagCILMETASCOPE *, unsigned);
tagOONODE *ooFindType(tagOOHASH *, unsigned);
bool ooIsAncestorToken(unsigned, unsigned);
int IMetaIsConstructor(tagCILMETASCOPE *, unsigned);
unsigned char IMetaGetMemberFlags(tagCILMETASCOPE *, unsigned);
int IMetaGetInlineeMemberFlags(tagCILMETASCOPE *, unsigned, unsigned);
unsigned IMetaFindTypeFromScope(tagCILMETASCOPE *, unsigned);
int IMetaIsTypeToken(unsigned);
unsigned IMetaGetTokenFromMemberRef(tagCILMETASCOPE *, unsigned);
int WvmIsBaseClassInitialization(tagSYMBOL *, tagSYMBOL *, unsigned, unsigned, unsigned);
int WvmIsKnownPublicMember(tagCILMETASCOPE *, unsigned);
tagSYMBOL *CgFindNode(tagFUNC *);
tagSYMBOL *symlook(unsigned, void *);
int IMetaGetNewCorsigBuilder();
void IMetaEncodeElementType(tagCORSIG *, int);
tagCORSIG *IMetaGetCorsigFromCorsigBuilder(tagCORSIG *, int);
int IMetaCopyCorSigToScope(tagCILMETASCOPE *, int, unsigned, tagCORSIG *);
unsigned IMetaEmitSig(tagCILMETASCOPE *, unsigned char *, unsigned);
tagCORSIG *ModGetCorSig(tagSYMBOL *, int);

tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *SymMakeTmpVar(int);
void *newname(unsigned, int, int, int, int, unsigned char);
int to_be_emitted(tagSYMBOL *);
char *getmem(unsigned, unsigned);
void *get_nonimport(void *);
wchar_t *und_namew(tagSYMBOL *, int);
wchar_t *__NMSG_TEXT(int);
void warning(int, unsigned, const wchar_t *, ...);
void error(int, unsigned, const wchar_t *, ...);
void RemoveOrPatchReloc(tagSYMBOL *, unsigned, int, int);
void assert(const char *, unsigned);
void security_check_cookie(unsigned);
void alloca_probe_16(unsigned);
unsigned WvmHashLookupToken(unsigned);
void WvmHashStoreToken(unsigned, unsigned);
int WvmCanInlineManagedTypeMethod(tagSYMBOL *, tagSYMBOL *);

// Data and thread-local state without public names.
extern "C" {
void *g_101f71cc[16];
int g_103fa148;
int g_103fa14c;
const char g_100282ec[] = "";
void *imp__sprintf_s;
int FWvmSafe;
void *CGnodes;
int security_cookie;
}
extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_850;
extern __declspec(thread) int tls_114dc;
extern __declspec(thread) int tls_11534;
extern __declspec(thread) int tls_123ec;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_dcb4;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dd24;

// Local helpers to read fields at byte offsets where the exact struct is not
// known; this keeps the source readable without inventing field names.
static inline int ld(void *p, unsigned off) { return *(int *)((char *)p + off); }
static inline void st(void *p, unsigned off, int v) { *(int *)((char *)p + off) = v; }
static inline unsigned char ldb(void *p, unsigned off) { return *(unsigned char *)((char *)p + off); }

// This pass indexes a table of seven sets by the block number at +0xb8.
// Its graph and sets are separate from the high-water mark scratch data above.
struct RPBlock;
struct RPArc {
    RPArc *nextSuccessor, *nextPredecessor;
    RPBlock *source, *target;
};
struct RPBlock {
    RPBlock *next, *prev;
    RPArc *predecessors, *successors;
    char field_10[0xc];
    Tuple *begin, *end;
    char field_24[0xb8 - 0x24];
    unsigned number;
};
struct RPGraph { RPBlock *first, *last; };
struct RPSets {
    tagBV *liveIn, *liveOut;
    tagBV *use, *kill, *defined;
    tagBV *reachingIn, *reachingOut;
};

enum tagMEMPOOL { RegPresPool = 0x1d };
tagBV *BvAllocPbv(tagMEMPOOL);
int WvmTupIsRPCandidate(Tuple *, unsigned long *);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvUnionMinus(tagBV *, tagBV *, tagBV *, tagBV *);

static __forceinline tagBV *newPressureSet()
{
    tagBV *set = BvAllocPbv(RegPresPool);
    // Only the low byte of the shared header's size member holds the pool.
    *(unsigned char *)&set->size = RegPresPool;
    return set;
}

// @ 0x101f80a0 exact
void WvmRPComputeLocalLiveness(tagFUNC *fn, tagBLK_REGPRES_DATA *data)
{
    RPSets *sets = (RPSets *)data;
    tagBV *tmp = newPressureSet();
    tagBV *params = newPressureSet();
    // The pointer at +8 (named limit in mdmiscw.h) is the flow graph in this pass.
    RPBlock *first = ((RPGraph *)fn->limit)->first;
    RPBlock *last = ((RPGraph *)fn->limit)->last;
    // Restrict the address-taken bit index to this scan. The forward walk reuses its slot.
    {
        unsigned long bit;
        Tuple *entry = Tuple::FindNext(((RPGraph *)fn->limit)->first->begin, 0x17);
        if (entry) {
            for (Tuple *p = entry->parameters; p; p = p->next)
                if (WvmTupIsRPCandidate(p, &bit))
                    SbvSetBit(params, bit);
        }

        for (RPBlock *b = first; b; b = b->next) {
            sets[b->number].liveIn = newPressureSet();
            sets[b->number].liveOut = newPressureSet();
            sets[b->number].reachingIn = newPressureSet();
            sets[b->number].reachingOut = newPressureSet();
            sets[b->number].use = newPressureSet();
            sets[b->number].defined = newPressureSet();
            sets[b->number].kill = newPressureSet();
            if (b == ((RPGraph *)fn->limit)->first) {
                SbvCopy(sets[b->number].liveIn, params);
                SbvCopy(sets[b->number].defined, params);
            }
            for (Tuple *t = b->begin->next; t != b->end; t = t->next) {
                if (!(t->flags & TUPLE_IS_INSTR))
                    continue;
                for (Tuple *src = t->src; src; src = src->next) {
                    if (WvmTupIsRPCandidate(src, &bit)) {
                        unsigned index = b->number;
                        if (!SbvTestBit(sets[index].kill, bit))
                            SbvSetBit(sets[index].use, bit);
                    }
                }
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if (WvmTupIsRPCandidate(dst, &bit)) {
                        tagBV *defined = sets[b->number].defined;
                        if (!SbvTestBit(defined, bit)) {
                            SbvSetBit(defined, bit);
                            unsigned index = b->number;
                            if (!SbvTestBit(sets[index].use, bit))
                                SbvSetBit(sets[index].kill, bit);
                        }
                    }
                }
            }
            SbvCopy(sets[b->number].liveIn, sets[b->number].use);
            SbvCopy(sets[b->number].reachingOut, sets[b->number].defined);
        }
    }

    // Backward liveness: liveIn = (liveOut - kill) | use.
    unsigned char changed;
    do {
        changed = 0;
        for (RPBlock *b = last; b; b = b->prev) {
            SbvFreeList(tmp);
            for (RPArc *a = b->successors; a; a = a->nextSuccessor)
                SbvOr(tmp, sets[a->target->number].liveIn);
            tagBV *out = sets[b->number].liveOut;
            if (!SbvCmp(tmp, out)) {
                changed = 1;
                SbvCopy(out, tmp);
                unsigned index = b->number;
                SbvUnionMinus(sets[index].liveIn, sets[index].liveOut, sets[index].kill, sets[index].use);
            }
        }
    } while (changed);

    // Forward definitions: a local may reach this block along any incoming edge.
    do {
        changed = 0;
        for (RPBlock *b = first; b; b = b->next) {
            SbvFreeList(tmp);
            for (RPArc *a = b->predecessors; a; a = a->nextPredecessor)
                SbvOr(tmp, sets[a->source->number].reachingOut);
            tagBV *in = sets[b->number].reachingIn;
            if (!SbvCmp(tmp, in)) {
                changed = 1;
                SbvCopy(in, tmp);
                unsigned index = b->number;
                tagBV *out = sets[index].reachingOut;
                tagBV *defined = sets[index].defined;
                SbvCopy(out, sets[index].reachingIn);
                SbvOr(out, defined);
            }
        }
    } while (changed);

    for (RPBlock *b = first; b; b = b->next) {
        SbvAnd(sets[b->number].liveIn, sets[b->number].reachingIn);
        SbvAnd(sets[b->number].liveOut, sets[b->number].reachingOut);
    }
    SbvFree(tmp);
    SbvFree(params);
}
