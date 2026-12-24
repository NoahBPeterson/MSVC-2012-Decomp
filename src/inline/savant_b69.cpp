// inline.obj: the per-candidate checks and bookkeeping done before a callee is inlined, the walk over an inlinee's
// tuples, and the driver that copies one in.
// Offsets are read off 17.00.61030.

#include <intrin.h>
#include "accessors.h"

// One member of Tuple that tuple.h does not declare yet, added by its own declaration line (as invariantargs.cpp does).
#define QuerySideEffect(arg) QuerySideEffect(arg); static int QueryCallSsrSideEffect(tagSYMBOL *)
#include "tuple.h"
#undef QuerySideEffect

CHECKED_READ(field_1c)

struct tagSYMBOL;
struct tagSYM;
struct tagFUNC;
struct tagCANDIDATES;
struct tagINL_WARNING;

// ---- layouts ----
struct tagARC {
    tagARC *next;                                   // 0x0
    char pad_4[0x20];
    int number;                                     // 0x24
};
struct tagBLOCK {
    tagBLOCK *next;                                 // 0x0
    char pad_4[8];
    tagARC *arcs;                                   // 0xc
    char pad_10[0xc];
    Tuple *firstTuple;                              // 0x1c
    Tuple *lastTuple;                               // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *firstBlock;                          // 0x0
    tagBLOCK *lastBlock;                           // 0x4
};
#pragma pack(push, 1)
struct CallGraphNode {
    char pad_0[0xcf];
    unsigned instrCount;                            // 0xcf
};
#pragma pack(pop)
struct tagSYMBOL {
    int field_0;
    const char *name;                               // 0x4
    char pad_8[0x20];
    int field_28;                                   // 0x28
    char pad_2c[0x2c];
    CallGraphNode *node;                            // 0x58
    unsigned field_5c;                              // 0x5c
    char pad_60[0x2d];
    unsigned char field_8d;                         // 0x8d
};
struct tagSYM {
    char pad_0[0xc];
    tagSYM *field_c;                                // 0xc
    char pad_10[0x5c - 0x10];
    unsigned field_5c;                              // 0x5c
};
struct tagFUNC {
    tagSYMBOL *sym;                                 // 0x0
    int field_4;
    tagFLOWGRAPH *flowGraph;                        // 0x8
    char pad_c[0x48 - 0xc];
    int field_48;                                   // 0x48
    char pad_4c[0xdc - 0x4c];
    unsigned char field_dc;                         // 0xdc
    char pad_dd[0xe4 - 0xdd];
    unsigned field_e4;                              // 0xe4
    unsigned field_e8;                              // 0xe8
};
struct tagCANDIDATES {
    tagCANDIDATES *next;                            // 0x0
    Tuple *field_4;                                 // 0x4
    unsigned char field_8;                          // 0x8
    char pad_9[7];
    unsigned __int64 field_10;                       // 0x10
    unsigned char field_18;                         // 0x18
    char pad_19[3];
    unsigned field_1c;                              // 0x1c
};
struct InlTlsSub {
    char pad_0[0x398];
    unsigned char field_398;                        // 0x398
};
struct ThreadState {
    char pad_0[0x850];
    InlTlsSub *field_850;                           // 0x850
    char pad_854[0x858 - 0x854];
    void *field_858[0x400];                         // 0x858  hash buckets
    char pad_1858[0xdb14 - 0x1858];
    Tuple *field_db14;                              // 0xdb14
    Tuple *field_db18;                              // 0xdb18
    char pad_db1c[0xdb28 - 0xdb1c];
    Tuple *field_db28;                              // 0xdb28
    char pad_db2c[0xdb4c - 0xdb2c];
    Tuple *field_db4c;                              // 0xdb4c
    char pad_db50[0xdc4c - 0xdb50];
    int field_dc4c;                                 // 0xdc4c
    char pad_dc50[0xdcb0 - 0xdc50];
    int field_dcb0;                                 // 0xdcb0
    char pad_dcb4[0xdcbc - 0xdcb4];
    int field_dcbc;                                 // 0xdcbc
    char pad_dcc0[0xdcf4 - 0xdcc0];
    int optimizing;                                 // 0xdcf4
    char pad_dcf8[0xead8 - 0xdcf8];
    int field_ead8;                                 // 0xead8
    int field_eadc;                                 // 0xeadc
    char pad_eae0[0xeba0 - 0xeae0];
    int field_eba0;                                 // 0xeba0
    int field_eba4;                                 // 0xeba4
    tagINL_WARNING *warningHead;                    // 0xeba8
    tagINL_WARNING **warningTail;                   // 0xebac
    int field_ebb0;                                 // 0xebb0
    int pogoEdited;                                 // 0xebb4
    char pad_ebb8[0x1073c - 0xebb8];
    int pogoPhase;                                  // 0x1073c
    char pad_10740[0x123f4 - 0x10740];
    int inlining;                                   // 0x123f4
    char pad_123f8[0x12418 - 0x123f8];
    unsigned field_12418;                           // 0x12418
};
extern __declspec(thread) ThreadState tls_0;

