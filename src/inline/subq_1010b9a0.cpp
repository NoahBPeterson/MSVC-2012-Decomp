// build: ltcg /Ob1
// ConsiderCandidate (inline.obj): decides whether one call is put in line, and does it.
// InDPStubProcessing and LinReleaseInlineeLineNumber have their bodies here because ConsiderCandidate relies on the
// registers and the argument that they leave alone.
extern "C" void _ReadWriteBarrier(void);        // makes the line be read again after its first store
#pragma intrinsic(_ReadWriteBarrier)
struct tagFUNC;
struct tagTUPLELIST;

struct tagMOD {
    char field_0[0x394];
    unsigned flags_394;             // 0x394
    unsigned flags_398;             // 0x398
};

struct tagSYMBOL {
    char field_0[4];
    const char *name;               // 0x04
    tagMOD *module;                 // 0x08
    char field_c[0x5c - 0xc];
    unsigned inlineFlags;           // 0x5c
    char field_60[0xdc - 0x60];
    unsigned char field_dc;         // 0xdc: added to the caller's count when flags_398 has 2
};

struct SymInfo {
    char field_0[4];
    tagSYMBOL *symbol;              // 0x04
};
struct tagSYM {
    char field_0[0xc];
    SymInfo *info;                  // 0x0c
};

class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 0x04
    char field_8[4];
    unsigned char kind;             // 0x0c
    char field_d[0x20 - 0xd];
    unsigned short line;            // 0x20
    char field_22[2];
    union {
        tagSYM *sym;                // 0x24
        tagSYMBOL *symbol;
    };
    char field_28[8];
    Tuple *src;                     // 0x30
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
};
struct tagBLOCKS {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCKS *blocks;              // 0x08
    char field_c[0x48 - 0xc];
    int baseLine;                   // 0x48
    char field_4c[0xe4 - 0x4c];
    unsigned flags_e4;              // 0xe4
};

struct tagCANDIDATES {
    tagCANDIDATES *next;            // 0x00
    Tuple *call;                    // 0x04
    char field_8[0x1c - 8];
    unsigned flags;                 // 0x1c: 1 in a handler, 4 in a loop, 8 in a catch block, 0x10 only partly
};

struct tagLINERANGE {
    tagLINERANGE *next;             // 0x00
    char field_4[4];
    int first;                      // 0x08
    int last;                       // 0x0c
    char field_10[0x10];
    tagCANDIDATES *candidate;       // 0x20
};

struct DpContext {
    char field_0[0x5c];
    unsigned field_5c;
};

struct ThreadState {
    char field_0[0x850];
    tagMOD *module;                 // 0x850
    char field_854[0xdcb0 - 0x854];
    int absoluteLine;               // 0xdcb0
    char field_dcb4[8];
    int line;                       // 0xdcbc
    char field_dcc0[0xdd24 - 0xdcc0];
    DpContext *dpContext;           // 0xdd24
    char field_dd28[0x11538 - 0xdd28];
    tagLINERANGE *freeRanges;       // 0x11538
    tagLINERANGE *firstRange;       // 0x1153c
    tagLINERANGE *currentRange;     // 0x11540
    int field_11544;
    unsigned long virtualLine;      // 0x11548
    unsigned short *fileName;       // 0x1154c
    char field_11550[4];
    tagCANDIDATES *candidate;       // 0x11554
};
// Defined here, not extern: the linked image then has it at offset 0, as the original has.
__declspec(thread) ThreadState tls_0;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> InlineLog;

// Accessors with an assertion: every test reads the field again (docs/codegen.md, "Reading fields").
static __forceinline unsigned Flags(tagCANDIDATES *cand) { __assume(cand != 0); return cand->flags; }
static __forceinline unsigned Flags(tagFUNC *func) { __assume(func != 0); return func->flags_e4; }

extern "C" __declspec(dllimport) int __cdecl printf(const char *, ...);

int ShouldInlineCallTuple(tagCANDIDATES *, tagFUNC *, int, int, long, unsigned char, __int64);
Tuple *GetCandidateInsertionPoint(Tuple *, tagFUNC *, int *);
tagFUNC *GetInlinee(tagCANDIDATES *, tagFUNC *, long *, int, int, int, int);
int ShouldInlineInlinee(tagFUNC *, tagFUNC *, Tuple *, Tuple *, long *, int, int);
tagLINERANGE *LinVirtualToLineRange(unsigned long);
void MergeInlineeLexicalScope(tagFUNC *, Tuple *, int);
int InlineInlinee(tagFUNC *, tagFUNC *, Tuple *, Tuple *, Tuple *, int, int, tagTUPLELIST **);
bool LinSetInlineeLineNumber(tagFUNC *, tagCANDIDATES *, unsigned long);
void RemoveBESyms(tagFUNC *, int);
bool SSGetEEAlwaysPartialInline(tagSYMBOL *);

