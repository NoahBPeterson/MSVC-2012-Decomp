// build: /Zc:wchar_t-
// MSIL procedure reading and byte-to-tuple decoding (msil.obj).
#include "wvm_opcodes.h"
struct tagCILMETASCOPE;
struct tagFUNC;
struct tagMOD;
struct tagSYMBOL;
class Tuple;
enum tagMEMPOOL { MP_DEFAULT };
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 31; }
    TupleType(unsigned b) : bits(b) {}
    TupleType(const TupleType &t) : bits(t.bits) {}
};
struct ExceptionInfo {
    unsigned field_0;                                // 0x0
    tagSYMBOL *symbol;                               // 0x4
    char pad[0x14];
};
#pragma pack(push, 1)
struct BranchInfo {
    char pad[0x37];
    Tuple *target;                                   // 0x37
};
#pragma pack(pop)
struct tagSYM {
    char pad[0x38];
    unsigned flags;                                  // 0x38
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_e[2];
    TupleType type;
    int field_14;
    Tuple *prev;
    char pad_1c[8];
    union { tagSYM *sym; BranchInfo *branchInfo; };                                     // 0x24
    int value;                                       // 0x28
    int field_2c;
    Tuple *src, *dst;
    int field_38;
    ExceptionInfo *info;                             // 0x3c

    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakePragma(unsigned long);
    static Tuple *MakeTmpReg(TupleType);
    static void AppendTmpregDst(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeInstr(unsigned long, TupleType, InsertFn, Tuple *);
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void ReplaceBranchTarget(Tuple *, Tuple *, int);
    static void ChangeToAddress(Tuple *);
    static void Free(Tuple *);
    void set_isGcPtrRef(unsigned char);
};
struct Block {
    char pad[0x1c];
    Tuple *first, *last;                             // 0x1c, 0x20
};
struct Blocks { Block *first, *last; };
struct tagFUNC {
    char pad[8];
    Blocks *blocks;                                  // 0x8
    char pad_c[0x3c];
    unsigned lineBase;                               // 0x48
    char pad_4c[0x98];
    unsigned flags, flags2;                          // 0xe4, 0xe8
};
struct tagLABELOFFSETLIST {
    tagLABELOFFSETLIST *next;
    Tuple *label;
    unsigned offset;
};
struct tag_TARGETFIXUPLIST {
    tag_TARGETFIXUPLIST *next;
    Tuple *stack;
    unsigned offset;
};
struct tagCOMEHMARKER {
    unsigned offset;
    unsigned field_4;
    union { int kind; Tuple *handler; };
    unsigned long token;
};
struct COMLINEINFO {
    const unsigned short *name;
    unsigned field_4;
    unsigned offset;
    unsigned long line;
};
struct tagFILELIST {
    char pad[8];
    unsigned short *name;
    unsigned field_c;
};

typedef Tuple *(__fastcall *OperandReader)(tagCILMETASCOPE *, unsigned char **, unsigned *);
extern OperandReader g_100211c8[];
extern const unsigned g_100217e0[225];
extern const unsigned g_10021758[33];
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered;
extern TupleType g_103fa180, g_103fa184, g_103fa188, g_103fa18c, g_103fa190, g_103fa194;
extern TupleType g_103fa198, g_103fa19c, g_103fa1a0, g_103fa1a4, g_103fa1a8;
// The thread's state, which starts at 8 in the thread's block. The comments give offsets in the block.
struct ThreadState {
    char field_0[0xdc98];
    TupleType pointerType;                           // 0xdca0
    char field_dc9c[0xc];
    unsigned lineNumber;                             // 0xdcb0
    char field_dcac[8];
    unsigned lineOffset;                             // 0xdcbc
    char field_dcb8[0x10];
    tagFUNC *func;                                   // 0xdcd0
    char field_dccc[0x4ce0];
    int hasPragma;                                   // 0x129b4
};
extern __declspec(thread) ThreadState tls_8;

__declspec(noreturn) void assert(const unsigned short *, int);
char *getmem(unsigned, unsigned);
unsigned short *pwcsdup(const unsigned short *, int);
unsigned long LinSetFilename(tagFILELIST *);
unsigned long LinSetLinenum(unsigned long);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
tagSYMBOL *funcnewlabel(tagFUNC *);
tagSYMBOL *MSILMakeSsrFromToken(tagCILMETASCOPE *, unsigned long);
tagLABELOFFSETLIST *MSILBuildLabelOffsetList(tagCILMETASCOPE *, tagFUNC *, unsigned char *, unsigned);
void MSILFixMkRefAny(tagFUNC *);
int MSILLeaveTargetToSameEHScope(int, unsigned, unsigned, unsigned long, unsigned long, tagCOMEHMARKER *);
int MSILLeaveTargetToStartOfParentTry(int, unsigned, unsigned, unsigned long, unsigned long, tagCOMEHMARKER *);
Tuple *MSILLoweredBranch(unsigned long, Tuple *, Tuple *, unsigned, tagLABELOFFSETLIST *);
Tuple *MSILLoweredCall(unsigned long, tagCILMETASCOPE *, Tuple *, Tuple *, tagFUNC *);
Tuple *MSILLoweredUnary(unsigned long, Tuple *, Tuple *, int);
Tuple *MSILLoweredSwitch(Tuple *, Tuple *, tagFUNC *, unsigned, tagLABELOFFSETLIST *);
Tuple *MSILLoweredLoadStoreAddr(unsigned long, Tuple *, Tuple *);
Tuple *MSILDup(Tuple *);
Tuple *MSILLoadNull(Tuple *);
Tuple *MSILArglist(Tuple *, Tuple *);
Tuple *MSILCkfinite(Tuple *, Tuple *);
Tuple *MSILJmpI(Tuple *, Tuple *);
Tuple *MSILLengthenOpr(Tuple *, Tuple *);
Tuple *MSILLoadLen(Tuple *, Tuple *);
Tuple *MSILLocAlloc(Tuple *, Tuple *);
Tuple *MSILPop(Tuple *, Tuple *);
Tuple *MSILRefAnyType(Tuple *, Tuple *);
Tuple *MSILBox(Tuple *, Tuple *, Tuple *);
Tuple *MSILCast(Tuple *, Tuple *, Tuple *);
Tuple *MSILCpObj(Tuple *, Tuple *, Tuple *);
Tuple *MSILInitObj(Tuple *, Tuple *, Tuple *);
Tuple *MSILIsInst(Tuple *, Tuple *, Tuple *);
Tuple *MSILLoadElemA(Tuple *, Tuple *, Tuple *);
Tuple *MSILLoadStr(Tuple *, Tuple *, Tuple *);
Tuple *MSILLoadSym(Tuple *, Tuple *, Tuple *);
Tuple *MSILLoadToken(Tuple *, Tuple *, Tuple *);
Tuple *MSILLoadVirtFunc(Tuple *, Tuple *, Tuple *);
Tuple *MSILMakeRefAny(Tuple *, Tuple *, Tuple *);
Tuple *MSILNewArr(Tuple *, Tuple *, Tuple *);
Tuple *MSILRefAnyVal(Tuple *, Tuple *, Tuple *);
Tuple *MSILSizeof(Tuple *, Tuple *, Tuple *);
Tuple *MSILStoreObj(Tuple *, Tuple *, Tuple *);
Tuple *MSILStoreSym(Tuple *, Tuple *, Tuple *);
Tuple *MSILUnbox(Tuple *, Tuple *, Tuple *);
Tuple *MSILLoadField(tagCILMETASCOPE *, Tuple *, Tuple *, Tuple *);
Tuple *MSILLoadFieldA(tagCILMETASCOPE *, Tuple *, Tuple *, Tuple *);
Tuple *MSILLoadObj(tagCILMETASCOPE *, Tuple *, Tuple *, Tuple *);
Tuple *MSILStoreField(tagCILMETASCOPE *, Tuple *, Tuple *, Tuple *);
Tuple *MSILStoreStaticField(tagCILMETASCOPE *, Tuple *, Tuple *, Tuple *);
Tuple *MSILLoadStaticField(tagCILMETASCOPE *, Tuple *, Tuple *);
Tuple *MSILNewObj(tagCILMETASCOPE *, Tuple *, Tuple *, Tuple *, tagFUNC *);
Tuple *MSILBinaryOp(Tuple *, unsigned long, Tuple *, int, int);
Tuple *MSILUnaryOp(Tuple *, unsigned long, Tuple *, int, int);
Tuple *MSILBoolBranch(Tuple *, unsigned char, Tuple *, Tuple *, unsigned, tagLABELOFFSETLIST *, tag_TARGETFIXUPLIST **);
Tuple *MSILCondBranch(Tuple *, unsigned char, Tuple *, Tuple *, unsigned, tagLABELOFFSETLIST *, tag_TARGETFIXUPLIST **, int);
Tuple *MSILCall(tagCILMETASCOPE *, Tuple *, Tuple *, Tuple *, int, int, int, tagFUNC *, int);
Tuple *MSILCmp(Tuple *, unsigned char, Tuple *, int, tagFUNC *);
Tuple *MSILConv(Tuple *, TupleType, Tuple *, int, int, tagFUNC *);
Tuple *MSILCpblk(Tuple *, Tuple *, unsigned char *, int *);
Tuple *MSILInitblk(Tuple *, Tuple *, unsigned char *, int *);
Tuple *MSILExceptSrc(Tuple *, unsigned long, Tuple *);
Tuple *MSILHandleNonEmptyStack(Tuple *, unsigned, tag_TARGETFIXUPLIST **, Tuple *);
Tuple *MSILAddrToIndir(Tuple *, TupleType, unsigned char *, int *, Tuple *);
Tuple *MSILLoadElem(Tuple *, TupleType, Tuple *, int);
Tuple *MSILStoreElem(Tuple *, TupleType, Tuple *, int);
Tuple *MSILReturn(Tuple *, Tuple *, tagFUNC *);
Tuple *MSILShift(Tuple *, unsigned long, Tuple *, int);
Tuple *MSILStoreIndir(Tuple *, TupleType, Tuple *, unsigned char *, int *, int);
Tuple *MSILSwitch(Tuple *, Tuple *, Tuple *, tagFUNC *, unsigned, tagLABELOFFSETLIST *);
void MSILBranch(Tuple *, Tuple *, unsigned, tagLABELOFFSETLIST *);
void MSILJmp(Tuple *, Tuple *);

// Small readers. The original reads these fields from memory again at a use, or into another register than a read written
// out in place would get.
static __forceinline unsigned OpcodeOf(Tuple *t) { auto &opcode = t->opcode; return opcode; }
static __forceinline Tuple *PrevOf(Tuple *t) { return t->prev; }
static __forceinline unsigned char KindOf(Tuple *t) { return t->kind; }
static __forceinline int ValueOf(Tuple *t) { return t->value; }
static __forceinline Tuple *DstOf(Tuple *t) { return t->dst; }
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state;
}