extern char g_1001695c[];
extern char g_10028198[];
extern char g_100281ac[];
extern char g_100281bc[];
extern char g_100281e0[];

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value_;
public:
    __forceinline operator T() const { return value_; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

void __fastcall MscRVOProcessFunc(tagFUNC *);
void __fastcall MscRVOCleanup(tagFUNC *);
tagSYM *__fastcall EntryHasReturnUDT(Tuple *);
int __fastcall NumActualAddresses(tagFUNC *, Tuple *, Tuple *);
long __fastcall DoInline(tagFUNC *, int, long, int, unsigned __int64);
int __fastcall NumCanSubstituteActualAddresses(Tuple *, int);
void __fastcall SubstituteActualAddresses(Tuple *, int);
void __fastcall precanon_CxxEH(tagFUNC *, int, int);
void __fastcall CxxEH_canons(tagFUNC *, int);
void __fastcall postprocess_CxxEH(tagFUNC *, int);
tagFUNC *__fastcall PtInlGetInlinee(tagFUNC *, Tuple *);
int __fastcall MscCheckAsm(tagFUNC *);
void __fastcall PogoInlineWarn(tagFUNC *, Tuple *, char *);
int __fastcall WvmCanInlineFunc(tagFUNC *);
int __fastcall WvmContainsSecurityCheckedCall(tagFUNC *);
int __fastcall OmpTransform(tagFUNC *);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *);
int __fastcall PogoCreateCallSite(tagFUNC *, Tuple *, tagFUNC *);
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);
int __fastcall InlAllocaRelatedChecks(tagFUNC *, tagSYMBOL *, int, int, int);

static __forceinline tagSYMBOL *CalleeOf(Tuple *call)
{
    Tuple *target = call->src;
    if (target->kind == 4)
        return (tagSYMBOL *)target->field_24;
    return *(tagSYMBOL **)((char *)((tagSYM *)target->field_24)->field_c + 4);
}

CHECKED_READ(pogoPhase)
static __forceinline unsigned FlagsOf(tagFUNC *func)
{
    unsigned flags = func->field_e4;
    __assume(func != 0);
    return flags;
}