static __forceinline unsigned short LineOf(Tuple *t) { unsigned short line = t->line; __assume(t != 0); return line; }
static __forceinline tagMOD *Module() { tagMOD *module = tls_0.module; __assume(module != 0); return module; }

// Is a stub for a data-parallel region being compiled? (src/p2dpc/stubprocessing.cpp)
__declspec(noinline) int InDPStubProcessing()
{
    DpContext *ctx = tls_0.dpContext;
    if (ctx && (ctx->field_5c & 0x8000000))
        return 1;
    return 0;
}

// Takes back the line numbers of an inlinee that was not used (src/vlines/releaseinlinee.cpp).
__declspec(noinline) void LinReleaseInlineeLineNumber(tagFUNC *, unsigned long line, unsigned short *filename)
{
    tagLINERANGE *range = LinVirtualToLineRange(line);
    if (range)
        range->next = 0;
    else
        tls_0.freeRanges = 0;
    tls_0.firstRange = range;
    tls_0.currentRange = range;
    tls_0.fileName = filename;
    tls_0.field_11544 = 1;
    tls_0.virtualLine = line;
    tls_0.candidate = 0;
}

// @ 0x1010b9a0 open 91% regalloc: whole body, but field_dc is read from the inlinee (tagFUNC +0xdc, esi in the cold piece at 0x102a3f93), not from callee; written that way the plain build falls to 86%, as inlinee then takes a register for good. That source with ShouldInlineCallTuple dead=6, InlineInlinee dead=5, frame align pad, speed off and a guessed profile (all give-up arms and option tests 100/1, L63#1 and L70#1 1/0, bi@73.0=0:0:0) has the original's instructions and cold blocks but for the registers of the thread block, callee and cand before the first call, the stack slots and the join of the two give-up paths
int ConsiderCandidate(tagCANDIDATES *cand, tagFUNC *func, int depth, int b, long *savings, unsigned char *count,
                      int options, int f, __int64 g, tagTUPLELIST **removed)
{
    Tuple *call = cand->call;
    tls_0.line = LineOf(call);
    _ReadWriteBarrier();
    unsigned short line0 = LineOf(call);
    if (line0)
        tls_0.absoluteLine = line0 + func->baseLine;

    tagSYMBOL *callee = call->src->kind == 4 ? call->src->symbol : call->src->sym->info->symbol;
    tagMOD *module = Module();
    if ((!InDPStubProcessing() && module != callee->module && (callee->inlineFlags & 0x300)
         && ((callee->module->flags_394 ^ module->flags_394) & 0x2000))
        || !ShouldInlineCallTuple(cand, func, depth, b, *savings, *count, g)) {
        if (!SSGetEEAlwaysPartialInline(callee))
            return 0;
        cand->flags |= 0x10;
    }

    int where;
    Tuple *insertion = GetCandidateInsertionPoint(call, func, &where);
    if (!insertion)
        return 0;

    unsigned long line = tls_0.virtualLine;
    unsigned short *fileName = tls_0.fileName;
    tls_0.candidate = cand;
    tagFUNC *inlinee = GetInlinee(cand, func, savings, depth, f, options, where);
    if (!inlinee)
        return 0;

    Tuple *entry = inlinee->blocks->first->first->next;
    while (entry && entry->kind != 0x17)
        entry = entry->next;

    if (Flags(func) & 0x4000000)
        options |= 1;
    if (Flags(func) & 4)
        options |= 0x10;
    if (Flags(cand) & 4)
        options |= 2;
    if (Flags(cand) & 1)
        options |= 4;
    if (Flags(cand) & 8)
        options |= 8;

    if (!ShouldInlineInlinee(inlinee, func, entry, call, savings, where, options)) {
        LinReleaseInlineeLineNumber(inlinee, line, fileName);
        RemoveBESyms(inlinee, depth);
        return 0;
    }

    int lines = 0;
    for (tagLINERANGE *range = LinVirtualToLineRange(line + 1); range && range->candidate == cand; range = range->next)
        lines += range->last - range->first;
    MergeInlineeLexicalScope(inlinee, call, lines);

    if (!InlineInlinee(inlinee, func, entry, insertion, call, where, options, removed)) {
        LinReleaseInlineeLineNumber(inlinee, line, fileName);
        RemoveBESyms(inlinee, depth);
        return 0;
    }

    if (tls_0.module->flags_398 & 2) {
        unsigned total = callee->field_dc + *count;
        *count = (unsigned char)(total < 0xffffffff ? total : 0xffffffff);
    }
    if (!LinSetInlineeLineNumber(inlinee, cand, line) && !InDPStubProcessing())
        LinReleaseInlineeLineNumber(inlinee, line, fileName);

    if (InlineLog.value) {
        for (int i = 0; i < depth; ++i)
            printf("  ");
        printf("[%d]%s \n", depth, callee->name);
    }
    return 1;
}
