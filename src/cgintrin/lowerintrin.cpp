// @ 0x10151f20 open 89% frame: 4-byte align pad (sub esp 0xa0 vs 0xa4; hints.py -101 diffs), unsplit cold piece, LTCG dead args (Remove/CgiStringLength/CgiMemset), and default SIMD attr 1..7 cmp 0,0 checks; 121/121 calls exact
// Lowers an intrinsic instruction tuple: records its line number, skips intrinsics
// that always become calls, gathers up to 32 expanded operand definitions, dispatches
// on the intrinsic number to its specific lowering helper (or CgiExpandMMIntrin for
// SIMD intrinsics), and unlinks and removes the original tuple unless keepInstr is set.

#include <string.h>

typedef unsigned short wchar16;
#define CGINTRIN_FILE ((const wchar16 *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c")

class Tuple;
struct tagSYM;
struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    char field_0[8];
    unsigned char storage;                          // 0x08
    char field_9[0xf];
    Tuple *def;                                     // 0x18
    char field_1c[0x48];
};

struct tagFUNC {
    char field_0[0x48];
    int startLine;                                  // 0x48
};

struct tagMOD {
    char field_0[0x398];
    unsigned char flags_398;                        // 0x398 (bit 0x20 selects alternate lock/bt opcodes)
};

typedef void (__fastcall *Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    unsigned memFlags;                              // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union {
        tagSYM *sym;                                // 0x24
        unsigned char flag_24;                      // 0x24
    };
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char field_38[0x10];                            // 0x38
    unsigned short intrinNum;                       // 0x48

    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeInstr(unsigned long opcode, TupleType type, Insertion fn, Tuple *where);
    static void __fastcall Remove(Tuple *t, int);
};

struct tagINTR_INFO {
    unsigned flags;                                 // 0x00
    char field_4[0x14];
};

struct tagINTRINOPCODEMAP {
    unsigned long opcode;                           // 0x00
    unsigned flags;                                 // 0x04
    unsigned info;                                  // 0x08
};

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled {
public:
    T value;
};

enum FPMOperation {
    FPM_OP_30 = 0x1e
};

extern const tagINTR_INFO Intrin_attrs[];
extern tagINTRINOPCODEMAP IntrinOpcodeMap[];
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103fa5bc, g_103fa5c4, g_103fa5c8, g_103fa5cc;
extern TupleType g_103fa5dc, g_103fa5e0, g_103fa5e4, g_103fa5e8, g_103fa5ec;

struct ThreadState {
    char field_0[0x850];
    tagMOD *module;                                 // 0x850
    char field_854[0xdcb0 - 0x854];
    int adjustedLine;                               // 0xdcb0
    char field_dcb4[0xdcbc - 0xdcb4];
    int rawLine;                                    // 0xdcbc
    char field_dcc0[0xdccc - 0xdcc0];
    tagFUNC *function;                              // 0xdccc
    char field_dcd0[0xdcf4 - 0xdcd0];
    int wvm;                                        // 0xdcf4
};

extern __declspec(thread) char tls_0[];

void __declspec(noreturn) __fastcall assert(const wchar16 *file, int line);
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation op);
tagSYMBOL *__fastcall libentry(const char *name, int, unsigned long);
void __fastcall LoRemoveSDSU(Tuple *t);
void __fastcall MscUnlinkAndFreeArgs(Tuple *t);
Tuple *__fastcall RgnMdGenSehIntrin(Tuple *instr, Tuple **args);