// @ 0x100951f0 forced 0,19,20,21,2,1,3,5,7,9,11,13,15,16,17,36,37,25,29,32,39,45,46,58,49,51,52,53,28,50,73,10,33,64,72,66,67,68,80,81,38,59,60,84,85,27,12,47,48,65,86/4,6,8,14,22,23,55,56,57,82,87,88,83,24,54,18,35,26,42,43,44,77,78,79,30,31,34,61,62,74,63,75,76,40,41,69,70,71; lines docs/forced/100951f0.txt
int __fastcall PrepareInlinee(tagFUNC *func, tagFUNC *inlinee, tagCANDIDATES *cand, long *budget,
                              int depth, int divisor, int options, int d)
{
    int flags = options;                            // the original stores it only where a flag is added
    Tuple *entry = func->flowGraph->firstBlock->firstTuple->next;
    while (entry && entry->kind != 0x17)
        entry = entry->next;

    Tuple *call = cand->field_4;
    tagSYMBOL *callee = CalleeOf(call);

    if (inlinee->field_e4 & 0x4000000)
        flags |= 1;
    if (inlinee->field_e4 & 4)
        flags |= 0x10;
    if (Read_field_1c(cand) & 4)
        flags |= 2;
    if (Read_field_1c(cand) & 1)
        flags |= 4;
    if (Read_field_1c(cand) & 8)
        flags |= 8;

    unsigned funcFlags = FlagsOf(func);
    if ((funcFlags & 0x40) && tls_0.optimizing) {
        if (MscCheckAsm(func) && !(cand->field_1c & 0x10)) {
            if (tls_0.pogoPhase == 2)
                PogoInlineWarn(inlinee, call, g_10028198);
            return 0;
        }
        funcFlags = func->field_e4;
    }

    if (!(Read_field_1c(cand) & 0x10)) {
        if ((flags & 0x10) && (funcFlags & 2))
            return 0;
        if (!InlAllocaRelatedChecks(func, callee, (funcFlags >> 12) & 1, d, flags))
            return 0;
    }

    if (tls_0.field_850->field_398 & 2) {
        if (!WvmCanInlineFunc(func))
            return 0;
        if (tls_0.inlining && (cand->field_1c & 2)) {
            if (WvmContainsSecurityCheckedCall(func) || (tls_0.field_12418 & 0x3000))
                return 0;
        }
    }

    if (func->field_e8 & 0x800000) {
        if (func->field_e8 & 0x1000000)
            return 0;
        OmpTransform(func);
    }

    MscRVOProcessFunc(func);
    MscRVOCleanup(func);

    if (func->field_e4 & 0x1800000) {
        if (inlinee->field_e4 & 0x4000000) {
            unsigned candFlags = cand->field_1c;
            if (!(candFlags & 0x10)) {
                if (!SSGetEEAlwaysPartialInline(func->sym)) {
                    if (tls_0.pogoPhase == 2)
                        PogoInlineWarn(inlinee, call, g_100281ac);
                    return 0;
                }
                cand->field_1c = candFlags | 0x10;
            }
        }
        precanon_CxxEH(func, 1, (cand->field_1c >> 4) & 1);
        // Not set without the flag: the original copies unset values then.
        Tuple *saved_db4c;
        Tuple *saved_db28;
        Tuple *list;
        if (cand->field_1c & 0x10) {
            saved_db4c = tls_0.field_db4c;
            saved_db28 = tls_0.field_db28;
            tls_0.field_db4c = 0;
            list = Tuple::MakeBlock();
            tls_0.field_db14 = list;
            Tuple *last = Tuple::MakeBlock();
            list->next = last;
            last->prev = list;
        }
        CxxEH_canons(func, 1);
        postprocess_CxxEH(func, 1);
        if (cand->field_1c & 0x10) {
            tls_0.field_db4c = saved_db4c;
            tls_0.field_db28 = saved_db28;
            while (list) {
                Tuple *next = list->next;
                Tuple::Free(list);
                list = next;
            }
            tls_0.field_db14 = tls_0.field_db18;
        }
    }

    if (Read_pogoPhase(&tls_0) == 2) {
        if (!PogoCreateCallSite(inlinee, call, func))
            return 0;
        if (tls_0.pogoPhase == 0)
            tls_0.pogoEdited = 1;
    } else if (Read_pogoPhase(&tls_0) == 1) {
        CallGraphNode *node = func->sym->node;
        char *name = und_name_aux(func->sym, 0, 1);
        PogoPrint(0x7f, g_100281bc, name, node->instrCount);
        PogoPrint(0x7f, g_100281e0, und_name_aux(inlinee->sym, 0, 1));
    }

    // The flag is tested again after the call, which can clear it.
    if (cand->field_1c & 0x10)
        PtInlGetInlinee(func, call);
    if (!(cand->field_1c & 0x10)) {
        int returnsUDT = EntryHasReturnUDT(entry) != 0;
        if ((func->field_e4 & 0xa00000) && returnsUDT) {
            if (!NoCodeGenPass && tls_0.pogoPhase == 2)
                PogoInlineWarn(inlinee, call, g_1001695c);
            return 0;
        }
    }

    int n = NumActualAddresses(func, entry, call);
    if (n > 0 && NumCanSubstituteActualAddresses(entry, n) > 0)
        SubstituteActualAddresses(entry, depth);

    long r = DoInline(func, cand->field_18 + depth, *budget / divisor, flags, cand->field_10);
    tls_0.field_ead8 = r;
    if (!(callee->field_5c & 0x2000)) {
        *budget -= r;
        tls_0.field_eadc += r;
    }
    return 1;
}

