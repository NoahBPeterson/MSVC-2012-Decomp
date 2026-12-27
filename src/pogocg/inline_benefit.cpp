// What inlining each call of a function would save, recorded at the call sites of the call graph.
#include "context.h"
struct tagBLOCK;
struct tagCALLGRAPHNODE;
enum tagMEMPOOL;
enum { POOL_POGO_SITES = 5, POOL_LOCAL = 9 };           // tagMEMPOOL values

struct tagBV {
    unsigned *words;                                    // empty: 0
    unsigned char pool;
};
class BottomUpInformation {
public:
    tagBV *get_ipReturnedParamsBv();
    tagBV *get_ipKillDerefParamsBv();
    tagBV *get_ipRefDerefParamsBv();
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;                                  // 0x20
    char field_24[0x34];
    tagCALLGRAPHNODE *node;                             // 0x58
    char field_5c[0x32];
    int field_8e;                                       // 0x8e
};
struct tagCALLSITEINFO {
    char field_0[0x10];
    unsigned callSiteId;                                // 0x10
    char field_14[0x35];
    unsigned char field_49 : 3;                         // 0x49
    unsigned char isProfiled : 1;
};
// A parameter that lets something fold in the called function.
struct FoldedParam {
    char field_0[7];
    int saved;                                          // 0x7
};
#pragma pack(pop)
struct tagINLSAVINGS {
    int field_0;
    unsigned params;                                    // 0x4
    int field_8[3];
    int field_14;                                       // 0x14
    int field_18;                                       // 0x18
    int field_1c;                                       // 0x1c
    int field_20;
    FoldedParam *param[1];                              // 0x24
};
struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;
    tagINLSAVINGS *savings;                             // 0x4
};
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char field_4[8];
    tagCALLGRAPHNODE *callee;                           // 0xc
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;                                  // 0x4
    char field_8[0x48];
    BottomUpInformation summary;                        // 0x50
    char field_51[0x86];
    unsigned derefParams;                               // 0xd7  how often parameters are used through a pointer
};
#pragma pack(pop)
struct Parameter {
    char field_0[0x3c];
    unsigned long number;                               // 0x3c
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;                                 // 0x8
    Parameter *parameter;                               // 0xc
};
class Tuple {
public:
    void *field_0;
    Tuple *next;                                        // 0x4
    int opcode;
    unsigned char kind;                                 // 0xc
    unsigned char flags;                                // 0xd
    char field_e[0x16];
    tagSYM *sym;                                        // 0x24
    tagCALLSITEINFO *call;                              // 0x28
    Tuple *dst;                                         // 0x2c
    Tuple *src;                                         // 0x30
    static Tuple *FindNext(Tuple *, unsigned char);
    static tagSYMBOL *GetCallFeSym(Tuple *);
};
enum { KIND_REGISTER = 1, KIND_VARIABLE = 2, KIND_CALL = 0x0e, KIND_ENTRY = 0x17 };
enum { TUPLE_IS_INSTR = 1 };                            // in Tuple::flags
enum { SYM_PARAMETER = 5 };                             // tagSYM::kind
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                       // 0x1c
};
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC {
    tagSYMBOL *sym;
    tagSYMBOL *result;
    tagFLOWGRAPH *blocks;
};

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvCopy(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
unsigned long SbvCount(tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
char *getmem(unsigned, unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
tagSYM *SSGetBESym(tagSYMBOL *);
tagCALLGRAPHEDGE *PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
tagCALLGRAPHCALLSITE *PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned);
tagINLSAVINGS *InlBenefit(tagCALLGRAPHNODE *, Tuple *, tagFUNC *, int);

static __forceinline bool IsRegisterOrVariable(Tuple *t)
{
    int found = 1 << t->kind & (1 << KIND_REGISTER | 1 << KIND_VARIABLE);
    __assume(found <= 6);
    return found != 0;
}
static __forceinline tagBV *NewSet(int pool)
{
    tagBV *set = BvAllocPbv((tagMEMPOOL)pool);
    set->pool = pool;
    return set;
}

// @ 0x10209450 forced conv ?InlBenefit@@YIPAUtagINLSAVINGS@@PAUtagCALLGRAPHNODE@@PAVTuple@@PAUtagFUNC@@H@Z dead=2; frame align pad; reg t668 eax; reg t654 eax
void PogoCgInlBenefit(tagFUNC *func)
{
    tagSYMBOL *sym = func->sym;
    tagCALLGRAPHNODE *node = sym->node;
    unsigned uses = 0;
    tagBV *params = NewSet(POOL_LOCAL);
    // Holding the node in a local before a member call keeps `lea ecx, [ecx + 0x50]` instead of `add ecx, 0x50`.
    tagCALLGRAPHNODE *summarized = sym->node;
    if (summarized->summary.get_ipReturnedParamsBv()) {
        tagCALLGRAPHNODE *returned = sym->node;
        SbvCopy(params, returned->summary.get_ipReturnedParamsBv());
        tagCALLGRAPHNODE *killed = sym->node;
        SbvAnd(params, killed->summary.get_ipKillDerefParamsBv());
        uses = SbvCount(params);
        SbvCopy(params, sym->node->summary.get_ipRefDerefParamsBv());
        SbvAnd(params, sym->node->summary.get_ipKillDerefParamsBv());
        int number = func->result && SSGetBESym(func->result) ? 1 : 0;
        for (Tuple *param = Tuple::FindNext(func->blocks->first->first, KIND_ENTRY)->dst; param; param = param->next)
            param->sym->parameter->number = number++;
    }
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (params->words) {
            for (Tuple *arg = t->src; arg; arg = arg->next)
                if (IsRegisterOrVariable(arg) && arg->sym->kind == SYM_PARAMETER
                    && SbvTestBit(params, arg->sym->parameter->number))
                    uses++;
        }
        if (t->kind != KIND_CALL)
            continue;
        tagCALLSITEINFO *call = t->call;
        if (!call || !call->isProfiled)
            continue;
        tagCALLGRAPHEDGE *edge = PogoCgFindCallGraphCallee(node, Tuple::GetCallFeSym(t));
        tagCALLGRAPHCALLSITE *site = PogoCgFindCallGraphCallSite(edge, call->callSiteId);
        tagINLSAVINGS *savings = InlBenefit(edge->callee, t, func, 1);
        if (savings->params) {
            unsigned i = 0;
            unsigned kept = 0;
            for (; i < savings->params; i++) {
                if (savings->param[i]->saved) {
                    if (i != kept)
                        savings->param[kept] = savings->param[i];
                    kept++;
                }
            }
            savings->params = kept;
        }
        if (!savings->params) {
            tagSYMBOL *callee = edge->callee->symbol;
            if (callee->field_8e != 1 || (callee->field_20 & 0x2000)
                || !(savings->field_14 && tlsContext.tls_eb4c || savings->field_18 && tlsContext.tls_eb48 || savings->field_1c && tlsContext.tls_eb44))
                continue;
        }
        unsigned size = savings->params * sizeof(FoldedParam *) + 0x24;
        site->savings = (tagINLSAVINGS *)getmem(POOL_POGO_SITES, size);
        memcpy(site->savings, savings, size);
    }
    node->derefParams = uses;
}
