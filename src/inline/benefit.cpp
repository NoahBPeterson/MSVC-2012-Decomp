// build: ltcg
// What inlining one call would save, for the inliner's cost model (InlCallGraphDecision) and for the
// profile's call graph: the call and its argument set-up, constant arguments that decide compares in the
// callee, code and data addresses passed, a result compared with a constant, and pure callees already inlined.
#include "accessors.h"
#include "context.h"

CHECKED_READ(sym)
CHECKED_READ(stores)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, Ltcg;

struct tagSYMBOL;
struct tagPARAMCMP;
typedef tagPARAMCMP CMPARR[];
class Tuple;

struct tagCONSTPARAMINFO {
    unsigned char param;            // 1-based number of a parameter that whole-program analysis found constant
    char field_1[23];
};

struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char pad_4[8];
    tagCALLGRAPHNODE *target;       // +0xc
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *sym;                 // +4
    tagSYMBOL *alias;               // +8
    tagCALLGRAPHEDGE *callees;      // +0xc
    char pad_10[0x10];
    CMPARR *cmps;                   // +0x20  the callee's compares of a parameter with a constant
    char pad_24[4];
    tagCONSTPARAMINFO *constants;   // +0x28
    char pad_2c[0xe9 - 0x2c];
    unsigned short topCmps;         // +0xe9  compares at the top level of cmps
    unsigned short numCmps;         // +0xeb  all of them
    unsigned short stores;          // +0xed  constant stores through the first parameter
    char pad_ef[0xfc - 0xef];
    unsigned char flags;            // +0xfc  0x80: the result is worth comparing
};

struct tagSYMBOL {
    char pad_0[0x20];
    unsigned flags;                 // +0x20
    char pad_24[0x10];
    unsigned char kind;             // +0x34
    char pad_35[6];
    unsigned attributes;            // +0x3b
    char pad_3f[0x19];
    tagCALLGRAPHNODE *entry;        // +0x58
    char pad_5c[0x31];
    unsigned char flags_8d;         // +0x8d  1: pure; 8 (a function): a dynamic initializer
};
#pragma pack(pop)

struct tagFUNC { tagSYMBOL *symbol; };

struct tagSYM {
    char pad_0[8];
    unsigned char kind;             // +8; 5: a parameter
    char pad_9[0xf];
    Tuple *def;                     // +0x18  the single definition
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +4
    int opcode;                     // +8
    unsigned char kind;             // +0xc
    char pad_d[0x17];
    tagSYM *sym;                    // +0x24
    char pad_28[8];
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34

    static Tuple *__fastcall FindUse(Tuple *t, Tuple **leaf);
    static tagSYMBOL *__fastcall GetFeSym(Tuple *t);
    static int __fastcall QueryCallSsrSideEffect(tagSYMBOL *s);
};

// Leaf kinds: 1 and 2 carry a symbol, 3 is a data address, 4 a code address, 7 and 8 constants. The original keeps
// each masked bit as a value (an and, not a test; as in ncolor/combine.cpp), so the tests return it.
static __forceinline int HasSym(Tuple *t)
{
    unsigned char kind = t->kind;
    unsigned mask = (1u << kind) & 6;
    return mask;
}
static __forceinline int IsConst(Tuple *t)
{
    unsigned char kind = t->kind;
    unsigned mask = (1u << kind) & 0x180;
    return mask;
}
static __forceinline int IsAddr(Tuple *t)
{
    unsigned char kind = t->kind;
    unsigned mask = (1u << kind) & 0x18;
    return mask;
}

// The function's own storage: a temporary (kind 8) or a frame symbol (kinds 3 to 6) that is not a parameter (5).
static __forceinline int IsOwnStorage(tagSYM *s)
{
    return s->kind == 8 || (s->kind == 4 || s->kind == 5 || s->kind == 3 || s->kind == 6) && s->kind != 5;
}

struct tagINLSAVINGS {
    unsigned long foldBytes;        // 0x00  callee code a constant argument or result compare folds away
    unsigned long numCmps;          // 0x04  compares a constant argument decides
    int callsInlinedPure;           // 0x08  the callee calls a pure function already inlined here
    unsigned long callBytes;        // 0x0c  the call and its argument set-up
    unsigned long loopCmps;         // 0x10  of those compares, the ones in loops
    unsigned long codeAddrArgs;     // 0x14
    unsigned long dataAddrArgs;     // 0x18
    unsigned long constArgs;        // 0x1c
    unsigned long pureCodeAddrArgs; // 0x20  code addresses of functions without side effects
    tagPARAMCMP *cmps[1];           // 0x24  the decided compares, numCmps of them
};

struct PureFunctionNode {
    PureFunctionNode *next;
    tagSYMBOL *sym;
};

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

char *__fastcall getmem(unsigned pool, unsigned size);
int __fastcall InlExtractFuncSize(tagCALLGRAPHNODE *node);

// A stand-in for the body in src/wpautl/entries.cpp; it shows c2 what the link knew: the function leaves ecx and edx
// alone, so InlBenefit keeps the symbol in ecx across the call.
__declspec(noinline) int __fastcall WpaEntryMightBeTrackable(tagSYMBOL *sym)
{
    return sym && sym->kind == 4 && (sym->attributes & 0x8000) && !(sym->flags & 0x2400);
}

