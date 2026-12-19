// build: /Zc:wchar_t-
// Examines a function's tuple stream to build POGO call-graph stats and classify linear/redirector/too-big functions.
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
    unsigned char cls_34;       // 0x34
    char pad_35[0x06];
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

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagSYMBOL *tls_dd24;

static const unsigned short kPogoCgFile[] = L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\pogocg.c";
static const char kInfLinear[] = "INF:\t%s has linear flow\n";
static const char kInfRedirector[] = "INF:\t%s is a redirector function\n";
static const char kInfTooBigProfile[] = "INF:\t%s won't be profiled (too big)\n";
static const char kInfTooBigInline[] = "INF:\t%s won't be inlined (too big)\n";

static __forceinline bool IsNonFlowCondBranch(Tuple *t)
{
    if (t->kind != 0x11 || t->dst_3c != 0)
        return false;
    unsigned long op = t->opcode;
    if (op == 0x54d)
        return false;
    return op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline bool IsZeroIntConstOfType1e(Tuple *t)
{
    return t->kind == 7 && t->imm == 0 && (t->type_f & 0x1f) == 0x1e;
}

// @ 0x10208930 open 85% regalloc: whole body (1,425B vs 1,458B; 436 vs 438 instructions); every callee, string, assert, p2type, warning, flag, and offset matches; only stack-frame layout (0x34 vs 0x3c), ebx/edi swap, and LTCG intrin arg preservation differ
void __fastcall PogoCgExamineFunc(tagFUNC *func, tagCALLGRAPHNODE *node)
{
    tagSYMBOL *sym = func->sym;
    node->numParams_d3 = MscNumFormalParameters(sym) + 1;

    int canClassify = !((sym->flags_3b >> 12) & 1);
    int isRedirector = 1;
    int hasFlowOrProfile = 0;
    int hasIndirectCall = 0;
    int redirectState = 0;
    unsigned int instrCount = 0;
    unsigned int callCount = 0;
    unsigned int retCount = 0;

    Tuple *end = func->blocks->tail->last;
    Tuple *next;
    for (Tuple *t = func->blocks->head->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags_d & 1))
            continue;

        unsigned char kind = t->kind;
        bool skipCount = false;
        if (kind == 0x14) {
            skipCount = true;
        } else {
            unsigned long op = t->opcode;
            if (op == 0x514) {
                skipCount = true;
            } else if (op == 0x528) {
                Tuple *nxt = Tuple::FindNextLabelOrInstr(t);
                if (nxt && nxt->kind == 0x11)
                    skipCount = true;
            } else if (op == 0x52c) {
                if (IsZeroIntConstOfType1e(t->src) || IsZeroIntConstOfType1e(t->src->next))
                    skipCount = true;
            } else if (op == 0x547) {
                if (Tuple::HasBranchLabel(t)) {
                    Tuple *nxt = Tuple::FindNextLabelOrInstr(t);
                    while (nxt && nxt->kind == 0x14)
                        nxt = Tuple::FindNextLabelOrInstr(nxt);
                    if (nxt && nxt->kind == 0x1a && t->src->sym->label_37 == nxt)
                        skipCount = true;
                }
            } else if (op > 0x54c && op <= 0x54e) {
                skipCount = true;
            } else if (op == 0x58d) {
                skipCount = true;
            }
        }
        if (!skipCount)
            instrCount++;

        if (kind == 0xe) {
            if (PogoIgnoreCallTuple(t)) {
                if (tls_1073c == 2)
                    PogoTupRemoveCallAndArgs(t);
                continue;
            }
            callCount++;
            tagSYMBOL *callee = Tuple::GetCallFeSym(t);
            if (callee) {
                if (callee->cls_34 == 4 && ((callee->flags_3b >> 15) & 1)) {
                    CgAddCallee(node, callee, callCount);
                    if (PogoAlwaysInline(callee))
                        instrCount = CgInstrCountAfterInlining(instrCount, callee, 0);
                }
            } else if (tls_1073c == 2) {
                hasIndirectCall = 1;
            }
            if (isRedirector) {
                if (!callee || callee->cls_34 != 4 || !((callee->flags_3b >> 15) & 1) || !PogoAlwaysInline(callee))
                    isRedirector = 0;
            }
            redirectState = redirectState ? 4 : 1;
        } else {
            bool intrinCall = false;
            if (kind == 0x12) {
                unsigned short intrin = t->intrinNum;
                if (PogoMdIntrinIsCall(intrin) || CgiIntrinProducesFlow(intrin)) {
                    callCount++;
                    redirectState = 4;
                    intrinCall = true;
                }
            }
            if (!intrinCall) {
                if (t->opcode == 0x549)
                    assert(kPogoCgFile, 0x2f2);
                if (IsNonFlowCondBranch(t))
                    continue;
                if (redirectState != 4) {
                    unsigned long op = t->opcode;
                    if (op == 0x50d || op == 0x524) {
                        retCount++;
                        if (redirectState != 0)
                            redirectState = 4;
                    } else if (kind == 0xf) {
                        redirectState = (redirectState == 1) ? 2 : 4;
                    } else if (((1 << kind) & 0xa0000) != 0
                        || (kind == 0x12 && (CgiIntrinProducesFlow(t->intrinNum) || PogoMdIntrinIsCall(t->intrinNum)))
                        || kind == 0x14) {
                        redirectState = 4;
                    }
                }
            }
        }

        if (!hasFlowOrProfile) {
            unsigned char k = t->kind;
            if ((k == 0x11 && (t->dst_3c != 0 || !IsNonFlowCondBranch(t)))
                || k == 0x13
                || (k == 0x12 && (CgiIntrinProducesFlow(t->intrinNum) || PogoMdIntrinIsCall(t->intrinNum)))
                || k == 0x14
                || PogoMdValueProfileOpcode(t)
                || (k == 0xe && !isRedirector)) {
                hasFlowOrProfile = 1;
            }
        }
    }

    (void)p2type(sym->argType_44, sym->flags_3b & 0x1f, 0, 0);

    if (canClassify) {
        if (!hasFlowOrProfile && !FPogoCodeCoverage.value) {
            PogoPrint(0x7f, kInfLinear, und_name_aux(func->sym, 0, 1));
            sym->flags_ae |= 0x20;
            CgRemoveCallees(node);
        } else if ((redirectState == 1 || redirectState == 2)
            && instrCount - retCount <= 5
            && (int)retCount <= MscNumFormalParameters(sym)) {
            PogoPrint(0x7f, kInfRedirector, und_name_aux(func->sym, 0, 1));
            sym->flags_ae |= 0x40;
        }
    }

    node->instrCount_cf = instrCount;
    if (instrCount >= 0xffff) {
        PogoCgDontProbe(sym);
        sym->flags_ae |= 0x80;
        if (tls_1073c == 1) {
            PogoPrint(0x86, kInfTooBigProfile, und_name_aux(sym, 0, 1));
            warning(4, 0x3c0, und_namew(tls_dd24, 0));
        }
    } else if ((sym->flags_ae & 0x60) == 0x20) {
        PogoCgDontProbe(sym);
    } else if (instrCount > 0x96) {
        PogoPrint(0x86, kInfTooBigInline, und_name_aux(sym, 0, 1));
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