// Does this tuple stay in front of a label? So does all that is no exception tuple, and what ends a region.
static __forceinline bool StaysBeforeLabel(Tuple *t)
{
    if (KindOf(t) != 0x14)
        return true;
    return OpcodeOf(t) == 0x57f || OpcodeOf(t) == 0x56e || OpcodeOf(t) == 0x56f || OpcodeOf(t) == 0x584
        || OpcodeOf(t) == 0x585;
}

// The place for a label at `where`: in front of the exception tuples that stand there. The test in a function of its own
// keeps the loop as the original has it, with the test only at its top.
static __forceinline Tuple *PlaceForLabel(Tuple *where)
{
    for (;;) {
        Tuple *before = PrevOf(where);
        if (StaysBeforeLabel(before))
            return where;
        where = before;
    }
}

// Reads the MSIL of a function, `count` bytes, into tuples: the exception markers and line numbers that belong to an
// offset first, then the instruction there. With MSILLowered each instruction becomes one tuple; else `stack` holds the
// operand stack.
// The `conv` lines name arguments that the original does not pass, since the callee does not read them. For most of them
// the type says which value it is; the two zeros of MSILUnaryOp are a guess.
// @ 0x101fa890 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,48,49,50,47,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,131,127,126,128,129,130,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,196,197,198,199,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,240,241,242,243,244,245,246,247,248,249,250,251,252,253,254,255,256,257,258,259,260,261,262,263,264,265,266,267,268,269,270,271,272,273,274,275,276,277,278,279,280,281,282,283,284,285,286,287,288,289,290,291,292,293,294,295,296,297,298,299,300,301,302,303,304,305,306,307,308,309,310,311,312,313,314,315,316,317,318,319,320,321,322,323,324,325,326,327,328,329,330,331,332,333,334,335,336,337,338,339,340,341,342,343,344,345,346,347,348,349,350,351,352,353,354,355,356,357,358,359,360,361,362,363,364,365,366,367,368,369,370,371; conv ?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z dead=2; conv ?MSILCall@@YIPAVTuple@@PAUtagCILMETASCOPE@@PAV1@11HHHPAUtagFUNC@@H@Z dead=7; conv ?MSILConv@@YIPAVTuple@@PAV1@VTupleType@@0HHPAUtagFUNC@@@Z dead=5; conv ?MSILLeaveTargetToStartOfParentTry@@YIHHIIKKPAUtagCOMEHMARKER@@@Z dead=3; conv ?MSILLoadFieldA@@YIPAVTuple@@PAUtagCILMETASCOPE@@PAV1@11@Z dead=0; conv ?MSILLoweredCall@@YIPAVTuple@@KPAUtagCILMETASCOPE@@PAV1@1PAUtagFUNC@@@Z dead=4; conv ?MSILLoweredSwitch@@YIPAVTuple@@PAV1@0PAUtagFUNC@@IPAUtagLABELOFFSETLIST@@@Z dead=2; conv ?MSILNewObj@@YIPAVTuple@@PAUtagCILMETASCOPE@@PAV1@11PAUtagFUNC@@@Z dead=4; conv ?MSILUnaryOp@@YIPAVTuple@@PAV1@K0HH@Z dead=3,4
void __fastcall MSILBytesToTuples(tagCILMETASCOPE *scope, tagFUNC *func, unsigned char *bytes, unsigned int count,
                                  unsigned long nMarkers, tagCOMEHMARKER *markers, COMLINEINFO *lines, unsigned int lineCount)
{
    int depth = 0, pending = 0;
    const unsigned short *filename = 0;
    unsigned long line = -1, processed = 0;
    tagLABELOFFSETLIST *label = MSILBuildLabelOffsetList(scope, func, bytes, count);
    tagLABELOFFSETLIST *labels = label;
    if (nMarkers) {
        int handlers = 0;
        for (unsigned long i = 0; i < nMarkers; ++i) {
            switch (markers[i].kind) {
            case 3:
                handlers = 1;
                // fall through
            case 1: case 2:
                i = nMarkers;                        // the first marker of these kinds decides: stop
            }
        }
        unsigned begin, end, catchOp, finish;
        if (handlers) {
            func->flags2 |= 2;
            func->flags |= 0x800000;
            begin = 0x57d;
            end = 0x57f;
            catchOp = 0x586;
            finish = 0x58b;
        } else {
            func->flags |= 0x4000000;
            begin = 0x56d;
            end = 0x56e;
            catchOp = 0x56f;
            finish = 0x58a;
        }
        for (unsigned long i = 0; i < nMarkers; ++i) {
            tagCOMEHMARKER &m = markers[i];
            switch (m.kind) {
            case 0: m.handler = Tuple::MakeExcept(begin, g_103fa184); break;
            case 1: m.handler = Tuple::MakeExcept(0x573, g_103fa184); break;
            case 2: m.handler = Tuple::MakeExcept(0x571, g_103fa184); break;
            case 3: m.handler = Tuple::MakeExcept(0x57e, g_103fa184); break;
            case 4: m.handler = Tuple::MakeExcept(catchOp, g_103fa184); break;
            case 6: m.handler = Tuple::MakeExcept(finish, g_103fa184); break;
            case 5: m.handler = Tuple::MakeExcept(0x588, State()->pointerType); break;
            case 7: m.handler = Tuple::MakeExcept(end, g_103fa184); break;
            case 8: m.handler = Tuple::MakePragma(0x5b6); break;
            default: __assume(0); // All nine marker kinds are handled.
            }
        }
    }

    // The order of these is the original's: its stores to `fixups` and `alignment` stand between the reads for `where`.
    unsigned initial = count;
    tls_8.func = func;
    Tuple *stack = 0;
    int prefix = 0;
    unsigned offset = 0;
    Block *last = func->blocks->last;
    tag_TARGETFIXUPLIST *fixups = 0;
    Tuple *tail = last->last;
    unsigned char alignment = 0xff;
    Tuple *where = tail->prev->prev;
    int fixRefs = 0;
    for (;;) {
        while (nMarkers && markers->offset <= initial - count) {
            if (!(func->flags & 0x4000000) && markers->handler->opcode != 0x5b6) {
                // With the call written into the assignment the pointers get other registers.
                ExceptionInfo *info = (ExceptionInfo *)getmem(0, sizeof(ExceptionInfo));
                markers->handler->info = info;
            }
            switch (markers->handler->opcode) {
            case 0x56d: case 0x57d: ++depth; break;
            case 0x56e: case 0x57f: --depth; break;
            case 0x5b6:
                ++pending;
                tls_8.hasPragma = 1;
                break;
            case 0x588:
                if (MSILLowered.value) {
                    markers->handler = Tuple::MakeInstr(0x6c1, g_103fa180, 0, 0);
                } else {
                    Tuple *tmp = Tuple::MakeTmpReg(g_103fa184);
                    tmp->sym->flags |= 2;
                    Tuple::AppendTmpregDst(markers->handler, tmp);
                    Tuple *copy = Tuple::Copy(DstOf(markers->handler), MP_DEFAULT);
                    copy->prev = stack;
                    stack = copy;
                }
                break;
            case 0x57e:
                if (pending > 0) {
                    Tuple::InsertBefore(where, Tuple::MakePragma(0x5b7));
                    --pending;
                }
                markers->handler->info->field_0 = 0;
                {
                    // Read before the call, as in the original.
                    ExceptionInfo *info = markers->handler->info;
                    info->symbol = MSILMakeSsrFromToken(scope, markers->token);
                }
                break;
            }
            Tuple::InsertBefore(where, markers->handler);
            ++markers;
            --nMarkers;
            ++processed;
        }
        if (!count)
            break;
        if (label && offset == label->offset) {
            Tuple::InsertBefore(PlaceForLabel(where), label->label);
            label = label->next;
        }
        while (lineCount && lines->offset == offset) {
            if (line != lines->line || filename != lines->name) {
                if (filename != lines->name) {
                    tagFILELIST *file = (tagFILELIST *)getmem(4, 16);
                    file->name = pwcsdup(lines->name, 4);
                    file->field_c = lines->field_4;
                    LinSetFilename(file);
                    filename = lines->name;
                }
                tls_8.lineNumber = LinSetLinenum(lines->line);
                // Through State() here: the original reads the number again from memory for this test.
                if (State()->lineNumber >= func->lineBase + 0x10000)
                    tls_8.lineOffset = 0xffff;
                else
                    tls_8.lineOffset = (unsigned short)(tls_8.lineNumber - func->lineBase);
                line = lines->line;
            }
            ++lines;
            --lineCount;
        }

        unsigned before = count;
        --count;
        unsigned op = *bytes++;
        if (op == 0xfe) {
            --count;
            op = g_10021758[*bytes++];
        } else {
            op = g_100217e0[op];
        }
        if (op == 0x5bb)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x3a3);
        Tuple *operand;
        if (g_100211c8[op - WVM_FIRSTWVM])
            operand = g_100211c8[op - WVM_FIRSTWVM](scope, &bytes, &count);
        else
            operand = 0;
        unsigned length = before - count;
        offset += length;
        if (MSILLowered.value) {
            switch (op) {
            case 0x5c7: case 0x5d4: case 0x5dd: case 0x5de: case 0x5df: case 0x5e0:
            case 0x5e1: case 0x5e2: case 0x5e3: case 0x5e4: case 0x5e5: case 0x5e6:
            case 0x5e7: case 0x5e8: case 0x5e9: case 0x5ea: case 0x5eb: case 0x5ec:
            case 0x5ed: case 0x5ee: case 0x5ef: case 0x603: case 0x60b: case 0x60c:
            case 0x60e: case 0x60f: case 0x610: case 0x611: case 0x612: case 0x613:
            case 0x614: case 0x615: case 0x616: case 0x617: case 0x618: case 0x619:
            case 0x61a: case 0x61e: case 0x622: case 0x623: case 0x624: case 0x625:
            case 0x626: case 0x642: case 0x643: case 0x644: case 0x645: case 0x646:
            case 0x647: case 0x648: case 0x649: case 0x64a: case 0x64b: case 0x64c:
            case 0x64d: case 0x64e: case 0x64f: case 0x650: case 0x651: case 0x652:
            case 0x653: case 0x654: case 0x655: case 0x656: case 0x657: case 0x658:
            case 0x659: case 0x65a: case 0x65b: case 0x65c: case 0x65d: case 0x65e:
            case 0x65f: case 0x660: case 0x661: case 0x662: case 0x663: case 0x664:
            case 0x665: case 0x666: case 0x667: case 0x668: case 0x66b: case 0x66c:
            case 0x66d: case 0x670: case 0x671: case 0x674: case 0x675: case 0x676:
            case 0x677: case 0x678: case 0x679: case 0x67a: case 0x67b: case 0x67c:
            case 0x67d: case 0x67e: case 0x67f: case 0x680: case 0x681: case 0x684:
            case 0x685: case 0x686: case 0x687: case 0x688: case 0x689: case 0x68a:
            case 0x68b: case 0x69e: case 0x6a5: case 0x6aa: case 0x6c0: case 0x6f8:
                Tuple::MakeInstr(op, g_103fa180, Tuple::InsertBefore, where);
                break;
            case 0x621:
                Tuple::MakeReturn(0x621, g_103fa180, 0, 0, Tuple::InsertBefore, where);
                break;
            case 0x5d5: case 0x5d6: case 0x5d7: case 0x5d8: case 0x5d9: case 0x5da:
                MSILLoweredLoadStoreAddr(0x5d5, operand, where);
                break;
            case 0x5c8: case 0x5c9: case 0x5ca: case 0x5cb: case 0x5cc: case 0x5cd:
                MSILLoweredLoadStoreAddr(0x5c8, operand, where);
                break;
            case 0x5db: case 0x5dc:
                MSILLoweredLoadStoreAddr(0x5db, operand, where);
                break;
            case 0x5ce: case 0x5cf: case 0x5d0: case 0x5d1: case 0x5d2: case 0x5d3:
                MSILLoweredLoadStoreAddr(0x5ce, operand, where);
                break;
            case 0x69d: case 0x69f:
                MSILLoweredLoadStoreAddr(0x69d, operand, where);
                break;
            case 0x697: case 0x69c:
                MSILLoweredLoadStoreAddr(0x697, operand, where);
                break;
            case 0x5f0: case 0x5f1: case 0x5f2: case 0x5f3: case 0x5f4: case 0x5f5:
            case 0x5f6: case 0x5f7: case 0x5f8: case 0x5f9: case 0x5fa: case 0x5fb:
            case 0x5fc: case 0x5fd: case 0x5fe: case 0x5ff: case 0x600: case 0x682:
            case 0x683: case 0x68c: case 0x690: case 0x691: case 0x692: case 0x693:
            case 0x694: case 0x695: case 0x696: case 0x698: case 0x699: case 0x69a:
            case 0x69b: case 0x6a3: case 0x6a4: case 0x6a6: case 0x6ab: case 0x708:
                MSILLoweredUnary(op, operand, where, 0);
                break;
            case 0x601: case 0x672: case 0x673: case 0x68d: case 0x6a0: case 0x6a1:
            case 0x6a2:
                MSILLoweredUnary(op, operand, where, 1);
                break;
            case 0x66e:
                MSILLoweredSwitch(operand, where, func, offset, labels);
                break;
            case 0x627: case 0x63f:
                MSILLoweredBranch(0x627, operand, where, offset, labels);
                break;
            case 0x628: case 0x640:
                MSILLoweredBranch(0x628, operand, where, offset, labels);
                break;
            case 0x629: case 0x641:
                MSILLoweredBranch(0x629, operand, where, offset, labels);
                break;
            case 0x62a: case 0x634:
                MSILLoweredBranch(0x62a, operand, where, offset, labels);
                break;
            case 0x633: case 0x63e:
                MSILLoweredBranch(0x633, operand, where, offset, labels);
                break;
            case 0x62b: case 0x635:
                MSILLoweredBranch(0x62b, operand, where, offset, labels);
                break;
            case 0x62f: case 0x63a:
                MSILLoweredBranch(0x62f, operand, where, offset, labels);
                break;
            case 0x62c: case 0x636:
                MSILLoweredBranch(0x62c, operand, where, offset, labels);
                break;
            case 0x630: case 0x63b:
                MSILLoweredBranch(0x630, operand, where, offset, labels);
                break;
            case 0x62d: case 0x637:
                MSILLoweredBranch(0x62d, operand, where, offset, labels);
                break;
            case 0x631: case 0x63c:
                MSILLoweredBranch(0x631, operand, where, offset, labels);
                break;
            case 0x62e: case 0x638:
                MSILLoweredBranch(0x62e, operand, where, offset, labels);
                break;
            case 0x632: case 0x63d:
                MSILLoweredBranch(0x632, operand, where, offset, labels);
                break;
            case 0x61b: case 0x61c: case 0x61d: case 0x61f: case 0x68e:
                MSILLoweredCall(op, scope, operand, where, func);
                break;
            case 0x6ae: case 0x6af: {
                int delta;                           // set in the call: the original reads it after the test of `depth`
                if (depth && !MSILLeaveTargetToSameEHScope(delta = operand->value, offset, length, nMarkers, processed,
                                                           markers)) {
                    Tuple *branch = MSILLoweredBranch(0x547, operand, where, offset, labels);
                    branch->flags |= 8;
                    if (MSILLeaveTargetToStartOfParentTry(delta, offset, length, nMarkers, processed, markers)) {
                        Tuple *start = 0;
                        for (Tuple *t = branch->src->branchInfo->target; t; t = t->next) {
                            if (t->opcode == 0x56d || t->opcode == 0x57d) {
                                start = t;
                            } else if (t->opcode != 0x586 && (t->flags & 1)) {
                                Tuple *target = Tuple::MakeLabel(funcnewlabel(func));
                                Tuple::InsertAfter(start, target);
                                Tuple::ReplaceBranchTarget(branch, target, 0);
                                break;
                            }
                        }
                    }
                } else {
                    MSILLoweredBranch(0x6ae, operand, where, offset, labels);
                }
                break;
            }
            case 0x6ac:
                Tuple::InsertBefore(where, Tuple::MakeExcept(0x574, g_103fa180));
                break;
            }
        } else {
            switch (op) {
            case 0x60e:
                stack = MSILBinaryOp(stack, 0x52c, where, 0, 0);
                break;
            case 0x60f:
                stack = MSILBinaryOp(stack, 0x52c, where, 0, 1);
                break;
            case 0x610:
                stack = MSILBinaryOp(stack, 0x52c, where, 1, 1);
                break;
            case 0x665:
                stack = MSILBinaryOp(stack, 0x531, where, 0, 0);
                break;
            case 0x69e:
                stack = MSILArglist(stack, where);
                break;
            case 0x62a: case 0x634:
                stack = MSILCondBranch(stack, 1, operand, where, offset, labels, &fixups, 0);
                break;
            case 0x62b: case 0x635:
                stack = MSILCondBranch(stack, 6, operand, where, offset, labels, &fixups, 0);
                break;
            case 0x62f: case 0x63a:
                stack = MSILCondBranch(stack, 6, operand, where, offset, labels, &fixups, 1);
                break;
            case 0x62c: case 0x636:
                stack = MSILCondBranch(stack, 4, operand, where, offset, labels, &fixups, 0);
                break;
            case 0x630: case 0x63b:
                stack = MSILCondBranch(stack, 4, operand, where, offset, labels, &fixups, 1);
                break;
            case 0x62d: case 0x637:
                stack = MSILCondBranch(stack, 5, operand, where, offset, labels, &fixups, 0);
                break;
            case 0x631: case 0x63c:
                stack = MSILCondBranch(stack, 5, operand, where, offset, labels, &fixups, 1);
                break;
            case 0x62e: case 0x638:
                stack = MSILCondBranch(stack, 3, operand, where, offset, labels, &fixups, 0);
                break;
            case 0x632: case 0x63d:
                stack = MSILCondBranch(stack, 3, operand, where, offset, labels, &fixups, 1);
                break;
            case 0x633: case 0x63e:
                stack = MSILCondBranch(stack, 2, operand, where, offset, labels, &fixups, 0);
                break;
            case 0x627: case 0x63f: case 0x6ae: case 0x6af:
                if (stack) {
                    if (operand->value < 0)
                        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x56c);
                    MSILHandleNonEmptyStack(stack, operand->value + offset, &fixups, where);
                    stack = 0;
                }
                MSILBranch(operand, where, offset, labels);
                break;
            case 0x628: case 0x640:
                stack = MSILBoolBranch(stack, 1, operand, where, offset, labels, &fixups);
                break;
            case 0x629: case 0x641:
                stack = MSILBoolBranch(stack, 2, operand, where, offset, labels, &fixups);
                break;
            case 0x61b:
                stack = MSILCall(scope, stack, operand, where, 0, 0, 0, func, 1);
                break;
            case 0x61c:
                stack = MSILCall(scope, stack, operand, where, 1, 0, 0, func, -1);
                break;
            case 0x622:
                stack = MSILCmp(stack, 1, where, 0, func);
                break;
            case 0x623:
                stack = MSILCmp(stack, 4, where, 0, func);
                break;
            case 0x624:
                stack = MSILCmp(stack, 8, where, 1, func);
                break;
            case 0x64e:
                stack = MSILCkfinite(stack, where);
                break;
            case 0x625:
                stack = MSILCmp(stack, 3, where, 0, func);
                break;
            case 0x626:
                stack = MSILCmp(stack, 7, where, 1, func);
                break;
            case 0x644:
                stack = MSILConv(stack, g_103fa188, where, 0, 0, func);
                break;
            case 0x645:
                stack = MSILConv(stack, g_103fa18c, where, 0, 0, func);
                break;
            case 0x642: case 0x646:
                stack = MSILConv(stack, g_103fa184, where, 0, 0, func);
                break;
            case 0x647:
                stack = MSILConv(stack, g_103fa190, where, 0, 0, func);
                break;
            case 0x648:
                stack = MSILConv(stack, g_103fa194, where, 0, 0, func);
                break;
            case 0x649:
                stack = MSILConv(stack, g_103fa198, where, 0, 0, func);
                break;
            case 0x64a:
                stack = MSILConv(stack, g_103fa19c, where, 0, 0, func);
                break;
            case 0x64b:
                stack = MSILConv(stack, g_103fa1a0, where, 0, 0, func);
                break;
            case 0x643: case 0x64c:
                stack = MSILConv(stack, g_103fa1a4, where, 0, 0, func);
                break;
            case 0x64d:
                stack = MSILConv(stack, g_103fa1a8, where, 0, 0, func);
                break;
            case 0x650:
                stack = MSILConv(stack, g_103fa188, where, 1, 0, func);
                break;
            case 0x651:
                stack = MSILConv(stack, g_103fa18c, where, 1, 0, func);
                break;
            case 0x64f: case 0x652:
                stack = MSILConv(stack, g_103fa184, where, 1, 0, func);
                break;
            case 0x653:
                stack = MSILConv(stack, g_103fa190, where, 1, 0, func);
                break;
            case 0x655:
                stack = MSILConv(stack, g_103fa19c, where, 1, 0, func);
                break;
            case 0x656:
                stack = MSILConv(stack, g_103fa1a0, where, 1, 0, func);
                break;
            case 0x654: case 0x657:
                stack = MSILConv(stack, g_103fa1a4, where, 1, 0, func);
                break;
            case 0x658:
                stack = MSILConv(stack, g_103fa1a8, where, 1, 0, func);
                break;
            case 0x659:
                stack = MSILConv(stack, g_103fa188, where, 1, 1, func);
                break;
            case 0x65a:
                stack = MSILConv(stack, g_103fa18c, where, 1, 1, func);
                break;
            case 0x65b: case 0x661:
                stack = MSILConv(stack, g_103fa184, where, 1, 1, func);
                break;
            case 0x65c:
                stack = MSILConv(stack, g_103fa190, where, 1, 1, func);
                break;
            case 0x65d:
                stack = MSILConv(stack, g_103fa19c, where, 1, 1, func);
                break;
            case 0x65e:
                stack = MSILConv(stack, g_103fa1a0, where, 1, 1, func);
                break;
            case 0x65f: case 0x662:
                stack = MSILConv(stack, g_103fa1a4, where, 1, 1, func);
                break;
            case 0x660:
                stack = MSILConv(stack, g_103fa1a8, where, 1, 1, func);
                break;
            case 0x663:
                stack = MSILConv(stack, g_103fa198, where, 0, 1, func);
                break;
            case 0x60b:
                stack = MSILCpblk(stack, where, &alignment, &prefix);
                break;
            case 0x617:
                stack = MSILBinaryOp(stack, 0x534, where, 0, 0);
                break;
            case 0x618:
                stack = MSILBinaryOp(stack, 0x534, where, 1, 0);
                break;
            case 0x670:
                stack = MSILDup(stack);
                break;
            case 0x6ac:
                stack = MSILExceptSrc(stack, 0x574, where);
                break;
            case 0x60c:
                stack = MSILInitblk(stack, where, &alignment, &prefix);
                break;
            case 0x61f:
                MSILJmp(operand, where);
                break;
            case 0x620:
                stack = MSILJmpI(stack, where);
                break;
            case 0x5c8: case 0x5c9: case 0x5ca: case 0x5cb: case 0x5cc: case 0x5cd:
            case 0x5d5: case 0x5d6: case 0x5d7: case 0x5d8: case 0x5d9: case 0x5da:
                stack = MSILLoadSym(stack, operand, where);
                break;
            case 0x5dd:
                stack = MSILAddrToIndir(stack, g_103fa188, &alignment, &prefix, where);
                stack = MSILLengthenOpr(stack, where);
                break;
            case 0x5e4:
                stack = MSILAddrToIndir(stack, g_103fa19c, &alignment, &prefix, where);
                stack = MSILLengthenOpr(stack, where);
                break;
            case 0x5de:
                stack = MSILAddrToIndir(stack, g_103fa18c, &alignment, &prefix, where);
                stack = MSILLengthenOpr(stack, where);
                break;
            case 0x5e5:
                stack = MSILAddrToIndir(stack, g_103fa1a0, &alignment, &prefix, where);
                stack = MSILLengthenOpr(stack, where);
                break;
            case 0x5df: case 0x5e1:
                stack = MSILAddrToIndir(stack, g_103fa184, &alignment, &prefix, where);
                break;
            case 0x5e6:
                stack = MSILAddrToIndir(stack, g_103fa1a4, &alignment, &prefix, where);
                break;
            case 0x5e0:
                stack = MSILAddrToIndir(stack, g_103fa190, &alignment, &prefix, where);
                break;
            case 0x5e2:
                stack = MSILAddrToIndir(stack, g_103fa194, &alignment, &prefix, where);
                break;
            case 0x5e3:
                stack = MSILAddrToIndir(stack, g_103fa198, &alignment, &prefix, where);
                break;
            case 0x5e7:
                stack = MSILAddrToIndir(stack, State()->pointerType, &alignment, &prefix, where);
                stack->set_isGcPtrRef(1);
                break;
            case 0x603:
                stack = MSILLoadNull(stack);
                break;
            case 0x5d4:
                stack = MSILLocAlloc(stack, where);
                func->flags |= 0x1000;
                break;
            case 0x614:
                stack = MSILBinaryOp(stack, 0x52e, where, 0, 0);
                break;
            case 0x615:
                stack = MSILBinaryOp(stack, 0x52e, where, 0, 1);
                break;
            case 0x616:
                stack = MSILBinaryOp(stack, 0x52e, where, 1, 1);
                break;
            case 0x668:
                stack = MSILUnaryOp(stack, 0x516, where, 0, 0);
                break;
            case 0x667:
                stack = MSILUnaryOp(stack, 0x515, where, 0, 0);
                break;
            case 0x664:
                stack = MSILBinaryOp(stack, 0x532, where, 0, 0);
                break;
            case 0x671:
                stack = MSILPop(stack, where);
                break;
            case 0x619:
                stack = MSILBinaryOp(stack, 0x535, where, 0, 0);
                break;
            case 0x61a:
                stack = MSILBinaryOp(stack, 0x535, where, 1, 0);
                break;
            case 0x621:
                stack = MSILReturn(stack, where, func);
                break;
            case 0x66b:
                stack = MSILShift(stack, 0x530, where, 0);
                break;
            case 0x66c:
                stack = MSILShift(stack, 0x537, where, 0);
                break;
            case 0x66d:
                stack = MSILShift(stack, 0x537, where, 1);
                break;
            case 0x5ce: case 0x5cf: case 0x5d0: case 0x5d1: case 0x5d2: case 0x5d3:
            case 0x5db: case 0x5dc:
                stack = MSILStoreSym(stack, operand, where);
                break;
            case 0x5ea: case 0x5ec:
                stack = MSILStoreIndir(stack, g_103fa184, where, &alignment, &prefix, 0);
                break;
            case 0x5e8:
                stack = MSILStoreIndir(stack, g_103fa188, where, &alignment, &prefix, 0);
                break;
            case 0x5e9:
                stack = MSILStoreIndir(stack, g_103fa18c, where, &alignment, &prefix, 0);
                break;
            case 0x5eb:
                stack = MSILStoreIndir(stack, g_103fa190, where, &alignment, &prefix, 0);
                break;
            case 0x5ee:
                stack = MSILStoreIndir(stack, g_103fa194, where, &alignment, &prefix, 0);
                break;
            case 0x5ef:
                stack = MSILStoreIndir(stack, g_103fa198, where, &alignment, &prefix, 0);
                break;
            case 0x5ed:
                stack = MSILStoreIndir(stack, State()->pointerType, where, &alignment, &prefix, 1);
                break;
            case 0x611:
                stack = MSILBinaryOp(stack, 0x52d, where, 0, 0);
                break;
            case 0x612:
                stack = MSILBinaryOp(stack, 0x52d, where, 0, 1);
                break;
            case 0x613:
                stack = MSILBinaryOp(stack, 0x52d, where, 1, 1);
                break;
            case 0x66e:
                stack = MSILSwitch(stack, operand, where, func, offset, labels);
                break;
            case 0x6ab:
                alignment = (unsigned char)ValueOf(operand);
                Tuple::Free(operand);
                break;
            case 0x6aa:
                prefix = 1;
                break;
            case 0x666:
                stack = MSILBinaryOp(stack, 0x533, where, 0, 0);
                break;
            case 0x6a0:
                stack = MSILBox(stack, operand, where);
                break;
            case 0x61d:
                stack = MSILCall(scope, stack, operand, where, 0, 1, 0, func, 2);
                break;
            case 0x672:
                stack = MSILCast(stack, operand, where);
                break;
            case 0x699:
                stack = MSILCpObj(stack, operand, where);
                break;
            case 0x69b:
                stack = MSILInitObj(stack, operand, where);
                break;
            case 0x673:
                stack = MSILIsInst(stack, operand, where);
                break;
            case 0x677:
                stack = MSILLoadElem(stack, g_103fa188, where, 0);
                break;
            case 0x67e:
                stack = MSILLoadElem(stack, g_103fa19c, where, 0);
                break;
            case 0x678:
                stack = MSILLoadElem(stack, g_103fa18c, where, 0);
                break;
            case 0x67f:
                stack = MSILLoadElem(stack, g_103fa1a0, where, 0);
                break;
            case 0x679: case 0x681:
                stack = MSILLoadElem(stack, g_103fa184, where, 0);
                break;
            case 0x680:
                stack = MSILLoadElem(stack, g_103fa1a4, where, 0);
                break;
            case 0x67a:
                stack = MSILLoadElem(stack, g_103fa190, where, 0);
                break;
            case 0x67c:
                stack = MSILLoadElem(stack, g_103fa194, where, 0);
                break;
            case 0x67d:
                stack = MSILLoadElem(stack, g_103fa198, where, 0);
                break;
            case 0x67b:
                stack = MSILLoadElem(stack, State()->pointerType, where, 1);
                break;
            case 0x682:
                stack = MSILLoadElemA(stack, operand, where);
                break;
            case 0x691:
                stack = MSILLoadField(scope, stack, operand, where);
                break;
            case 0x695:
                stack = MSILLoadFieldA(scope, stack, operand, where);
                break;
            case 0x674:
                stack = MSILLoadLen(stack, where);
                break;
            case 0x698:
                stack = MSILLoadObj(scope, stack, operand, where);
                break;
            case 0x693:
                stack = MSILLoadStaticField(scope, stack, operand);
                break;
            case 0x696:
                Tuple::ChangeToAddress(operand);
                operand->prev = stack;
                stack = operand;
                break;
            case 0x5f0: case 0x5f2: case 0x5f3: case 0x5f4: case 0x5f5: case 0x5f6:
            case 0x5f7: case 0x5f8: case 0x5f9: case 0x5fa: case 0x5fb: case 0x5fc:
            case 0x5fd: case 0x5fe: case 0x5ff: case 0x600: case 0x602: case 0x697:
            case 0x69c: case 0x69d: case 0x69f:
                operand->prev = stack;
                stack = operand;
                break;
            case 0x601:
                stack = MSILLoadStr(stack, operand, where);
                break;
            case 0x690:
                stack = MSILLoadToken(stack, operand, where);
                break;
            case 0x5f1:
                stack = MSILLoadVirtFunc(stack, operand, where);
                break;
            case 0x6a3:
                stack = MSILMakeRefAny(stack, operand, where);
                fixRefs = 1;
                break;
            case 0x68d:
                stack = MSILNewArr(stack, operand, where);
                break;
            case 0x68e:
                stack = MSILNewObj(scope, stack, operand, where, func);
                break;
            case 0x6a5:
                stack = MSILRefAnyType(stack, where);
                break;
            case 0x6a4:
                stack = MSILRefAnyVal(stack, operand, where);
                break;
            case 0x676:
                Tuple::InsertBefore(where, Tuple::MakeExcept(0x585, g_103fa180));
                break;
            case 0x6a6:
                stack = MSILSizeof(stack, operand, where);
                break;
            case 0x686: case 0x68b:
                stack = MSILStoreElem(stack, g_103fa184, where, 0);
                break;
            case 0x684:
                stack = MSILStoreElem(stack, g_103fa188, where, 0);
                break;
            case 0x685:
                stack = MSILStoreElem(stack, g_103fa18c, where, 0);
                break;
            case 0x687:
                stack = MSILStoreElem(stack, g_103fa190, where, 0);
                break;
            case 0x689:
                stack = MSILStoreElem(stack, g_103fa194, where, 0);
                break;
            case 0x68a:
                stack = MSILStoreElem(stack, g_103fa198, where, 0);
                break;
            case 0x688:
                stack = MSILStoreElem(stack, State()->pointerType, where, 1);
                break;
            case 0x692:
                stack = MSILStoreField(scope, stack, operand, where);
                break;
            case 0x69a:
                stack = MSILStoreObj(stack, operand, where);
                break;
            case 0x694:
                stack = MSILStoreStaticField(scope, stack, operand, where);
                break;
            case 0x675:
                stack = MSILExceptSrc(stack, 0x584, where);
                break;
            case 0x6a1:
                stack = MSILUnbox(stack, operand, where);
                break;
            case 0x6b5: case 0x6b7:
                stack = stack->prev->prev;
                break;
            case 0x5c7: case 0x61e: case 0x6ad: case 0x6b0: case 0x6b1: case 0x6b2:
            case 0x6b3: case 0x6b6: case 0x6b8: case 0x6b9: case 0x6ba: case 0x6bb:
            case 0x6bc: case 0x6c0:
                break;
            default:
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x790);
                break;
            }
        }
        if (fixups && offset == fixups->offset) {
            if (stack) {
                Tuple *after = where->prev;
                Tuple *expected = fixups->stack;
                do {
                    if (stack->kind != 2 || stack->sym != expected->sym) {
                        unsigned base = expected->type.BaseType();
                        if (base == 6 || base == 7) {
                            unsigned short size = (unsigned short)expected->type.bits & 0xfff;
                            Tuple::MakeMbUnary(0x525, stack->type, Tuple::Copy(expected, MP_DEFAULT), stack,
                                               Tuple::MakeIntConst(g_103fa184, size),
                                               Tuple::InsertAfter, after);
                        } else {
                            if (expected->type.bits != stack->type.bits) {
                                Tuple *pos = where->prev;
                                Tuple *converted = Tuple::Copy(stack, MP_DEFAULT);
                                RdrAddCvts(&converted, expected->type, &pos);
                                converted->prev = stack->prev;
                                stack = converted;
                            }
                            Tuple::MakeUnary(0x510, expected->type, Tuple::Copy(expected, MP_DEFAULT),
                                             stack, Tuple::InsertAfter, after);
                        }
                    }
                    stack = stack->prev;
                    expected = expected->prev;
                } while (stack);
            }
            stack = fixups->stack;
            fixups = fixups->next;
        }
    }
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if ((t->flags & 1) && t->dst && (t->dst->flags & 0x80)) {
            func->flags2 |= 0x10000;
            break;
        }
    }
    if (fixRefs)
        MSILFixMkRefAny(func);
}