// ExamineInlinee walks the body of a function that is about to be expanded and finds out which actual arguments can
// still stand directly where the formals are used, and how the function returns.
struct tagARGMAP;
struct InlSym {
    char field_0[8];
    unsigned char kind;                             // 0x8: 3 temporary, 5 formal
    char field_9[3];
    InlSym *base;                                   // 0xc
    char field_10[8];
    Tuple *definition;                              // 0x18
    int field_1c;                                   // 0x1c
    char field_20[8];
    int field_28;                                   // 0x28
    char field_2c[8];
    tagARGMAP *argMap;                              // 0x34: of a formal
};
// One formal, and what the call passes for it.
struct tagARGMAP {
    tagARGMAP *next;                                // 0x0
    char field_4[8];
    Tuple *substitute;                              // 0xc: the expression that replaces the formal, if any
};
struct OutlinedBlock {
    char field_0[0x1c];
    Tuple *firstTuple;                              // 0x1c
};
struct OutlinedGraph {
    OutlinedBlock *firstBlock;                      // 0x0
};
struct OutlinedFunc {
    char field_0[8];
    OutlinedGraph *flowGraph;                       // 0x8
};
struct OutlinedInfo {
    char field_0[0x34];
    OutlinedFunc *func;                             // 0x34
};
struct OutlinedCall {
    int field_0;
    OutlinedInfo *info;                             // 0x4
};

CHECKED_READ(kind)
CHECKED_READ(definition)
CHECKED_READ(substitute)
static __forceinline InlSym *SymOf(Tuple *leaf)
{
    InlSym *sym = (InlSym *)leaf->sym;
    __assume(leaf != 0);
    return sym;
}
int InstrKills(Tuple *t, Tuple *leaf);
int RecursiveInstrKills(Tuple *t, Tuple *leaf);
int SduTreeQuerySideEffect(Tuple *t);
int SduTreeQuerySideEffect2(Tuple *t);
int ExpressionIsTooExpensive(Tuple *t);

// The bits of a leaf's kind in a set of them, as a mask that is tested. (`Place` numbers the places that call an
// inlined helper, so that each one can have its own profile counts.)
template<int Place> static __forceinline unsigned KindMask(Tuple *leaf, unsigned kinds)
{
    unsigned mask = (1u << Read_kind(leaf)) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}
template<int Place> static __forceinline int IsInteger(const TupleType &type)
{
    unsigned mask = (1u << ((type.bits >> 12) & 0x1f)) & 0x1e;
    __assume(mask <= 0x1e);
    return mask != 0;
}
template<int Place> static __forceinline void CountSubstitutes(tagARGMAP *map, int &count)
{
    for (tagARGMAP *arg = map; arg; arg = arg->next)
        if (arg->substitute)
            ++count;
}
static __forceinline void DropSubstitute(tagARGMAP *arg, int &count)
{
    Tuple::Free(arg->substitute);
    --count;
    arg->substitute = 0;
}
// Whether evaluating the substitute later than the call would be seen.
static __forceinline int HasSideEffect(Tuple *t)
{
    if (Tuple::QuerySideEffectHelper(t, 1))
        return 1;
    if (!KindMask<1>(t, 0xffe)) {
        for (Tuple *src = t->src; src; src = src->next)
            if (SduTreeQuerySideEffect2(src))
                return 1;
        return 0;
    }
    if (KindMask<2>(t, 6) && Read_definition(SymOf(t)))
        return SduTreeQuerySideEffect(Read_definition(SymOf(t)));
    if (t->kind == 6 && t->src && KindMask<3>(t->src, 6) && Read_definition(SymOf(t->src)))
        return SduTreeQuerySideEffect(Read_definition(SymOf(t->src)));
    return 0;
}

