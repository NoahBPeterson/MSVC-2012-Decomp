// build: ltcg /Zc:wchar_t-
// Examines a function's tuple stream to build POGO call-graph stats and classify linear/redirector/too-big functions.
#include "accessors.h"

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char pad_00[0xcf];
    unsigned int instrCount_cf; // 0xcf
    unsigned int numParams_d3;  // 0xd3
    char pad_d7[0x25];
    unsigned int flags_fc;      // 0xfc
};
#pragma pack(pop)

struct tagCALLGRAPHEDGE;

struct tagSYMEXT {
    char pad_00[0x62];
    unsigned char byte_62;      // 0x62
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0x0c];
    tagSYMEXT *ext_0c;          // 0x0c
    char pad_10[0x10];
    unsigned int flags_20;      // 0x20
    char pad_24[0x10];
    union {
        unsigned char cls_34;   // 0x34
        struct { unsigned clsBits : 8; unsigned restBits : 24; };
    };
    char pad_38[0x03];
    unsigned int flags_3b;      // 0x3b
    char pad_3f[0x05];
    unsigned int argType_44;    // 0x44
    char pad_48[0x66];
    unsigned int flags_ae;      // 0xae
};
#pragma pack(pop)

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) { bits = other.bits; }
};

#pragma pack(push, 1)
struct tagTUPSYM {
    char pad_00[0x37];
    class Tuple *label_37;      // 0x37
};
#pragma pack(pop)

class Tuple {
public:
    char pad_00[0x04];
    Tuple *next;                // 0x04
    unsigned long opcode;       // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags_d;      // 0x0d
    unsigned char pad_e;        // 0x0e
    unsigned char type_f;       // 0x0f
    char pad_10[0x14];
    tagTUPSYM *sym;             // 0x24
    __int64 imm;                // 0x28
    Tuple *src;                 // 0x30
    char pad_34[0x08];
    Tuple *dst_3c;              // 0x3c
    char pad_40[0x08];
    unsigned short intrinNum;   // 0x48
    static int __fastcall HasBranchLabel(Tuple *t);
    static Tuple *__fastcall FindNextLabelOrInstr(Tuple *t);
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
};

struct tagBLOCK {
    char pad_00[0x1c];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};

struct tagBLOCKLIST {
    tagBLOCK *head;             // 0x00
    tagBLOCK *tail;             // 0x04
};

struct tagFUNC {
    tagSYMBOL *sym;             // 0x00
    tagBLOCK *entry;            // 0x04
    tagBLOCKLIST *blocks;       // 0x08
};

class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    T value;
};

int __fastcall MscNumFormalParameters(tagSYMBOL *sym);
int __fastcall PogoIgnoreCallTuple(Tuple *t);
void __fastcall PogoTupRemoveCallAndArgs(Tuple *t);
tagCALLGRAPHEDGE *__fastcall CgAddCallee(tagCALLGRAPHNODE *node, tagSYMBOL *sym, unsigned int pos);
int __fastcall PogoAlwaysInline(tagSYMBOL *sym);
unsigned int __fastcall CgInstrCountAfterInlining(unsigned int count, tagSYMBOL *sym, unsigned int unused);
int __fastcall PogoMdIntrinIsCall(unsigned short intrin);
int __fastcall CgiIntrinProducesFlow(unsigned short intrin);
int __fastcall PogoMdValueProfileOpcode(Tuple *t);
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);
TupleType __fastcall p2type(unsigned int a, unsigned long b, unsigned short c, unsigned short d);
char *__fastcall und_name_aux(tagSYMBOL *sym, int a2, int a3);
unsigned short *__fastcall und_namew(tagSYMBOL *sym, int a2);
int __cdecl PogoPrint(int code, const char *fmt, ...);
void __cdecl warning(unsigned int level, int code, ...);
void __fastcall CgRemoveCallees(tagCALLGRAPHNODE *node);
void __fastcall PogoCgDontProbe(tagSYMBOL *sym);

extern AccessControlled<int, ValidateNoWorkerWrite> FPogoCodeCoverage;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoAnyVirtualCallees;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

// The thread block; the whole program is one link, so the places in it are constants.
struct ThreadState {
    char pad_00[0xdd24];
    tagSYMBOL *symbol;          // 0xdd24
    char pad_dd28[0x1073c - 0xdd28];
    int profile;                // 0x1073c
};
__declspec(thread) ThreadState tls_0;

