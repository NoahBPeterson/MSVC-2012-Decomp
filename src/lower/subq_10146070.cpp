// build: /O2 /Zc:wchar_t-
// Lowering of one instruction of the middle's language into machine instructions.
#include "accessors.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class TupleType {
public:
    unsigned bits;                 // bits 0..11: the size in bytes, bits 12..16: the base type
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return bits >> 12 & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM { char field_0[0x64]; };
struct tagPROBEINFO;
struct tagREGION {
    char field_0[0x2c];
    unsigned char flags;           // 0x2c
    char field_2d[3];
    unsigned char flags2;          // 0x30
};

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    unsigned long opcode;          // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d: bit 0: an instruction
    char field_e[2];
    TupleType type;                // 0x10
    char field_14[4];
    Tuple *prev;                   // 0x18
    char field_1c[0xc];
    union {
        tagSYM *reg;               // 0x28
        __int64 value;             // 0x28: of a constant
    };
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34

    static tagREGION *GetRegion(Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
};

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

extern TupleType g_103fa7a8;       // the type of a shift count
extern TupleType g_103fa7ac;       // an unsigned byte
extern TupleType g_103fa7b0;       // an unsigned 16-bit integer
extern TupleType g_103fa7b4;       // an unsigned 32-bit integer

struct MachineOptions {
    char field_0[0x398];
    unsigned char flags;           // 0x398
};
struct FrameInfo {
    char field_0[0xa4];
    int alignment;                 // 0xa4
};
struct ThreadState {
    char field_0[0x850];
    MachineOptions *options;       // 0x850
    char field_854[0xdccc - 0x854];
    FrameInfo *frame;              // 0xdccc
    char field_dcd0[0xdcf4 - 0xdcd0];
    int field_dcf4;                // 0xdcf4
    char field_dcf8[0x1073c - 0xdcf8];
    int probeIntrinsics;           // 0x1073c
    char field_10740[0x113f4 - 0x10740];
    tagSYM *registers;             // 0x113f4: the register symbols, by number
    char field_113f8[0x116ac - 0x113f8];
    int usesXmm;                   // 0x116ac
    int usesX87;                   // 0x116b0
};
extern __declspec(thread) ThreadState tls_0;

__declspec(noreturn) void assert(const unsigned short *file, int line);

unsigned long MapOpcode(unsigned long opcode);
unsigned long LoMOVorLEA(Tuple *);
int LoDivBody(Tuple *, Tuple **);
tagSYM *SymMakeTmpVar(TupleType);
Tuple *SmdWidenImmediate(Tuple *);
Tuple *LoAssign(Tuple *);
Tuple *LoLowerCall(Tuple *);
Tuple *LoCmp(Tuple *);
Tuple *LoBranch(Tuple *);
Tuple *LoReturn(Tuple *);
Tuple *LoConvert(Tuple *);
Tuple *LoMul(Tuple *);
Tuple *LoMulHi(Tuple *);
Tuple *LoMBAssign(Tuple *);
Tuple *LoNegate(Tuple *);
Tuple *LoRem(Tuple *);
Tuple *LoSwitch(Tuple *);
Tuple *QuestionLower(Tuple *);
Tuple *CgiLowerIntrin(Tuple *);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *);
void LoRiscifyIndir(Tuple *, Tuple *, Tuple *);
Tuple *LoMdReplaceOperand(Tuple *, Tuple *, Tuple *(__fastcall *)(Tuple *, Tuple *, Tuple *));
Tuple *PogoProbeIntrinsicFuncPre(Tuple *, tagPROBEINFO **);
void PogoProbeIntrinsicFunc(Tuple *, tagPROBEINFO *, int);

CHECKED_READ(next)
static __forceinline __int64 Value(Tuple *t) { __assume(t->kind == 7); return t->value; }

static __forceinline bool IsXmmType(TupleType type, Tuple *t)
{
    return type.BaseType() == 12 && t->type.Size() <= 16 || type.BaseType() == 13 && t->type.Size() <= 16
        || type.BaseType() == 14 && t->type.Size() <= 16;
}

static __forceinline int IsInteger(TupleType type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void ForceShiftCount(Tuple *t)
{
    Tuple *count = t->src->next;
    Tuple *forced = LoForceOprToType(count, g_103fa7a8, t);
    if (forced != count)
        Tuple::ReplaceSrc(t, count, forced);
}

// The instruction reads its source from register `reg`.
static __forceinline void MoveSrcToRegister(Tuple *t, TupleType type, tagSYM *reg)
{
    Tuple *copy = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), reg);
    Tuple::MakeUnary(0x13b, type, copy, t->src, Tuple::InsertBefore, t);
    Tuple::ReplaceSrc(t, t->src, copy);
}

// The barrier keeps the kind in a register, as the original has it.
static __forceinline int IsConstant(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind == 7;
}