// @ 0x100bb180 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,42,43,21,22,23,24,25,26,27,132,28,29,30,31,47,48,49,50,51,32,33,34,35,36,37,38,39,40,20,69,94,45,46,52,53,79,54,55,56,57,58,59,60,61,62,63,64,44,65,66,67,68,77,78,95,96,110,80,81,121,72,73,74,75,76,120,82,83,117,118,136,119,84,85,86,70,71,88,89,90,91,100,101,92,102,97,98,99,103,104,105,106,107,108,109,123,124,126,112,113,114,115,116,127/128,129,130,131,87,133,134,135,93,137,125,138,122,139,140,141,111,143,144,145,146,147,142,148,149,150,41,151,152; frame align pad; counts entry=45363000 fill L14#1=1072499000/324732000 L145#1=942843000/129656000 L151#1=1351868000/45363000 L152#1=0/45363000 L160#1=45112000/251000 L15#1=287637000/37095000 L19#1=287637000/0 L21#1=287473000/164000 L27#1=287343000/130000 L34#1=4892000/319838000 @51=0 @52=319838000 L36#1=589086000/31452000 L147#1=99029000/30627000 L17#1=188000/36907000 L59#1=1545000/587541000 L59#2=393552000/193989000 L62#3=275700000/17336000 @49=319838000 @50=300700000 @163=182437000 @164=137401000 @235=533000 @236=319305000 L88#1=385694000/87773000 L122#1=389230000/26937000 L128#1=383077000/33090000 @233=319305000 @234=154162000 L139#1=324730000/0 L59#3=131350000/62639000 L69#1=113636000/23765000 L75#1=120022000/17263000 @161=137401000 @162=0 L88#2=30473000/57300000 L89#1=57016000/284000 L93#1=55314000/1702000 L96#1=46774000/8540000 L100#1=55314000/0 L106#1=0/46000 L106#2=46000/0 L119#1=1309000/54005000 L128#2=31248000/1842000 L128#3=1680000/162000 L132#1=162000/0 L132#3=0/0 L122#2=26883000/54000 L122#3=54000/0 L122#4=0/0 L123#1=0/0 L125#1=0/0 L69#2=23649000/116000 L70#1=12000/104000 L72#1=3000/101000 L75#2=17263000/0 L76#1=0/0 L76#2=0/0 L78#1=0/0 L62#1=78000/456113000 L116#1=44746000/10508000 L116#2=1295000/9213000 L116#3=0/9213000 L116#4=8137000/1076000 L116#5=1076000/0 L62#4=17334000/2000 L96#2=8540000/0 L112#2=0/14000 L132#5=0/0 L45#1=24829000/826000 L50#2=15021000/9808000 L54#1=38655000/390000 L41#1=334050000/329000 v@1=2:24024000,4:334379000,6:25655000,7:205028000 L50#1=0/24829000 L112#1=0/14000 L62#2=163077000/293036000 L132#2=0/0 L132#4=0/0 L104#1=55268000/46000 L111#1=55254000/14000; prio s1771 68; reg t1520#1 ecx; lines docs/forced/100bb180.txt
int ExamineInlinee(Tuple *entry, tagARGMAP *map, Tuple **returnTuple)
{
    int returns = 0;
    Tuple *outer = 0;
    int count = 0;
    int labelsAfterReturn = 0;
    Tuple *firstReturn = 0;
    int labels = 0;
    int nested = 0;
    Tuple *t = entry;

    CountSubstitutes<1>(map, count);

    for (;;) {
        if (t->flags & 1) {
            if (t->opcode == 0x528) {
                ++returns;
                if (!firstReturn)
                    firstReturn = t;
            } else if (t->opcode == 0x555) {
                nested = 1;
            } else if (t->opcode == 0x579) {
                Tuple *unused;
                ExamineInlinee(((OutlinedCall *)t->field_3c)->info->func->flowGraph->firstBlock->firstTuple, map,
                               &unused);
                count = 0;
                CountSubstitutes<2>(map, count);
            } else if (t->opcode == 0x58d) {
                Tuple *unused;
                ExamineInlinee(t->inlineList, map, &unused);
                count = 0;
                CountSubstitutes<3>(map, count);
            }

            if (count > 0) {
                for (tagARGMAP *arg = map; arg; arg = arg->next) {
                    if (!arg->substitute)
                        continue;
                    Tuple *leaf = arg->substitute;
                    switch (leaf->kind) {
                    case 2:
                        if (InstrKills(t, leaf))
                            DropSubstitute(arg, count);
                        break;
                    case 6:
                        if (InstrKills(t, leaf)) {
                            DropSubstitute(arg, count);
                            break;
                        }
                        leaf = arg->substitute->src;
                        if (!KindMask<5>(leaf, 6) || !SymOf(leaf)->definition)
                            break;
                        // its address is an expression: fall through
                    case 1:
                        if (RecursiveInstrKills(t, leaf))
                            DropSubstitute(arg, count);
                        break;
                    }
                    Tuple *left = arg->substitute;
                    if (left && (labels > 0 || left->ud_link)) {
                        if (HasSideEffect(left) ||
                            (KindMask<6>(arg->substitute, 6) && SymOf(arg->substitute)->definition &&
                             ExpressionIsTooExpensive(arg->substitute)))
                            DropSubstitute(arg, count);
                    }
                }

                // A formal that is written cannot be replaced.
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if (dst->kind == 2 && SymOf(dst)->kind == 5) {
                        if (SymOf(dst)->base->field_1c) {
                            tagARGMAP *arg = SymOf(dst)->base->argMap;
                            if (arg->substitute)
                                DropSubstitute(arg, count);
                        }
                    } else if (dst->kind == 6 && (dst->operandFlags & 0x100)) {
                        if (KindOf(dst->src) == 2 && SymOf(dst->src)->kind == 5) {
                            tagARGMAP *arg = SymOf(dst->src)->base->argMap;
                            if (arg->substitute) {
                                Tuple::Free(arg->substitute);
                                arg->substitute = 0;
                                --count;
                            }
                        }
                    }
                }

                for (Tuple *src = t->src; src; src = src->next) {
                    if (src->kind == 2 && SymOf(src)->kind == 5) {
                        if (!SymOf(src)->base->field_1c)
                            continue;
                        tagARGMAP *arg = SymOf(src)->base->argMap;
                        Tuple *value = arg->substitute;
                        if (!value)
                            continue;
                        int bit7 = (src->operandFlags >> 7) & 1;
                        if (bit7 && value->kind == 4) {
                            DropSubstitute(arg, count);
                            continue;
                        }
                        if (src->operandFlags & 0x100) {
                            arg->substitute = 0;
                            continue;
                        }
                        if (KindMask<7>(value, 0x180)) {
                            if (IsInteger<1>(src->type) != IsInteger<2>(Read_substitute(arg)->type) ||
                                SymOf(src)->field_28) {
                                Tuple::Free(Read_substitute(arg));
                                arg->substitute = 0;
                                --count;
                            }
                        } else if (KindMask<8>(value, 0x18)) {
                            if (!IsInteger<3>(src->type) || ((unsigned short)src->type.bits & 0xfff) != 4)
                                DropSubstitute(arg, count);
                        } else {
                            unsigned char kind = KindOf(arg->substitute);
                            if (kind != 2 && (value->ud_link || SymOf(src)->field_28 || (bit7 && kind == 6)))
                                DropSubstitute(arg, count);
                        }
                        if (arg->substitute)
                            arg->substitute->ud_link = (Tuple *)1;
                    } else if (src->kind == 6 && (src->operandFlags & 0x100) && src->src->kind == 2 &&
                               SymOf(src->src)->kind == 5) {
                        if (SymOf(src->src)->base->field_1c) {
                            tagARGMAP *arg = SymOf(src->src)->base->argMap;
                            if (arg->substitute)
                                DropSubstitute(arg, count);
                        }
                    } else if (src->kind == 3 && SymOf(src)->kind == 5 && SymOf(src)->base->field_1c) {
                        tagARGMAP *arg = SymOf(src)->base->argMap;
                        Tuple *value = arg->substitute;
                        if (value && ((KindMask<4>(arg->substitute, 6) && SymOf(arg->substitute)->kind == 3) ||
                                      KindMask<9>(value, 0x180) || value->kind == 6))
                            DropSubstitute(arg, count);
                    }
                }
            }

            // Go through the code that is already in line here, then on behind it.
            if (nested) {
                nested = 0;
                outer = t->next;
                t = t->inlineList;
                continue;
            }
        } else if (t->kind == 0x1a) {
            ++labels;
            if (firstReturn)
                ++labelsAfterReturn;
        }
        t = t->next;
        if (!t) {
            if (!outer)
                break;
            t = outer;
            outer = 0;
        }
    }

    *returnTuple = firstReturn;
    if (labelsAfterReturn > 1)
        ++returns;
    return returns;
}

