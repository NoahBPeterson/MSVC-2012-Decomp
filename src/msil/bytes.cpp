// MSIL procedure reading and byte-to-tuple decoding (msil.obj).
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
    char pad[0x18];
    Tuple *last, *first;                             // 0x18, 0x1c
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
extern OperandReader g_1001fadc[];
extern unsigned g_10021758[], g_100217e0[];
extern int MSILLowered;
extern const unsigned short g_1003be00[];
extern TupleType g_103fa180, g_103fa184, g_103fa188, g_103fa18c, g_103fa190, g_103fa194;
extern TupleType g_103fa198, g_103fa19c, g_103fa1a0, g_103fa1a4, g_103fa1a8;
extern __declspec(thread) unsigned tls_dca0;
extern __declspec(thread) tagFUNC *tls_dcd0;
extern __declspec(thread) unsigned tls_dcb0, tls_dcbc;
extern __declspec(thread) int tls_129b4;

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

// @ 0x101fa890 open 91% regalloc: decode state spills and case layout differ, unused helper arguments inferred
void __fastcall MSILBytesToTuples(tagCILMETASCOPE *scope, tagFUNC *func, unsigned char *bytes, unsigned int count,
                                  unsigned long nMarkers, tagCOMEHMARKER *markers, COMLINEINFO *lines, unsigned int lineCount)
{

    int pending = 0, depth = 0;
    const unsigned short *filename = 0;
    unsigned long line = -1, processed = 0;
    tagLABELOFFSETLIST *labels = MSILBuildLabelOffsetList(scope, func, bytes, count);
    tagLABELOFFSETLIST *label = labels;
    if (nMarkers) {
        int handlers = 0;
        for (unsigned long i = 0; i < nMarkers; ++i) {
            int kind = markers[i].kind;
            if (kind > 0 && kind <= 3) {
                handlers = 1;
                i = nMarkers;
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
            case 5: m.handler = Tuple::MakeExcept(0x588, tls_dca0); break;
            case 7: m.handler = Tuple::MakeExcept(end, g_103fa184); break;
            case 8: m.handler = Tuple::MakePragma(0x5b6); break;
            default: __assume(0); // All nine marker kinds are handled.
            }
        }
    }

    unsigned initial = count;
    tls_dcd0 = func;
    int prefix = 0;
    tag_TARGETFIXUPLIST *fixups = 0;
    unsigned char alignment = 0xff;
    unsigned offset = 0;
    Tuple *where = func->blocks->last->last->prev;
    int fixRefs = 0;
    Tuple *stack = 0;
    for (;;) {
        while (nMarkers && markers->offset <= initial - count) {
            if (!(func->flags & 0x4000000) && markers->handler->opcode != 0x5b6)
                markers->handler->info = (ExceptionInfo *)getmem(0, 0x1c);
            switch (markers->handler->opcode) {
            case 0x56d: case 0x57d: ++depth; break;
            case 0x56e: case 0x57f: --depth; break;
            case 0x5b6:
                ++pending;
                tls_129b4 = 1;
                break;
            case 0x588:
                if (MSILLowered) {
                    markers->handler = Tuple::MakeInstr(0x6c1, g_103fa180, 0, 0);
                } else {
                    Tuple *tmp = Tuple::MakeTmpReg(g_103fa184);
                    tmp->sym->flags |= 2;
                    Tuple::AppendTmpregDst(markers->handler, tmp);
                    Tuple *copy = Tuple::Copy(markers->handler->dst, MP_DEFAULT);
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
                markers->handler->info->symbol = MSILMakeSsrFromToken(scope, markers->token);
                break;
            }
            Tuple::InsertBefore(where, markers->handler);
            ++markers;
            ++processed;
            --nMarkers;
        }
        if (!count)
            break;
        if (label && offset == label->offset) {
            Tuple *at = where;
            while (at->prev->kind == 0x14) {
                unsigned op = at->prev->opcode;
                if (op == 0x57f || op == 0x56e || op == 0x56f || op == 0x584 || op == 0x585)
                    break;
                at = at->prev;
            }
            Tuple::InsertBefore(at, label->label);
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
                tls_dcb0 = LinSetLinenum(lines->line);
                if (tls_dcb0 >= func->lineBase + 0x10000)
                    tls_dcbc = 0xffff;
                else
                    tls_dcbc = (unsigned short)(tls_dcb0 - func->lineBase);
                line = lines->line;
            }
            ++lines;
            --lineCount;
        }

        unsigned before = count;
        unsigned op = *bytes++;
        --count;
        if (op == 0xfe) {
            --count;
            op = g_10021758[*bytes++];
        } else {
            op = g_100217e0[op];
        }
        if (op == 0x5bb)
            assert(g_1003be00, 0x3a3);
        Tuple *operand = 0;
        if (g_1001fadc[op])
            operand = g_1001fadc[op](scope, &bytes, &count);
        unsigned length = before - count;
        offset += length;
        if (MSILLowered) {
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
                int delta = operand->value;
                if (depth && !MSILLeaveTargetToSameEHScope(delta, offset, length, nMarkers, processed, markers)) {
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
                stack = MSILBinaryOp(stack, 0x52c, where, 1, 0);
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
                        assert(g_1003be00, 0x56c);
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
                stack = MSILConv(stack, g_103fa198, where, 1, 1, func);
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
                stack = MSILAddrToIndir(stack, tls_dca0, &alignment, &prefix, where);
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
                stack = MSILBinaryOp(stack, 0x52e, where, 1, 0);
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
                stack = MSILStoreIndir(stack, tls_dca0, where, &alignment, &prefix, 1);
                break;
            case 0x611:
                stack = MSILBinaryOp(stack, 0x52d, where, 0, 0);
                break;
            case 0x612:
                stack = MSILBinaryOp(stack, 0x52d, where, 1, 0);
                break;
            case 0x613:
                stack = MSILBinaryOp(stack, 0x52d, where, 1, 1);
                break;
            case 0x66e:
                stack = MSILSwitch(stack, operand, where, func, offset, labels);
                break;
            case 0x6ab:
                alignment = (unsigned char)operand->value;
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
                stack = MSILLoadElem(stack, tls_dca0, where, 1);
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
                stack = MSILStoreElem(stack, tls_dca0, where, 1);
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
                assert(g_1003be00, 0x790);
                break;
            }
        }
        if (fixups && offset == fixups->offset) {
            Tuple *expected = fixups->stack;
            Tuple *after = where->prev;
            while (stack) {
                if (stack->kind != 2 || stack->sym != expected->sym) {
                    unsigned bits = expected->type.bits;
                    unsigned base = expected->type.BaseType();
                    if (base == 6 || base == 7) {
                        Tuple *size = Tuple::MakeIntConst(g_103fa184, (unsigned short)bits & 0xfff);
                        Tuple::MakeMbUnary(0x525, stack->type, Tuple::Copy(expected, MP_DEFAULT),
                                           stack, size, Tuple::InsertAfter, after);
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