// An AND with 0xff, 0xffff or 0xffffffff becomes a zero extension.
static __forceinline unsigned long AndOpcode(Tuple *t)
{
    unsigned long opcode = 0xa;
    if (tls_0.field_dcf4 && !FWvmSafe) {
        Tuple *src = t->src;
        if (IsSymbol(src) && IsConstant(src->next)) {
            if (Value(Read_next(src)) == 0xff) {
                Tuple::RemoveSrc(t, src->next);
                Tuple::ChangeLeafType(t->src, g_103fa7ac);
                opcode = 0x160;
            } else if (Value(Read_next(src)) == 0xffff) {
                Tuple::RemoveSrc(t, src->next);
                Tuple::ChangeLeafType(t->src, g_103fa7b0);
                opcode = 0x162;
            } else if (Value(Read_next(src)) == 0xffffffff) {
                Tuple::RemoveSrc(t, src->next);
                Tuple::ChangeLeafType(t->src, g_103fa7b4);
                opcode = 0x161;
            }
        }
    }
    return opcode;
}

// @ 0x10146070 forced 0,7,8,1,13,2,9,10,11,19,20,22,23,24,16,17,18,3,4,5,33,6,59,57,60,61,89,39,34,32,52,47,48,42,43,40,41,80,87,38,49,51,79,84,85,86,90,91,92,94,95,97,98,99,64,65,66,67,82,88,37,54,31,63,44,46,14,15,29,30,36,56,53,21,26,81,62,45,35,55,83,50,93,27,28,58,78,25~,12,96,73,74,75,76,77,68,69,70,71,72/100,101,107,108,111,110,109,102,103,105,106,104,112,113,114,115,116,117,118; frame align on; speed on; counts entry=10000 switch@L42=0:50,26:50,30:50,31:50,32:50,33:50,47:50,50:50,54:50,55:50,56:50,57:50,58:50,59:50,60:50,61:50,62:50,63:50,64:50,65:50,71:50,72:50,79:50,80:50,81:50,82:50,84:50,85:50,86:50,87:50,88:50,89:50,90:50,91:50,92:50,93:50,119:50,120:50,122:50,123:50,124:50,125:50,126:50,127:50,128:50,129:50,130:50,131:50,132:50,133:50,134:50,135:50,136:50,137:50,138:50,139:50,140:50,151:50,default:0 L29#1=100/1 L183#1=0/100 L141#1=100/0 L144#1=100/0 L159#1=100/0 L169#1=100/0 L169#2=100/0 L179#1=0/100 L179#2=100/0 fill; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?PogoProbeIntrinsicFunc@@YIXPAVTuple@@PAUtagPROBEINFO@@H@Z dead=2; reg _leaf$1 ecx; reg _leafType$1 edx; reg _opcode$1 edx
Tuple *LoLowerTuple(Tuple *t)
{
    Tuple *dst;                    // shared by the cases, so that their equal ends become one
    Tuple *copy;
    TupleType type;

    if (t->opcode != 0 && t->opcode < 0x4f5)
        return t;

    if (!(tls_0.options->flags & 0x40)) {
        for (Tuple *n = SmdWidenImmediate(t); n; n = n->next) {
            if (n == t)
                break;
            LoLowerTuple(n);
        }
    }

    // Note whether an operand is in an XMM register, and on the way whether one is on the x87 stack.
    int usesXmm;
    if (t->flags & 1) {
        int pass = 0;
        Tuple *leaf;
        for (leaf = t->src; leaf || !pass++ && (leaf = t->dst) != 0; leaf = leaf->next) {
            TupleType leafType = leaf->type;
            if (IsXmmType(leafType, leaf)) {
                usesXmm = 1;
                break;
            }
            int x87;
            if (leafType.BaseType() == 5)
                x87 = 1;
            else
                x87 = 0;
            tls_0.usesX87 |= x87;
        }
        if (!leaf)
            usesXmm = 0;
    } else {
        usesXmm = 0;
    }
    tls_0.usesXmm |= usesXmm;

    switch (t->opcode) {
    case 0x4f6: case 0x548: case 0x54a: case 0x54b: case 0x54c: case 0x54d: case 0x54e: case 0x54f: case 0x551:
    case 0x56d: case 0x56e: case 0x570: case 0x572: case 0x575: case 0x576: case 0x577: case 0x578: case 0x579:
    case 0x57b: case 0x57c: case 0x57d: case 0x57e: case 0x57f: case 0x581: case 0x582:
        break;
    case 0x510:
        t = LoAssign(t);
        break;
    case 0x514:
        t = LoConvert(t);
        break;
    case 0x515:
        t->opcode = MapOpcode(0x16c);
        break;
    case 0x516:
        t = LoNegate(t);
        break;
    case 0x517:
        t->opcode = MapOpcode(LoMOVorLEA(t->src));
        break;
    case 0x525:
        t = LoMBAssign(t);
        break;
    case 0x528:
        t = LoReturn(t);
        break;
    case 0x52c:
        if (IsInteger(t->type))
            t->opcode = MapOpcode(3);
        else if (t->type.Size() == 4)
            t->opcode = MapOpcode(7);
        else
            t->opcode = MapOpcode(6);
        break;
    case 0x52d:
        if (IsInteger(t->type))
            t->opcode = MapOpcode(0x29e);
        else if (t->type.Size() == 4)
            t->opcode = MapOpcode(0x2a2);
        else
            t->opcode = MapOpcode(0x2a1);
        break;
    case 0x52e:
        t = LoMul(t);
        break;
    case 0x52f:
        t = LoMulHi(t);
        break;
    case 0x530:
        ForceShiftCount(t);
        t->opcode = MapOpcode(0x288);
        break;
    case 0x531:
        t->opcode = MapOpcode(AndOpcode(t));
        break;
    case 0x532:
        t->opcode = MapOpcode(0x16d);
        break;
    case 0x533:
        t->opcode = MapOpcode(0x2b5);
        break;
    case 0x534: case 0x536: {
        Tuple *result;
        LoDivBody(t, &result);
        t = result;
        break;
    }
    case 0x535:
        t = LoRem(t);
        break;
    case 0x537:
        ForceShiftCount(t);
        t->opcode = MapOpcode((t->type.bits & 0x1f000) == 0x1000 ? 0x21a : 0x28a);
        break;
    case 0x53d:
        t = LoCmp(t);
        break;
    case 0x53e:
        t->dst->reg = &tls_0.registers[353];
        t->opcode = MapOpcode(0x12);
        break;
    case 0x545:
        t = LoLowerCall(t);
        break;
    case 0x546:
        t = LoBranch(t);
        break;
    case 0x547:
        t->opcode = MapOpcode(0x103);
        break;
    case 0x550:
        t = LoSwitch(t);
        break;
    case 0x552:
        t = QuestionLower(t);
        break;
    case 0x553: {
        tagPROBEINFO *info;
        Tuple *probe;
        if (tls_0.probeIntrinsics)
            probe = PogoProbeIntrinsicFuncPre(t, &info);
        t = CgiLowerIntrin(t);
        if (tls_0.probeIntrinsics)
            PogoProbeIntrinsicFunc(probe, info, 0);
        break;
    }
    case 0x56f:
        if (Tuple::GetRegion(t)->flags2 & 1) {
            // The instruction leaves its result in a fixed register.
            dst = t->dst;
            type = dst->type;
            copy = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), &tls_0.registers[50]);
            Tuple::MakeUnary(0x13b, type, dst, copy, Tuple::InsertAfter, t);
            Tuple::ReplaceDst(t, t->dst, copy);
        }
        break;
    case 0x571:
        if (Tuple::GetRegion(t)->flags2 & 1) {
            // The instruction leaves its result in a fixed register.
            dst = t->dst;
            type = dst->type;
            copy = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), &tls_0.registers[17]);
            Tuple::MakeUnary(0x13b, type, dst, copy, Tuple::InsertAfter, t);
            Tuple::ReplaceDst(t, t->dst, copy);
        }
        break;
    case 0x573:
        if ((Tuple::GetRegion(t)->flags & 1) || (Tuple::GetRegion(t)->flags & 2)) {
            // The instruction leaves its result in a fixed register.
            dst = t->dst;
            type = dst->type;
            copy = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), &tls_0.registers[2]);
            Tuple::MakeUnary(0x13b, type, dst, copy, Tuple::InsertAfter, t);
            Tuple::ReplaceDst(t, t->dst, copy);
        }
        break;
    case 0x574: {
        if (t->src->kind == 5 || t->src->kind == 6)
            LoRiscifyIndir(t, t->src, 0);
        type = t->src->type;
        tagSYM *reg;
        if ((type.bits & 0xfff) == 4) {        // the common size is tested first; the table has it too
            reg = &tls_0.registers[17];
        } else {
            switch (type.bits & 0xfff) {
            case 1: reg = &tls_0.registers[49]; break;
            case 2: reg = &tls_0.registers[33]; break;
            case 4: reg = &tls_0.registers[17]; break;
            case 8: reg = &tls_0.registers[1]; break;
            default: __assume(0);
            }
        }
        MoveSrcToRegister(t, type, reg);
        break;
    }
    case 0x57a: {
        Tuple *leaf;
        Tuple *use = Tuple::FindUse(t, &leaf);
        Tuple::RemoveSrc(use, leaf);
        Tuple::RemoveDst(t, t->dst);
        t->opcode = MapOpcode(0x581);
        break;
    }
    case 0x580: case 0x58d:
        t = t->next;
        Tuple::Remove(t->prev, 1);
        break;
    case 0x58f: {
        Tuple *src = t->src;
        if (src && src->type.Size() != 8)
            LoMdReplaceOperand(t, src, Tuple::ReplaceSrc);
        break;
    }
    case 0x549: {
        FrameInfo *frame = tls_0.frame;
        frame->alignment = frame->alignment < 0x20 ? 0x20 : frame->alignment;
        break;
    }
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\lower.c", 0x203);
    }
    return t;
}