CHECKED_READ(line)
CHECKED_READ(field_4)

// ---- DoInline: copy one candidate's code into the caller ----
char *__fastcall getmem(unsigned, unsigned);

struct HashEntry {
    HashEntry *next;                                // 0x0
    tagSYMBOL *sym;                                 // 0x4
    void *field_8;                                  // 0x8
    unsigned char expanding : 1;                    // 0xc
    char pad_d[0xb];
};
// The front-end symbol map at 0x858, with the lookup that FESYMMAP::GetEntry is.
struct SymbolMap {
    HashEntry *buckets[0x400];

    __forceinline HashEntry *GetEntry(tagSYMBOL *sym, bool insert)
    {
        unsigned bucket = sym->field_28 & 0x3ff;
        HashEntry *entry = buckets[bucket];
        while (entry) {
            if (entry->sym == sym)
                break;
            entry = entry->next;
        }
        if (!entry && insert) {
            entry = (HashEntry *)getmem(0, sizeof(HashEntry));
            entry->sym = sym;
            entry->next = buckets[bucket];
            buckets[bucket] = entry;
        }
        return entry;
    }
    __forceinline int GetIsExpanding(tagSYMBOL *sym)
    {
        HashEntry *entry = GetEntry(sym, false);
        return entry ? entry->expanding : 0;
    }
    __forceinline void SetIsExpanding(tagSYMBOL *sym, int value)
    {
        GetEntry(sym, true)->expanding = value;
    }
};
struct tagINL_WARNING {
    tagINL_WARNING *next;                           // 0x0
    char pad_4[8];
};
struct tagTUPLELIST {
    Tuple *first;                                   // 0x0
};