Tuple *__fastcall CgiAbs(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiAddGS(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiAdjustThis(Tuple *instr);
Tuple *__fastcall CgiAlloca(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiBEXTR(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiBinaryImmInstr(Tuple *instr, Tuple **args, unsigned long opcode);
Tuple *__fastcall CgiBinaryInstr(Tuple *instr, Tuple **args, unsigned long opcode);
Tuple *__fastcall CgiBitScan(Tuple *instr, TupleType type, unsigned long opcode, Tuple **args);
Tuple *__fastcall CgiBitTest(Tuple *instr, unsigned long opcode, Tuple **const args, TupleType type);
Tuple *__fastcall CgiBlockIntrin(Tuple *instr, Tuple **const args, int *keepInstr);
Tuple *__fastcall CgiChangeToCall(Tuple *instr);
Tuple *__fastcall CgiCpuID(Tuple *instr, Tuple **args, int count);
Tuple *__fastcall CgiCRC32(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiDebugBreak(Tuple *instr);
Tuple *__fastcall CgiEnableDisable(unsigned long opcode, Tuple *instr);
Tuple *__fastcall CgiExpandBswap(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiExpandFastFail(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiExpandLLWPCB(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiExpandLWPINS(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiExpandLWPVAL(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiExpandMMIntrin(Tuple *instr, int count, Tuple **const args);
Tuple *__fastcall CgiExpandMMPrefetch(Tuple *instr, int count, Tuple **const args);
Tuple *__fastcall CgiExpandSLWPCB(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiExpandTLS_Base(Tuple *instr);
Tuple *__fastcall CgiExpandXabort(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiExpandXbegin(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiExpandXend(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiExpandXtest(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiExtractQuadImmediate(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiFastStoreFence(Tuple *instr);
Tuple *__fastcall CgiFixVPROTI(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiFloatAbs(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiGetCSR(Tuple *instr);
Tuple *__fastcall CgiGetEflags(Tuple *instr);
Tuple *__fastcall CgiIncAddGS(Tuple *instr, Tuple *address, Tuple *addend, TupleType type);
Tuple *__fastcall CgiInOutString(Tuple *instr, Tuple **args, TupleType type, unsigned long opcode);
Tuple *__fastcall CgiInP(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiInsertQuadImmediate(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiInvlpg(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiInvlpga(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiINVPCID(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiLargeMbarg(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiLidtSidt(Tuple *instr, unsigned long opcode, Tuple **args);
Tuple *__fastcall CgiLockAdd(unsigned long opcode, Tuple *instr, Tuple **args);
Tuple *__fastcall CgiLockCmpXchg(unsigned long opcode, Tuple *instr, Tuple **args, int prefetch);
Tuple *__fastcall CgiLockCmpXchg128(Tuple *instr, Tuple **args, int prefetch);
Tuple *__fastcall CgiLockOp(unsigned long op1, unsigned long op2, Tuple *instr, Tuple **args, int flag1, int flag2);
Tuple *__fastcall CgiLockXchg(unsigned long opcode, Tuple *instr, Tuple **args);
Tuple *__fastcall CgiLockXchgAddConst(int addend, Tuple *instr, Tuple **args);
Tuple *__fastcall CgiLZPopCnt(unsigned long opcode, Tuple *instr, Tuple **args, TupleType type);
Tuple *__fastcall CgiMakeFence(Tuple *instr);
Tuple *__fastcall CgiMathInlineFloorCeil(Tuple *instr, Tuple **const args);
Tuple *__fastcall CgiMemcmp(Tuple *instr, Tuple **args, int wide, int convert, int *keepInstr);
Tuple *__fastcall CgiMemcpy(Tuple *instr, Tuple **const args, int *keepInstr, int flag);
Tuple *__fastcall CgiMemset(Tuple *instr, Tuple **const args, int *keepInstr, int flag);
Tuple *__fastcall CgiMonitor(Tuple *instr, Tuple **const args);
Tuple *__fastcall CgiMovs(TupleType type, Tuple *instr, Tuple **args);
Tuple *__fastcall CgiMul(unsigned long opcode, Tuple *instr, Tuple **args);
Tuple *__fastcall CgiMulH(unsigned long opcode, Tuple *instr, Tuple **args);
Tuple *__fastcall CgiMULX(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiMwait(Tuple *instr, Tuple **const args);
Tuple *__fastcall CgiOutP(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiOverflowCheck(Tuple *instr, Tuple **const args);
Tuple *__fastcall CgiPopCount(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiRdWrXMSR(Tuple *instr, unsigned long opcode, Tuple **args);
Tuple *__fastcall CgiReadBarrier(Tuple *instr);
Tuple *__fastcall CgiReadCR(unsigned long reg, Tuple *instr);
Tuple *__fastcall CgiReadDR(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiReadEflags(Tuple *instr);
Tuple *__fastcall CgiReadFSGSBase(Tuple *instr);
Tuple *__fastcall CgiReadGS(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiReadInternalReg(Tuple *instr, unsigned long opcode, Tuple **args);
Tuple *__fastcall CgiReadTSC(Tuple *instr);
Tuple *__fastcall CgiReadTSCP(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiReadWriteBarrier(Tuple *instr);
Tuple *__fastcall CgiReturnA(Tuple *instr);
Tuple *__fastcall CgiSegmentLimit(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiSetCSR(Tuple *instr, int count, Tuple **const args);
Tuple *__fastcall CgiSetjmp(tagSYMBOL *sym, Tuple *instr, Tuple **args);
Tuple *__fastcall CgiShift(Tuple *instr, Tuple **args, unsigned long opcode);
Tuple *__fastcall CgiShiftLeftDoublePrecision(Tuple *instr, Tuple **const args);
Tuple *__fastcall CgiShiftRightDoublePrecision(Tuple *instr, Tuple **const args);
Tuple *__fastcall CgiSimpleIntrinsicMemoryBarrier(Tuple *instr, TupleType type, unsigned long opcode);
Tuple *__fastcall CgiSkinit(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiSqrt(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiStoreRel(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiStos(Tuple *instr, TupleType type, Tuple **const args);
Tuple *__fastcall CgiStringCat(Tuple *instr, Tuple **const args, int *keepInstr);
Tuple *__fastcall CgiStringCompare(Tuple *instr, Tuple **const args, int *keepInstr);
Tuple *__fastcall CgiStringLength(Tuple *instr, Tuple **const args, int *keepInstr);
Tuple *__fastcall CgiUMul128(Tuple *instr, Tuple **const args);
Tuple *__fastcall CgiUnaryInstr(Tuple *instr, Tuple **args, unsigned long opcode);
Tuple *__fastcall CgiVaArg(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiVaEnd(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiVaStart(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiVmInstr(Tuple *instr, unsigned long opcode, Tuple **args);
Tuple *__fastcall CgiVmInstrWithDst(Tuple *instr, unsigned long opcode);
Tuple *__fastcall CgiVmInstrWithDstAndSrc(Tuple *instr, unsigned long opcode, Tuple **args);
Tuple *__fastcall CgiVmInv(Tuple *instr, Tuple **args, unsigned long opcode);
Tuple *__fastcall CgiVmRead(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiVmWrite(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiWriteBarrier(Tuple *instr);
Tuple *__fastcall CgiWriteCR(unsigned long reg, Tuple *instr, Tuple **args);
Tuple *__fastcall CgiWriteDR(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiWriteEflags(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiWriteFSGSBase(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiWriteGS(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiWriteMSR(Tuple *instr, Tuple **args);
Tuple *__fastcall CgiXIntrin(Tuple *instr, Tuple **const args);

static __forceinline int HasSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool AlwaysCallIntrin(int intrin)
{
    switch (intrin) {
    case 0x17:
    case 0x18:
    case 0x60:
    case 0x61:
    case 0x64:
    case 0x65:
    case 0x68:
    case 0x69:
    case 0x6a:
    case 0x6b:
    case 0x6e:
    case 0x6f:
    case 0x72:
    case 0x73:
    case 0x7e: case 0x7f: case 0x80: case 0x81: case 0x82: case 0x83: case 0x84:
    case 0x85: case 0x86: case 0x87: case 0x88: case 0x89: case 0x8a: case 0x8b:
    case 0xae:
    case 0x150:
    case 0x5fd:
    case 0xba1:
    case 0xba2:
    case 0xba3:
    case 0xbb2:
        return true;
    default:
        return false;
    }
}

Tuple *__fastcall CgiLowerIntrin(Tuple *instr)
{
    ThreadState *state = (ThreadState *)tls_0;
    __assume(state != 0);

    state->rawLine = instr->line;
    if (instr->line != 0)
        state->adjustedLine = instr->line + state->function->startLine;

    int intrin = instr->intrinNum;
    Tuple *result = 0;
    int argCount = 0;
    int keepInstr = 0;

    if (AlwaysCallIntrin(intrin) || (Intrin_attrs[intrin].flags & 0x80000000u))
        return CgiChangeToCall(instr);

    Tuple *args[32];
    memset(args, 0, sizeof(args));

    for (Tuple *arg = instr->src; arg; arg = arg->next) {
        if (HasSymbol(arg) && arg->sym->def) {
            Tuple *def = arg->sym->def;
            Tuple *inner = def;
            bool unwrap = false;
            switch (intrin) {
            case 0x96:
            case 0xa5:
            case 0xaa:
            case 0xac:
                unwrap = (argCount == 0 || argCount == 1);
                break;
            case 0x97:
            case 0xad:
                unwrap = (argCount == 0);
                break;
            }
            if (unwrap) {
                Tuple *src = def->src;
                if (HasSymbol(src) && src->sym->storage == 3 && HasSymbol(src) && src->sym->def) {
                    Tuple *def2 = src->sym->def;
                    if (def2->opcode == 0x13b ||
                        (def2->opcode == 0x114 && (def2->src->kind == 2 || def2->src->kind == 3))) {
                        inner = def2;
                        LoRemoveSDSU(def2);
                    }
                }
            }
            LoRemoveSDSU(def);
            args[argCount++] = inner->src;
        }
        if (argCount > 32)
            assert(CGINTRIN_FILE, 0xeb);
    }

    switch (intrin) {
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x32f:
        result = CgiAbs(instr, args);
        break;
    case 0x10:
    case 0x11:
        result = CgiFloatAbs(instr, args);
        break;
    case 0x5c:
    case 0x5d:
    case 0xe6:
        if (!state->wvm || FWvmSafe.value || !FPMOperationIsAllowed(FPM_OP_30))
            return CgiChangeToCall(instr);
        result = CgiSqrt(instr, args);
        break;
    case 0x96:
    case 0x97:
        result = CgiBlockIntrin(instr, args, &keepInstr);
        break;
    case 0x9f:
    case 0xa1:
    case 0x32d:
    case 0x5f7:
    case 0x5f8:
        result = CgiShift(instr, args, 0x215);
        break;
    case 0xa0:
    case 0xa2:
    case 0x32e:
    case 0x5f5:
    case 0x5f6:
        result = CgiShift(instr, args, 0x216);
        break;
    case 0xa4:
    case 0x34c:
        break;
    case 0xa5:
    case 0x34d:
        result = CgiStringCompare(instr, args, &keepInstr);
        break;
    case 0xa6:
    case 0x34e:
        result = CgiStringCat(instr, args, &keepInstr);
        break;
    case 0xa7:
    case 0x34f:
        result = CgiStringLength(instr, args, &keepInstr);
        break;
    case 0xa8:
    case 0xaf:
    case 0xe0:
    case 0x405:
        result = CgiInP(instr, args);
        break;
    case 0xa9:
    case 0xb0:
    case 0xe1:
    case 0x406:
        result = CgiOutP(instr, args);
        break;
    case 0xaa:
        result = CgiMemcmp(instr, args, 0, 0, &keepInstr);
        break;
    case 0xac:
        result = CgiMemcpy(instr, args, &keepInstr, 1);
        break;
    case 0xad:
        result = CgiMemset(instr, args, &keepInstr, 0);
        break;
    case 0xb1:
        result = CgiEnableDisable(0x29a, instr);
        break;
    case 0xb2:
        result = CgiEnableDisable(0x1f, instr);
        break;
    case 0xc3:
    case 0xc4:
    case 0xe7:
    case 0xe8:
        if (!state->wvm || FWvmSafe.value || !FPMOperationIsAllowed(FPM_OP_30))
            return CgiChangeToCall(instr);
        result = CgiMathInlineFloorCeil(instr, args);
        break;
    case 0xd7:
    case 0xd9:
    case 0xda:
    case 0xb94:
        result = RgnMdGenSehIntrin(instr, args);
        break;
    case 0xd8:
        result = CgiAlloca(instr, args);
        break;
    case 0xdb:
        result = CgiSetjmp(libentry("_setjmp", 0, 0), instr, args);
        break;
    case 0xdc:
        result = CgiVaArg(instr, args);
        break;
    case 0xdd:
        result = CgiVaStart(instr, args);
        break;
    case 0xe2:
    case 0x11b:
    case 0x156:
    case 0x5fa:
        result = CgiLockXchgAddConst(1, instr, args);
        break;
    case 0xe3:
    case 0x11c:
    case 0x157:
    case 0x5fb:
        result = CgiLockXchgAddConst(-1, instr, args);
        break;
    case 0xe4:
    case 0x11d:
    case 0x158:
    case 0x15c:
    case 0x857:
    case 0x8a7:
        result = CgiLockXchg(0x2b3, instr, args);
        break;
    case 0xe5:
    case 0x153:
        result = CgiReturnA(instr);
        break;
    case 0xe9:
        result = CgiShift(instr, args, 0x288);
        break;
    case 0xea:
        result = CgiShift(instr, args, 0x28a);
        break;
    case 0xeb:
        result = CgiShift(instr, args, 0x21a);
        break;
    case 0xec:
        result = CgiMul(0xf4, instr, args);
        break;
    case 0xed:
        result = CgiMul(0x163, instr, args);
        break;
    case 0x11e:
        result = CgiSetjmp(libentry("_setjmpex", 0, 0), instr, args);
        break;
    case 0x13e:
    case 0x159:
    case 0x8a9:
    case 0x8aa:
        if (instr->dst)
            result = CgiLockXchg((state->module->flags_398 & 0x20) ? 0x2b2 : 0x126, instr, args);
        else
            result = CgiLockAdd((state->module->flags_398 & 0x20) ? 0x3 : 0x11f, instr, args);
        break;
    case 0x13f:
    case 0x14e:
    case 0x15b:
    case 0x5fc:
    case 0x8a8:
        result = CgiLockCmpXchg((state->module->flags_398 & 0x20) ? 0x54 : 0x121, instr, args, 1);
        break;
    case 0x17f:
    case 0x226:
        result = Tuple::MakeInstr(instr->intrinNum == 0x17f ? 0x7d : 0xa0, instr->type, Tuple::InsertBefore, instr);
        break;
    case 0x20b:
    case 0x23a:
    case 0x23b:
        result = CgiExpandMMPrefetch(instr, argCount, args);
        break;
    case 0x20e:
    case 0x324:
    case 0x325:
    case 0x327:
        result = CgiMakeFence(instr);
        break;
    case 0x20f:
        result = CgiGetCSR(instr);
        break;
    case 0x210:
        result = CgiSetCSR(instr, argCount, args);
        break;
    case 0x218:
        result = CgiWriteBarrier(instr);
        break;
    case 0x219:
        result = CgiReadWriteBarrier(instr);
        break;
    case 0x21f:
    case 0x610:
        result = CgiDebugBreak(instr);
        break;
    case 0x221:
        result = CgiVaEnd(instr, args);
        break;
    case 0x329:
    case 0x32a:
    case 0x692:
    case 0x696:
        result = CgiLockOp(0x16d, 0x125, instr, args, 0, 1);
        break;
    case 0x32b:
    case 0x32c:
    case 0x68a:
    case 0x68e:
        result = CgiLockOp(0xa, 0x120, instr, args, 0, 1);
        break;
    case 0x330:
        result = CgiMulH(0xf4, instr, args);
        break;
    case 0x331:
        result = CgiMulH(0x163, instr, args);
        break;
    case 0x332:
        result = CgiReadCR(0x53, instr);
        break;
    case 0x333:
        result = CgiReadCR(0x54, instr);
        break;
    case 0x334:
        result = CgiReadCR(0x55, instr);
        break;
    case 0x335:
        result = CgiReadCR(0x56, instr);
        break;
    case 0x336:
        result = CgiReadCR(0x57, instr);
        break;
    case 0x337:
        result = CgiWriteCR(0x53, instr, args);
        break;
    case 0x338:
        result = CgiWriteCR(0x55, instr, args);
        break;
    case 0x339:
        result = CgiWriteCR(0x56, instr, args);
        break;
    case 0x33a:
        result = CgiWriteCR(0x57, instr, args);
        break;
    case 0x33b:
        result = Tuple::MakeInstr(0x2af, instr->type, Tuple::InsertBefore, instr);
        break;
    case 0x33c:
        result = CgiInvlpg(instr, args);
        break;
    case 0x33d:
        result = CgiReadInternalReg(instr, 0x204, args);
        break;
    case 0x33e:
        result = CgiWriteMSR(instr, args);
        break;
    case 0x33f:
        result = CgiReadTSC(instr);
        break;
    case 0x341:
        result = CgiMovs(g_103fa5cc, instr, args);
        break;
    case 0x342:
        result = CgiMovs(g_103fa5c8, instr, args);
        break;
    case 0x343:
        result = CgiMovs(g_103fa5c4, instr, args);
        break;
    case 0x344:
        result = CgiMovs(g_103fa5bc, instr, args);
        break;
    case 0x345:
    case 0x346:
    case 0x69a:
    case 0x69e:
        result = CgiLockOp(0x2b5, 0x127, instr, args, 0, 1);
        break;
    case 0x347:
    case 0x348:
    case 0x349:
        result = CgiExpandBswap(instr, args);
        break;
    case 0x3ea:
        result = CgiSimpleIntrinsicMemoryBarrier(instr, g_103fa5dc, 0x16a);
        result->flag_24 = 1;
        break;
    case 0x3eb:
        result = CgiSimpleIntrinsicMemoryBarrier(instr, g_103fa5ec, 0xf2);
        break;
    case 0x3fd:
    case 0x3fe:
    case 0x3ff:
    case 0x400:
        result = CgiReadGS(instr, args);
        break;
    case 0x401:
    case 0x402:
    case 0x403:
    case 0x404:
        result = CgiWriteGS(instr, args);
        break;
    case 0x407:
        result = CgiInOutString(instr, args, g_103fa5dc, 0x20a);
        break;
    case 0x408:
        result = CgiInOutString(instr, args, g_103fa5e0, 0x20a);
        break;
    case 0x409:
        result = CgiInOutString(instr, args, g_103fa5e4, 0x20a);
        break;
    case 0x40a:
        result = CgiInOutString(instr, args, g_103fa5dc, 0x20d);
        break;
    case 0x40b:
        result = CgiInOutString(instr, args, g_103fa5e0, 0x20d);
        break;
    case 0x40c:
        result = CgiInOutString(instr, args, g_103fa5e4, 0x20d);
        break;
    case 0x4b0:
        result = CgiGetEflags(instr);
        break;
    case 0x538:
        result = CgiBitScan(instr, g_103fa5e4, 0xf, args);
        break;
    case 0x539:
        result = CgiBitScan(instr, g_103fa5e8, 0xf, args);
        break;
    case 0x53a:
        result = CgiBitScan(instr, g_103fa5e4, 0x10, args);
        break;
    case 0x53b:
        result = CgiBitScan(instr, g_103fa5e8, 0x10, args);
        break;
    case 0x5d8:
        result = CgiMonitor(instr, args);
        break;
    case 0x5dd:
        result = CgiMwait(instr, args);
        break;
    case 0x5de:
        result = CgiStos(instr, g_103fa5dc, args);
        break;
    case 0x5df:
        result = CgiStos(instr, g_103fa5e0, args);
        break;
    case 0x5e0:
        result = CgiStos(instr, g_103fa5e4, args);
        break;
    case 0x5e1:
        result = CgiStos(instr, g_103fa5e8, args);
        break;
    case 0x5e2:
        result = CgiBitTest(instr, 0x12, args, g_103fa5c4);
        break;
    case 0x5e3:
        result = CgiBitTest(instr, 0x13, args, g_103fa5c4);
        break;
    case 0x5e4:
        result = CgiBitTest(instr, 0x15, args, g_103fa5c4);
        break;
    case 0x5e5:
        result = CgiBitTest(instr, 0x14, args, g_103fa5c4);
        break;
    case 0x5e6:
        result = CgiBitTest(instr, (state->module->flags_398 & 0x20) ? 0x15 : 0x17, args, g_103fa5c4);
        break;
    case 0x5e7:
        result = CgiBitTest(instr, (state->module->flags_398 & 0x20) ? 0x14 : 0x16, args, g_103fa5c4);
        break;
    case 0x5e8:
        result = CgiBitTest(instr, 0x12, args, g_103fa5bc);
        break;
    case 0x5e9:
        result = CgiBitTest(instr, 0x13, args, g_103fa5bc);
        break;
    case 0x5ea:
        result = CgiBitTest(instr, 0x15, args, g_103fa5bc);
        break;
    case 0x5eb:
        result = CgiBitTest(instr, 0x14, args, g_103fa5bc);
        break;
    case 0x5ec:
        result = CgiBitTest(instr, (state->module->flags_398 & 0x20) ? 0x15 : 0x17, args, g_103fa5bc);
        break;
    case 0x5ed:
        result = CgiBitTest(instr, (state->module->flags_398 & 0x20) ? 0x14 : 0x16, args, g_103fa5bc);
        break;
    case 0x5ee:
    case 0x7b8:
        result = CgiCpuID(instr, args, argCount);
        break;
    case 0x5ef:
        result = CgiReadInternalReg(instr, 0x206, args);
        break;
    case 0x5f2:
        result = CgiShiftLeftDoublePrecision(instr, args);
        break;
    case 0x5f3:
        result = CgiShiftRightDoublePrecision(instr, args);
        break;
    case 0x5f4:
    case 0x612:
        result = CgiUMul128(instr, args);
        break;
    case 0x5f9:
        result = CgiReadBarrier(instr);
        break;
    case 0x614:
    case 0x661:
        result = CgiLockCmpXchg(0x1bc, instr, args, 1);
        break;
    case 0x61b:
        result = CgiFastStoreFence(instr);
        break;
    case 0x61c:
    case 0x61d:
    case 0x6a2:
    case 0x6a3:
        result = CgiLockOp(0x2b5, 0x127, instr, args, 1, 1);
        break;
    case 0x61e:
        result = CgiSegmentLimit(instr, args);
        break;
    case 0x65d:
    case 0x65e:
    case 0x65f:
    case 0x660:
        result = CgiLockCmpXchg((state->module->flags_398 & 0x20) ? 0x54 : 0x121, instr, args, 0);
        break;
    case 0x662:
    case 0x663:
    case 0x68b:
    case 0x68f:
        result = CgiLockOp(0xa, 0x120, instr, args, 0, 0);
        break;
    case 0x664:
    case 0x665:
    case 0x693:
    case 0x697:
        result = CgiLockOp(0x16d, 0x125, instr, args, 0, 0);
        break;
    case 0x666:
    case 0x667:
    case 0x69b:
    case 0x69f:
        result = CgiLockOp(0x2b5, 0x127, instr, args, 0, 0);
        break;
    case 0x6b1:
        result = CgiIncAddGS(instr, args[0], 0, g_103fa5dc);
        break;
    case 0x6b2:
        result = CgiIncAddGS(instr, args[0], 0, g_103fa5e0);
        break;
    case 0x6b3:
        result = CgiIncAddGS(instr, args[0], 0, g_103fa5e4);
        break;
    case 0x6b4:
        result = CgiIncAddGS(instr, args[0], 0, g_103fa5e8);
        break;
    case 0x6b5:
    case 0x6b6:
    case 0x6b7:
    case 0x6b8:
        result = CgiAddGS(instr, args);
        break;
    case 0x6c0:
        result = CgiReadDR(instr, args);
        break;
    case 0x6c1:
        result = CgiWriteDR(instr, args);
        break;
    case 0x6c2:
        result = CgiReadEflags(instr);
        break;
    case 0x6c3:
        result = CgiWriteEflags(instr, args);
        break;
    case 0x6c4:
        result = CgiVmInstrWithDstAndSrc(instr, 0x227, args);
        break;
    case 0x6c5:
        result = CgiVmInstrWithDst(instr, 0x22b);
        break;
    case 0x6c6:
        result = CgiVmInstrWithDstAndSrc(instr, 0x228, args);
        break;
    case 0x6c7:
        result = CgiLidtSidt(instr, 0x229, args);
        break;
    case 0x6c8:
        result = CgiVmRead(instr, args);
        break;
    case 0x6c9:
        result = CgiVmInstrWithDst(instr, 0x22c);
        break;
    case 0x6ca:
        result = CgiVmWrite(instr, args);
        break;
    case 0x6cb:
        result = CgiSimpleIntrinsicMemoryBarrier(instr, g_103fa5ec, 0x22a);
        break;
    case 0x6cc:
        result = CgiVmInstrWithDstAndSrc(instr, 0x226, args);
        break;
    case 0x6cd:
        result = CgiSimpleIntrinsicMemoryBarrier(instr, g_103fa5ec, 0x21f);
        break;
    case 0x6ce:
        result = CgiInvlpga(instr, args);
        break;
    case 0x6cf:
        result = CgiSkinit(instr, args);
        break;
    case 0x6d0:
        result = CgiSimpleIntrinsicMemoryBarrier(instr, g_103fa5ec, 0x222);
        break;
    case 0x6d1:
        result = CgiVmInstr(instr, 0x223, args);
        break;
    case 0x6d2:
        result = CgiVmInstr(instr, 0x224, args);
        break;
    case 0x6d3:
        result = CgiVmInstr(instr, 0x225, args);
        break;
    case 0x6d4:
        result = CgiLidtSidt(instr, 0x28e, args);
        break;
    case 0x6d5:
        result = CgiLidtSidt(instr, 0x11a, args);
        break;
    case 0x6d6:
        result = CgiSimpleIntrinsicMemoryBarrier(instr, g_103fa5ec, 0x2a7);
        break;
    case 0x742:
        result = CgiLZPopCnt(0x2cd, instr, args, g_103fa5e0);
        break;
    case 0x743:
        result = CgiLZPopCnt(0x2cd, instr, args, g_103fa5e4);
        break;
    case 0x744:
        result = CgiLZPopCnt(0x2cd, instr, args, g_103fa5e8);
        break;
    case 0x745:
        result = CgiLZPopCnt(0x2c1, instr, args, g_103fa5e0);
        break;
    case 0x746:
        result = CgiLZPopCnt(0x2c1, instr, args, g_103fa5e4);
        break;
    case 0x747:
        result = CgiLZPopCnt(0x2c1, instr, args, g_103fa5e8);
        break;
    case 0x748:
        result = CgiReadTSCP(instr, args);
        break;
    case 0x74a:
        result = CgiExtractQuadImmediate(instr, args);
        break;
    case 0x74c:
        result = CgiInsertQuadImmediate(instr, args);
        break;
    case 0x7a0:
    case 0x7a1:
        result = CgiPopCount(instr, args);
        break;
    case 0x7a2:
    case 0x7a3:
    case 0x7a4:
    case 0x7a5:
        result = CgiCRC32(instr, args);
        break;
    case 0x7a6:
        result = CgiLockCmpXchg128(instr, args, 1);
        break;
    case 0x7a7:
        result = CgiLockCmpXchg128(instr, args, 0);
        break;
    case 0x7a8:
        result = CgiVmInv(instr, args, 0x22f);
        break;
    case 0x7a9:
        result = CgiVmInv(instr, args, 0x230);
        break;
    case 0x7aa:
    case 0x7ab:
    case 0x7ac:
    case 0x7ad:
    case 0x7ae:
    case 0x922:
    case 0x923:
    case 0x924:
    case 0x925:
    case 0x926:
    case 0x927:
    case 0x928:
        result = CgiXIntrin(instr, args);
        break;
    case 0x7af:
        result = CgiRdWrXMSR(instr, 0x204, args);
        break;
    case 0x7b0:
        result = CgiRdWrXMSR(instr, 0x2b0, args);
        break;
    case 0x8f5:
    case 0x8f6:
    case 0x8f7:
    case 0x8f8:
        result = CgiFixVPROTI(instr, args);
        break;
    case 0x90b:
        result = CgiExpandLLWPCB(instr, args);
        break;
    case 0x90c:
        result = CgiExpandSLWPCB(instr, args);
        break;
    case 0x90d:
    case 0x90e:
        result = CgiExpandLWPVAL(instr, args);
        break;
    case 0x90f:
    case 0x910:
        result = CgiExpandLWPINS(instr, args);
        break;
    case 0x918:
    case 0x919:
    case 0x91a:
    case 0x91b:
        result = CgiReadFSGSBase(instr);
        break;
    case 0x91c:
    case 0x91d:
    case 0x91e:
    case 0x91f:
        result = CgiWriteFSGSBase(instr, args);
        break;
    case 0x920:
        result = CgiExpandFastFail(instr, args);
        break;
    case 0x929:
    case 0x92a:
        result = CgiBEXTR(instr, args);
        break;
    case 0x92b:
    case 0x92c:
    case 0xb56:
    case 0xb57:
    case 0xb5a:
    case 0xb5b:
    case 0xb5c:
    case 0xb5d:
    case 0xb60:
    case 0xb61:
    case 0xb62:
    case 0xb63:
    case 0xb64:
    case 0xb65:
        result = CgiBinaryInstr(instr, args, IntrinOpcodeMap[intrin].opcode);
        break;
    case 0x92d:
    case 0x92e:
    case 0x92f:
    case 0x930:
    case 0x931:
    case 0x932:
    case 0x933:
    case 0x934:
    case 0x935:
    case 0x936:
    case 0x939:
    case 0x93a:
    case 0x93b:
    case 0x93c:
    case 0x93d:
    case 0x93e:
    case 0x93f:
    case 0x940:
    case 0x941:
    case 0x942:
    case 0x943:
    case 0x944:
    case 0x945:
    case 0x946:
    case 0x947:
    case 0x948:
    case 0x949:
    case 0x94a:
        result = CgiUnaryInstr(instr, args, IntrinOpcodeMap[intrin].opcode);
        break;
    case 0x937:
    case 0x938:
    case 0xb5e:
    case 0xb5f:
        result = CgiBinaryImmInstr(instr, args, IntrinOpcodeMap[intrin].opcode);
        break;
    case 0xb58:
    case 0xb59:
        result = CgiMULX(instr, args);
        break;
    case 0xb66:
        result = CgiINVPCID(instr, args);
        break;
    case 0xb6a:
    case 0xb6c:
    case 0xb6e:
        result = CgiLockCmpXchg((state->module->flags_398 & 0x20) ? 0x54 : 0x4ea, instr, args, 1);
        break;
    case 0xb6b:
    case 0xb6d:
    case 0xb6f:
        result = CgiLockCmpXchg((state->module->flags_398 & 0x20) ? 0x54 : 0x4ed, instr, args, 1);
        break;
    case 0xb70:
    case 0xb72:
        if (instr->dst)
            result = CgiLockXchg((state->module->flags_398 & 0x20) ? 0x2b2 : 0x4eb, instr, args);
        else
            result = CgiLockAdd((state->module->flags_398 & 0x20) ? 0x3 : 0x4e9, instr, args);
        break;
    case 0xb71:
    case 0xb73:
        if (instr->dst)
            result = CgiLockXchg((state->module->flags_398 & 0x20) ? 0x2b2 : 0x4ee, instr, args);
        else
            result = CgiLockAdd((state->module->flags_398 & 0x20) ? 0x3 : 0x4ec, instr, args);
        break;
    case 0xb74:
    case 0xb75:
    case 0xb76:
        result = CgiStoreRel(instr, args);
        break;
    case 0xb77:
        result = CgiExpandXbegin(instr, args);
        break;
    case 0xb78:
        result = CgiExpandXend(instr, args);
        break;
    case 0xb79:
        result = CgiExpandXabort(instr, args);
        break;
    case 0xb7a:
        result = CgiExpandXtest(instr, args);
        break;
    case 0xb9e:
    case 0xb9f:
        result = CgiExpandTLS_Base(instr);
        break;
    case 0xba0:
        result = CgiLargeMbarg(instr, args);
        break;
    case 0xbb6:
        result = CgiOverflowCheck(instr, args);
        break;
    case 0xbb7:
        return CgiAdjustThis(instr);
    default:
        switch (Intrin_attrs[intrin].flags & 0xf) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            result = CgiExpandMMIntrin(instr, argCount, args);
            break;
        default:
            assert(CGINTRIN_FILE, 0x459);
            break;
        }
        break;
    }

    if (!keepInstr) {
        MscUnlinkAndFreeArgs(instr);
        Tuple::Remove(instr, 0);
    }
    return result;
}