// The bodies of these five are matched in other files; the linker needs to see here which registers they leave alone.
__declspec(noinline) int __fastcall PogoMdValueProfileOpcode(Tuple *t)
{
    unsigned op = t->opcode;
    return op >= 0x534 && op <= 0x536;
}
__declspec(noinline) int __fastcall PogoMdIntrinIsCall(unsigned short op)
{
    int opcode = op;
    return opcode == 0xd8 || opcode == 0xdb || opcode == 0x11e || opcode == 0x12b
        || (opcode > 0x150 && opcode <= 0x152);
}
__declspec(noinline) int __fastcall CgiIntrinProducesFlow(unsigned short op)
{
    int x = op;
    return x >= 0xa3 && (x <= 0xa7 || x == 0xaa || x == 0xd8 || (unsigned)(x - 843) <= 4);
}
__declspec(noinline) void __fastcall PogoCgDontProbe(tagSYMBOL *symbol)
{
    if (tls_0.profile == 2)
        tls_0.profile = 0;
    symbol->flags_ae |= 0x900;
}


CHECKED_READ(kind)
CHECKED_READ(next)
CHECKED_READ(cls_34)
CHECKED_READ(dst_3c)
static __forceinline int ClassOf(tagSYMBOL *sym)
{
    int cls = sym->clsBits;
    __assume(sym != 0);
    return cls;
}
static __forceinline unsigned short IntrinOf(Tuple *t)
{
    unsigned short intrin = t->intrinNum;
    __assume(t != 0);
    return intrin;
}