enum LG_OPTIONS { LG_MINIMAL = 0 };
enum tagMEMPOOL { MEMPOOL_6 = 6 };

void __fastcall InlCollectCallRegPres(tagBLOCK *, Tuple *, unsigned char);
void __fastcall FgFreeExistingGraph(tagFUNC *);
void __fastcall FgBuildBasicBlocks(tagFUNC *);
void __fastcall FgAddAllArcs(tagFUNC *);
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
int __fastcall FgNumberArcs(tagFUNC *);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);
void __fastcall LgBuildLoopGraphMinimal(tagFUNC *, LG_OPTIONS);
void __fastcall FgWeightGraph(tagFUNC *, tagARC **, int);
void __fastcall freemem(tagMEMPOOL);
// noalias: linked as a whole program, the original knows that the call keeps no pointer to its count.
__declspec(noalias) tagCANDIDATES *__fastcall GetInlineCandidates(tagFUNC *, int *, int, int, tagTUPLELIST **);
unsigned char __fastcall WvmComputeRegisterPressure(tagFUNC *,
    void (__fastcall *)(tagBLOCK *, Tuple *, unsigned char), unsigned char, int);
void __fastcall InlMemorizeCandidateRegPres(tagFUNC *, tagCANDIDATES *);
unsigned char __fastcall WvmComputeMaxLifeTimes(tagFUNC *);
int __fastcall ConsiderCandidate(tagCANDIDATES *, tagFUNC *, int, int, long *, unsigned char *, int, int,
                                 __int64, tagTUPLELIST **);
void __fastcall InlAddToLocalInlinedPureFunctionList(tagSYMBOL *);
void __fastcall InlCreateWarning(unsigned, int, tagSYMBOL *);
void __fastcall InlFreeAllWarnings(tagINL_WARNING *, tagINL_WARNING **);
void __fastcall WarnForFailedInline(tagSYMBOL *, Tuple *);
unsigned __int64 __fastcall ApproxMulDiv(unsigned __int64, unsigned __int64, unsigned __int64);
int __fastcall SSGetIsExpanding(tagSYMBOL *);


#define SYMBOLS (*(SymbolMap *)tls_0.field_858)