// The body is in src/wpautl too; the original inlines it into the argument loop (WpaEntryIsTrackable with it) and
// calls it in the profile's loop.
__forceinline int __fastcall WpaWpaParamIsConst(unsigned param, tagSYMBOL *sym, unsigned char *index)
{
    if (PogoMasterFlag.value == 1 || !Ltcg.value || !WpaEntryMightBeTrackable(sym) || param == 0xff)
        return 0;
    unsigned char i;
    tagCONSTPARAMINFO *table = sym->entry ? sym->entry->constants : 0;
    if (table) {
        i = 0;
        while (table[i].param != param && table[i].param)
            ++i;
        if (table[i].param == param) {
            *index = i;
            return 1;
        }
    }
    return 0;
}

void __fastcall InlBenefitForScope(CMPARR *cmps, unsigned long n, Tuple *consts[], tagINLSAVINGS *sav,
                                   unsigned long size);

// @ 0x10109c00 forced speed off; inline ?WpaWpaParamIsConst@@YIHIPAUtagSYMBOL@@PAE@Z#1 no; counts entry=1000 fill bi@53.0=0:0:0 L18#1=1/3 L19#1=9/1 L22#1=9/1 L24#1=97/3 L24#2=9/1 L26#1=999/1 L28#1=1/0 L31#1=95/5 L37#1=98/2 L41#1=83/17 L43#1=64/36 L45#1=1/99 L48#1=93/7 L49#1=6/4 L53#1=6/4 L56#1=85/15 L65#1=94/6 L69#1=7/3 L71#1=1/0 L85#1=3/7 L87#1=7/3 L87#2=1/99 L89#1=9/1; prio __tls_array$1 last; reg t911 bl; reg t912 ecx; cse L30#1 off; cse L36#2 off; cse L45#6 off; cse L45#9 off; cse L45#12 off; cse L45#15 off; cse L45#18 off; cse L24#2 off; order 36 3 < 1; lines docs/forced/10109c00.txt
tagINLSAVINGS *__fastcall InlBenefit(tagCALLGRAPHNODE *node, Tuple *call, tagFUNC *func, int pogo)
{
    Tuple *consts[256];
    unsigned char index;
    int param = 0;
    int nargs = 0;
    int haveConst = 0;
    unsigned long size = InlExtractFuncSize(node);
    tagSYMBOL *sym = Read_sym(node);
    tagINLSAVINGS *sav = (tagINLSAVINGS *)getmem(8, node->numCmps * 4 + 0x24);
    sav->callBytes = 1;
    sav->foldBytes = 0;
    sav->numCmps = 0;
    sav->loopCmps = 0;
    sav->codeAddrArgs = 0;
    sav->dataAddrArgs = 0;
    sav->constArgs = 0;
    sav->callsInlinedPure = 0;
    for (Tuple *arg = call->src->next; arg; arg = arg->next) {
        if (!HasSym(arg))
            continue;
        tagSYM *argSym = Read_sym(arg);
        if (!argSym->def)
            continue;
        if (argSym->def->opcode != 0x50d && argSym->def->opcode != 0x524)
            continue;
        if (param >= 0xfe)
            continue;
        if (pogo) {
            while (WpaWpaParamIsConst(param + 1, sym, &index))
                param++;
        } else if (WpaWpaParamIsConst(param + 1, sym, &index)) {
            consts[param + 1] = 0;
            param++;
            continue;
        }
        Tuple *value = argSym->def->src;
        if (value->kind == 4) {
            sav->codeAddrArgs++;
            if (!Tuple::QueryCallSsrSideEffect(Tuple::GetFeSym(value)))
                sav->pureCodeAddrArgs++;
        } else if (IsConst(value)) {
            sav->constArgs++;
        } else if (IsAddr(value)) {
            sav->dataAddrArgs++;
            if (Read_sym(value) && IsOwnStorage(Read_sym(value)))
                sav->dataAddrArgs++;
        }
        if (nargs > 4) {
            if (IsConst(value) || IsAddr(value))
                sav->callBytes += State()->tls_eb38;
            else
                sav->callBytes += State()->tls_eb34;
        } else if (nargs % 2) {
            sav->callBytes += State()->tls_eb34;
        }
        if (value->kind == 7) {
            consts[param + 1] = value;
            haveConst = 1;
        } else {
            consts[param + 1] = 0;
        }
        nargs++;
        param++;
    }
    if (tlsContext.func->symbol->flags_8d & 8) {
        unsigned short stores = Read_stores(node);
        sav->callBytes += stores ? (unsigned short)(stores * size / 0xfffe) : 0;
    }
    if (haveConst)
        InlBenefitForScope(node->cmps, node->topCmps, consts, sav, size);
    if (node->flags & 0x80) {
        Tuple *dst = call->dst;
        if (dst && HasSym(dst) && Read_sym(dst)->def) {
            Tuple *leaf;
            Tuple *use = Tuple::FindUse(call, &leaf);
            if (use->opcode == 0x53d) {
                Tuple *other = use->src;
                if (other == leaf)
                    other = other->next;
                if ((1u << other->kind) & 0x180)  // a constant; the original has a plain test here
                    sav->foldBytes += tlsContext.tls_eb5c;
            }
        }
    }
    for (tagCALLGRAPHEDGE *e = node->callees; e; e = e->next) {
        tagSYMBOL *s = e->target->sym;
        if (!Tuple::QueryCallSsrSideEffect(s) && (s->flags_8d & 1)) {
            for (PureFunctionNode *p = ((PureFunctionNode *&)tlsContext.tls_eba4); p; p = p->next) {
                if (Read_sym(p) == s) {
                    sav->callsInlinedPure = 1;
                    return sav;
                }
            }
        }
    }
    return sav;
}