// A conditional branch without a target that does not leave the block.
static __forceinline bool IsNonFlowCondBranch(Tuple *t, unsigned char kind)
{
    if (kind != 0x11 || Read_dst_3c(t) != 0)
        return false;
    unsigned long op = t->opcode;
    if (op == 0x54d)
        return false;
    if (op <= 0x5bb) return true;
    __assume(op != 0);
    if (op >= 0x71d) return true;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline bool IsZeroOfType1e(Tuple *t) { return t->imm == 0 && (t->type_f & 0x1f) == 0x1e; }

static __forceinline int ProducesFlow(Tuple *t, int kind)
{
    if (kind != 0x12) return 0;
    unsigned short intrin = IntrinOf(t);
    if (CgiIntrinProducesFlow(intrin)) return 1;
    return PogoMdIntrinIsCall(intrin);
}

// Bit 15 and bit 12 of the symbol's flags.
static __forceinline unsigned HasNode(tagSYMBOL *sym)
{
    unsigned bit = (sym->flags_3b >> 15) & 1;
    __assume(sym != 0);
    return bit;
}
static __forceinline unsigned IsUnclassified(tagSYMBOL *sym)
{
    unsigned bit = (sym->flags_3b >> 12) & 1;
    __assume(sym != 0);
    return bit;
}
static __forceinline bool CanInlineCallee(tagSYMBOL *sym) { return sym->cls_34 == 4 && HasNode(sym); }
static __forceinline int ProfileMode()
{
    char *state = (char *)&tls_0 + 8;
    __assume(state != 0);
    return *(int *)(state + 0x10734);
}
static __forceinline int EndsBlock(unsigned char kind)
{
    int mask = (1 << kind) & 0xa0000;
    if (!mask) return 0;
    return mask;
}

// Tuples that are not instructions of the function's size.
static __forceinline bool IsUncounted(Tuple *t)
{
    if (t->kind == 0x14)
        return true;
    switch (t->opcode) {
    case 0x514:
    case 0x54d:
    case 0x54e:
    case 0x58d:
        return true;
    case 0x547:
        if (Tuple::HasBranchLabel(t)) {
            Tuple *label = t;
            do {
                label = Tuple::FindNextLabelOrInstr(label);
            } while (label && Read_kind(label) == 0x14);
            if (label && Read_kind(label) == 0x1a && t->src->sym->label_37 == label)
                return true;
        }
        break;
    case 0x52c:
        if ((t->src->kind == 7 && IsZeroOfType1e(t->src))
            || (Read_kind(Read_next(t->src)) == 7 && IsZeroOfType1e(Read_next(t->src))))
            return true;
        break;
    case 0x528: {
        Tuple *label = Tuple::FindNextLabelOrInstr(t);
        if (label && Read_kind(label) == 0x11)
            return true;
        break;
    }
    }
    return false;
}

// @ 0x10208930 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22~,24,25,26,23,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122; conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; conv ?CgInstrCountAfterInlining@@YIIIPAUtagSYMBOL@@I@Z dead=2; prio _t$1 first; reg _t$1 ebx; prio s1269 first; reg _intrin$1#1 edi; reg _intrin$1#2 edx; reg _intrin$1#3 edx; reg s1252 edx; spill _kind$1; ftail L22#3 off; reg t1052 eax; corder _isRedirector$ < _hasFlowOrProfile$; csplit $T3231; corder tv1232 < $T3231 < _canClassify$ < _next$
void __fastcall PogoCgExamineFunc(tagFUNC *func, tagCALLGRAPHNODE *node)
{
    tagSYMBOL *sym = func->sym;
    node->numParams_d3 = MscNumFormalParameters(sym) + 1;

    int isRedirector = 1;
    int hasFlowOrProfile = 0;
    int hasIndirectCall = 0;
    int redirectState = 0;
    unsigned int callCount = 0;
    unsigned int instrCount = 0;
    unsigned int retCount = 0;
    int canClassify = !IsUnclassified(sym);

    Tuple *end = func->blocks->tail->last;
    Tuple *next;
    for (Tuple *t = func->blocks->head->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags_d & 1))
            continue;

        unsigned char kind = t->kind;
        if (!IsUncounted(t))
            instrCount++;

        if (kind == 0xe) {
            if (PogoIgnoreCallTuple(t)) {
                if (tls_0.profile == 2)
                    PogoTupRemoveCallAndArgs(t);
                continue;
            }
            callCount++;
            tagSYMBOL *callee = Tuple::GetCallFeSym(t);
            if (callee) {
                if (ClassOf(callee) == 4 && HasNode(callee)) {
                    CgAddCallee(node, callee, callCount);
                    if (PogoAlwaysInline(callee))
                        instrCount = CgInstrCountAfterInlining(instrCount, callee, 0);
                }
            } else if (ProfileMode() == 2) {
                hasIndirectCall = 1;
            }
            if (isRedirector) {
                if (!callee || callee->cls_34 != 4 || !HasNode(callee) || !PogoAlwaysInline(callee))
                    isRedirector = 0;
            }
            redirectState = redirectState ? 4 : 1;
        } else {
            unsigned short intrin;
            if (kind == 0x12 && (intrin = IntrinOf(t), PogoMdIntrinIsCall(intrin) || CgiIntrinProducesFlow(intrin))) {
                callCount++;
            } else {
                if (t->opcode == 0x549)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\pogocg.c", 0x2f2);
                if (IsNonFlowCondBranch(t, kind))
                    continue;
                if (redirectState != 4) {
                    unsigned long op = t->opcode;
                    if (op == 0x50d || op == 0x524) {
                        retCount++;
                        if (redirectState != 0)
                            redirectState = 4;
                    } else if (kind == 0xf) {
                        redirectState = (redirectState == 1) ? 2 : 4;
                    } else if (EndsBlock(kind)
                        || ProducesFlow(t, kind)
                        || kind == 0x14) {
                        redirectState = 4;
                    }
                }
            }
        }

        if (!hasFlowOrProfile) {
            unsigned char k = t->kind;
            if ((k == 0x11 && !IsNonFlowCondBranch(t, k))
                || t->kind == 0x13 // read again: with k the compiler skips this test after the one for 0x11
                || ProducesFlow(t, k)
                || k == 0x14
                || PogoMdValueProfileOpcode(t)
                || (k == 0xe && !isRedirector)) {
                hasFlowOrProfile = 1;
            }
        }
    }

    (void)p2type(sym->flags_3b & 0x1f, sym->argType_44, 0, 0);

    if (canClassify) {
        if (!hasFlowOrProfile && !FPogoCodeCoverage.value) {
            PogoPrint(0x7f, "INF:\t%s has linear flow\n", und_name_aux(func->sym, 0, 1));
            sym->flags_ae |= 0x20;
            CgRemoveCallees(node);
        } else if ((redirectState == 1 || redirectState == 2)
            && instrCount - retCount <= 5
            && (int)retCount <= MscNumFormalParameters(sym)) {
            PogoPrint(0x7f, "INF:\t%s is a redirector function\n", und_name_aux(func->sym, 0, 1));
            sym->flags_ae |= 0x40;
        }
    }

    node->instrCount_cf = instrCount;
    if (instrCount >= 0xffff) {
        PogoCgDontProbe(sym);
        sym->flags_ae |= 0x80;
        if (tls_0.profile == 1) {
            PogoPrint(0x86, "INF:\t%s won't be profiled (too big)\n", und_name_aux(sym, 0, 1));
            warning(4, 0x3c0, und_namew(tls_0.symbol, 0));
        }
    } else if ((sym->flags_ae & 0x60) == 0x20) {
        PogoCgDontProbe(sym);
    } else if (instrCount > 0x96) {
        PogoPrint(0x86, "INF:\t%s won't be inlined (too big)\n", und_name_aux(sym, 0, 1));
        sym->flags_ae |= 0x100;
    }

    if (hasIndirectCall && !(sym->flags_ae & 0x800))
        FPogoAnyVirtualCallees.value = 1;

    if (!Ltcg.value
        && (sym->flags_3b & 0x1e0) == 0xa0
        && (sym->flags_20 & 0x20)
        && sym->ext_0c->byte_62 == 2) {
        node->flags_fc |= 0x800;
    }
}