static __forceinline void ResetWarnings(ThreadState *state)
{
    state->warningHead = 0;
    __assume(state != 0);
    state->warningTail = &state->warningHead;
}
// @ 0x1010b440 forced 0,29,30,64,66,67,68,69,70,71,2,3,4,5,6,7,8,9,10,34,35,74,12,15,16,17,18,19,20,21,22,23,24,25,76,77,80,81,82,83,84,42,43,45,47,48,50,51,26,27,28,61,39,40,41,72,78,49,44,87,88,62,63,52,53,54,55,56,57,58,59,60,86,46,1,85,31,32,33,73,37,38,11/65,13,75,14,36,79; lines docs/forced/1010b440.txt
long __fastcall DoInline(tagFUNC *func, int a, long budget, int flags, unsigned __int64 count)
{
    unsigned char pressure = 0;
    int first = 0;
    tagTUPLELIST *tupleList = 0;
    long before = budget;
    int graph;

    if (tls_0.optimizing && tls_0.pogoPhase != 1) {
        FgFreeExistingGraph(func);
        tls_0.field_dc4c = 1;
        FgBuildBasicBlocks(func);
        FgAddAllArcs(func);
        if (tls_0.pogoPhase == 2)
            PogoFgAnnotateFlowGraph(func);
        FgNumberBlocksHelper(func->flowGraph, func->sym, 1);
        FgNumberArcs(func);
        FgFindDominatorsGraph(func->flowGraph);
        LgBuildLoopGraphMinimal(func, LG_MINIMAL);
        FgNumberBlocksHelper(func->flowGraph, func->sym, 1);
        int n = FgNumberArcs(func);
        tagARC **arcs = (tagARC **)getmem(6, n * sizeof(tagARC *));
        for (tagBLOCK *blk = func->flowGraph->firstBlock; blk; blk = blk->next)
            for (tagARC *arc = blk->arcs; arc; arc = arc->next)
                arcs[arc->number] = arc;
        FgWeightGraph(func, arcs, 0);
        freemem(MEMPOOL_6);
        graph = 1;
    } else {
        graph = 0;
    }

    int expanding = SYMBOLS.GetIsExpanding(func->sym);
    SYMBOLS.SetIsExpanding(func->sym, 1);
    if (expanding && tls_0.field_eba0 == 0) {
        first = 1;
        tls_0.field_eba0 = a;
    }
    tls_0.field_eba4 = 0;

    int left;
    tagCANDIDATES *cand = GetInlineCandidates(func, &left, (flags & 1) || (func->field_e4 & 0x4000000), graph,
                                              &tupleList);
    if (tls_0.field_850->field_398 & 2) {
        if (cand) {
            WvmComputeRegisterPressure(func, InlCollectCallRegPres, 0, 0);
            InlMemorizeCandidateRegPres(func, cand);
        }
        pressure = func->field_dc = WvmComputeMaxLifeTimes(func);
    }

    if (cand) {
        int remaining = left;
        do {
            tagSYMBOL *callee = CalleeOf(cand->field_4);
            tagINL_WARNING *warnings = tls_0.warningHead;
            tagINL_WARNING **warningTail = tls_0.warningTail;
            ResetWarnings(&tls_0);
            tls_0.field_dcbc = Read_field_4(cand)->line;
            if (Read_line(Read_field_4(cand)))
                tls_0.field_dcb0 = Read_line(Read_field_4(cand)) + func->field_48;

            if (graph && (count > 100000000 || SYMBOLS.GetIsExpanding(callee))) {
                unsigned __int64 old = cand->field_10;
                cand->field_10 = ApproxMulDiv(count, old, old);
                if (SSGetIsExpanding(callee) && old <= cand->field_10)
                    cand->field_10 = old >> 1;
            }

            if (ConsiderCandidate(cand, func, a, cand->field_8, &budget, &pressure, flags, remaining, count, &tupleList)) {
                _interlockedbittestandset((long *)&callee->field_8d, 0);
                tagINL_WARNING **newTail = tls_0.warningTail;
                tagINL_WARNING *newWarnings = tls_0.warningHead;
                tls_0.warningHead = warnings;
                tls_0.warningTail = warningTail;
                if (newWarnings) {
                    *warningTail = newWarnings;
                    tls_0.warningTail = newTail;
                }
                if (!(callee->field_5c & 0x2080))
                    InlCreateWarning(6, 0x2c7, callee);
                if (!Tuple::QueryCallSsrSideEffect(callee))
                    InlAddToLocalInlinedPureFunctionList(callee);
            } else {
                InlFreeAllWarnings(warnings, warningTail);
                WarnForFailedInline(callee, cand->field_4);
            }
            cand = cand->next;
            --remaining;
        } while (cand);
    }

    if (!expanding)
        SYMBOLS.SetIsExpanding(func->sym, 0);
    else if (first)
        tls_0.field_eba0 = 0;
    return before - budget;
}
