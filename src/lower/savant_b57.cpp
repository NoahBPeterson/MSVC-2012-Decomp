// Lowering: destination operands an instruction's form requires (lower.obj).
#include "tuple.h"

struct MdTls {
    char pad_0[0xdcf4];
    int dcf4;                                   // 0xdcf4
    char pad_dcf8[0x113f4 - 0xdcf8];
    tagSYM *regs;                               // 0x113f4, the machine register table
    char pad_113f8[0x116ac - 0x113f8];
    int field_116ac;                            // 0x116ac
    int field_116b0;                            // 0x116b0
    char pad_116b4[0x11964 - 0x116b4];
    int field_11964;                            // 0x11964
};
extern __declspec(thread) MdTls tls_0;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern int g_1003f040[];
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const unsigned long RegAttrib[];

void __fastcall LoMdHasDstInPos(int pos, Tuple *t, tagSYM *sym);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int lo8, int zero);
void __fastcall LoUseYMMXHRegsInCall(Tuple *t);
void __fastcall LoAddCallXMMXHRegs(Tuple *t);

static MdTls *tls() { return &tls_0; }
#define REG_AT(off) ((tagSYM *)((char *)tls_0.regs + (off)))
static __forceinline tagSYM *regAt(int off) { return (tagSYM *)((char *)tls()->regs + off); }

static __forceinline int SizeOf(Tuple *t) { return (unsigned short)t->type.bits & 0xfff; }
static __forceinline int BitsOf(Tuple *t) { return ((unsigned short)t->type.bits & 0xfff) << 3; }

// Implicit results that several opcodes share: which operand position needs which register.
static __forceinline void DstsA(Tuple *t)
{
    LoMdHasDstInPos(1, t, regAt(0x320));
    LoMdHasDstInPos(2, t, regAt(0x2bc));
}

static __forceinline void DstsB(Tuple *t)
{
    LoMdHasDstInPos(1, t, regAt(0x320));
    LoMdHasDstInPos(2, t, regAt(0x2bc));
    LoMdHasDstInPos(3, t, regAt(0xc8));
}

static __forceinline void DstsC(Tuple *t)
{
    LoMdHasDstInPos(1, t, regAt(0x320));
    LoMdHasDstInPos(2, t, regAt(0xc8));
}

static __forceinline void DstsD(Tuple *t)
{
    LoMdHasDstInPos(1, t, regAt(0x6a4));
    LoMdHasDstInPos(2, t, regAt(0x76c));
}

static __forceinline void DstsMul(Tuple *t)
{
    if (SizeOf(t) == 1)
        LoMdHasDstInPos(2, t, regAt(0x1964));
    else
        LoMdHasDstInPos(2, t, RegGetSubReg(regAt(0x12c), BitsOf(t), 0));
}

static __forceinline void DstsE(Tuple *t)
{
    LoMdHasDstInPos(2, t, RegGetSubReg(regAt(0x64), BitsOf(t), 0));
}

// The original is one switch whose equality tests the profile put in the order of their counts (0x18 and 0x76 first,
// 0x20c before 0x209). Written out as comparisons here, as a plain build tests the cases in the order of their values.
// The barrier in case 0x2cb gives no code: it keeps c2 from merging the jump in front of DstsD with case 0x204's.
// @ 0x101445f0 forced 0,1,3,18,19,20,25,59,21,22,23,24,32,45,46,47,48,49,50,51,26,33,35,36,37,38,39,40,4,5,6,7,10,12,13,56,57,58,27,28,29,30,54,55,17/31,8,9,11,14,16,15,2,41,42,43,44,34,52,53; shrinkwrap off; order 8 3 < 2
void __fastcall LoMdAddMissingDsts(Tuple *t)
{
    unsigned op = (unsigned)t->opcode;
    if (op <= 0x205) {
        if (op == 0x205) {
            LoMdHasDstInPos(1, t, regAt(0x64));
            LoMdHasDstInPos(2, t, regAt(0x12c));
        } else if (op > 0xf4) {
            switch (op) {
            case 0x121:
                DstsE(t);
                break;
            case 0x128:
                LoMdHasDstInPos(2, t, regAt(0x2bc));
                break;
            case 0x153:
                DstsA(t);
                break;
            case 0x163:
                DstsMul(t);
                break;
            case 0x204:
                DstsD(t);
                break;
            }
        } else if (op >= 0xf3) {
            DstsMul(t);
        } else if (op == 0x18) {
            if (tls()->dcf4 != 0 && FWvmSafe.value == 0) {
                if (tls()->field_116ac != 0 || tls()->field_116b0 != 0)
                    LoUseYMMXHRegsInCall(t);
            }
            if (tls()->field_116ac != 0)
                LoAddCallXMMXHRegs(t);
        } else if (op == 0x76) {
            DstsMul(t);
        } else if (op == 0x4f) {
            DstsA(t);
        } else if (op == 0x54) {
            DstsE(t);
        } else if (op == 0x59) {
            LoMdHasDstInPos(1, t, regAt(0x6a4));
            LoMdHasDstInPos(2, t, regAt(0x7d0));
            LoMdHasDstInPos(3, t, regAt(0x708));
            LoMdHasDstInPos(4, t, regAt(0x76c));
        }
    } else if (op <= 0x20d) {
        if (op == 0x20d) {
            LoMdHasDstInPos(1, t, regAt(0x2bc));
            LoMdHasDstInPos(2, t, regAt(0xc8));
        } else if (op >= 0x206) {
            if (op <= 0x207) {
                DstsD(t);
            } else if (op == 0x20c) {
                DstsB(t);
            } else if (op == 0x209) {
                DstsB(t);
            } else if (op == 0x20a) {
                DstsC(t);
            } else if (op == 0x20b) {
                LoMdHasDstInPos(2, t, regAt(0x2bc));
                LoMdHasDstInPos(3, t, regAt(0xc8));
            }
        }
    } else {
        switch (op) {
        case 0x20e:
        case 0x20f:
            DstsC(t);
            break;
        case 0x21c:
        case 0x29c:
            LoMdHasDstInPos(1, t, regAt(0x320));
            break;
        case 0x2c4:
            LoMdHasDstInPos(1, t, regAt(0x6a4));
            LoMdHasDstInPos(2, t, regAt(0x76c));
            LoMdHasDstInPos(3, t, regAt(0x708));
            break;
        case 0x2cb:
            _ReadWriteBarrier();
            DstsD(t);
            break;
        }
    }
}

// @ 0x1019e5d0 forced 0,8,9,10,11,12,13,22,32,1,2,3,4,5,46,47,48,6,7,18,29,30,100,101,102,103,57,58,41,42,43,44,59,60,85~,49,28,15,52,53,54,55,56,65,67,68,19,20,21,23,24,25,34,66,75,72,35,36,37,38,39,73,74,76,77,50,51,40,69,70,14,71,45,61/87,88,89,90,91,92,93,94,16,26,17,27,33,31,95,96,97,98,99,104,105,106,107,108,109,110,111,86,78,79,80,81,82,62,63,64,83,84; counts entry=10000 v@1=4:5,14:900,16:5,18:5,20:5,22:5,24:5,26:5,28:5,40:5,44:900,66:5,68:5,72:5 fill; speed off
tagSYM *__fastcall LoMdGetDstRegConstraint(Tuple *t, int n)
{
    switch ((unsigned)t->opcode) {
    case 0x19:
        return REG_AT(0xce4);
    case 0x1a:
        if (((unsigned short)t->type.bits & 0xfff) == 4) {
            if (n == 0) return REG_AT(0x6a4);
            if (n == 1) return REG_AT(0x76c);
        } else {
            if (n == 0) return REG_AT(0x64);
            if (n == 1) return REG_AT(0x12c);
        }
        break;
    case 0x4f:
    case 0x153:
        if (n == 0) return REG_AT(0x320);
        if (n == 1) return REG_AT(0x2bc);
        break;
    case 0x54:
    case 0x121:
        if (n == 1) return RegGetSubReg(REG_AT(0x64), BitsOf(t), 0);
        break;
    case 0x59:
        return REG_AT(g_1003f040[n] * 0x64);
    case 0x70:
        if (n == 0) return REG_AT(0xce4);
        if (n == 1) return REG_AT(0xdac);
        break;
    case 0x76:
    case 0xf3:
    case 0xf4:
    case 0x163:
        if (((unsigned short)t->type.bits & 0xfff) == 1) {
            if (n == 0) return REG_AT(0x1324);
            if (n == 1) return REG_AT(0x1964);
        } else {
            if (n == 0) return RegGetSubReg(REG_AT(0x64), BitsOf(t), 0);
            if (n == 1) return RegGetSubReg(REG_AT(0x12c), BitsOf(t), 0);
        }
        break;
    case 0xf8:
        return RegGetSubReg(REG_AT(0x64), BitsOf(t), 0);
    case 0x128:
        if (n == 0) return REG_AT(0x64);
        if (n == 1) return REG_AT(0x2bc);
        break;
    case 0x204:
    case 0x206:
    case 0x207:
        if (n == 0) return REG_AT(0x6a4);
        if (n == 1) return REG_AT(0x76c);
        break;
    case 0x205:
        if (n == 0) return REG_AT(0x64);
        if (n == 1) return REG_AT(0x12c);
        break;
    case 0x209:
    case 0x20c:
        if (n == 0) return REG_AT(0x320);
        if (n == 1) return REG_AT(0x2bc);
        if (n == 2) return REG_AT(0xc8);
        break;
    case 0x20a:
    case 0x20e:
    case 0x20f:
        if (n == 0) return REG_AT(0x320);
        if (n == 1) return REG_AT(0xc8);
        break;
    case 0x20b:
        if (n == 0) return REG_AT(0x64);
        if (n == 1) return REG_AT(0x2bc);
        if (n == 2) return REG_AT(0xc8);
        break;
    case 0x20d:
        if (n == 0) return REG_AT(0x2bc);
        if (n == 1) return REG_AT(0xc8);
        break;
    case 0x275:
    case 0x273:
    case 0x369:
    case 0x36f:
        if (n == 0) return REG_AT(0x3840);
        break;
    case 0x272:
    case 0x274:
    case 0x368:
    case 0x36e:
        if (n == 0) return REG_AT(0x708);
        break;
    case 0x21c:
    case 0x29c:
        if (n == 0) return REG_AT(0x320);
        break;
    case 0x2c4:
        if (n == 0) return REG_AT(0x6a4);
        if (n == 1) return REG_AT(0x76c);
        if (n == 2) return REG_AT(0x708);
        break;
    case 0x2cb:
        if (n == 0) return REG_AT(0x6a4);
        if (n == 1) return REG_AT(0x76c);
        break;
    }
    return 0;
}

// An entry of the physical-register table, 0x64 bytes each.
struct RegEntry {
    char pad_0[9];
    unsigned char flags;     // 0x09
    char pad_a[0x2c - 0xa];
    int field_2c;            // 0x2c: register encoding
    char pad_30[0x64 - 0x30];
};

// A register or stack symbol of the current function.
struct tagSYM {
    char pad_0[0x20];
    unsigned long field_20;  // 0x20: register number
    char pad_24[0x34];
};

// The thread's state as code that keeps a pointer to it addresses it: 8 bytes into the block.
struct MdState {
    char pad_0[0x1195c];
    int field_1195c;         // tls_0.field_11964
};
extern __declspec(thread) MdState tls_8;

// The tuple list of a function hangs off its body record.
struct tagFUNCBody {
    char pad_0[0x1c];
    Tuple *first;            // 0x1c
};

struct tagFUNC {
    char pad_0[8];
    void *body;              // 0x08: tagFUNCBody **
    char pad_c[0x58 - 0xc];    int field_58;            // 0x58
    char pad_5c[0x74 - 0x5c];
    tagSYM *field_74;        // 0x74
    tagSYM *field_78;        // 0x78
    char pad_7c[4];
    tagSYM *field_80;        // 0x80
    char pad_84[0x98 - 0x84];
    int field_98;            // 0x98
    char pad_9c[0xac - 0x9c];
    unsigned field_ac;       // 0xac
    char pad_b0[0xe4 - 0xb0];
    unsigned field_e4;       // 0xe4
    unsigned field_e8;       // 0xe8
};

extern TupleType g_103fa808, g_103fa804, g_103fa810, g_103fa814;

Tuple *__fastcall MdmMakePushReg(int reg, Tuple *where);
Tuple *__fastcall LoMakePushReg(int reg, Tuple *where);
unsigned long __fastcall MapOpcode(unsigned long opcode);
int __fastcall MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg);
void __fastcall SsaRemoveAllUses(Tuple *t);

// Whether a call keeps the register, by the table of the machine's registers.
static __forceinline int IsCalleeSaved(unsigned reg)
{
    return ((RegEntry *)tls_0.regs)[reg].flags & 0x10;
}

// The register's bit in a function's mask of registers.
static __forceinline unsigned RegMask(unsigned reg)
{
    unsigned high = reg > 0x10 ? 0x10 : 0;
    int number = ((RegEntry *)tls_0.regs)[reg].field_2c;
    return 1u << (number + high);
}

// (reading the table's address again) The register's bit in a function's mask of registers.
static __forceinline unsigned RegMaskReread(unsigned reg)
{
    unsigned high = reg > 0x10 ? 0x10 : 0;
    int number = (*(RegEntry *volatile *)&tls_0.regs)[reg].field_2c;
    return 1u << (number + high);
}

static __forceinline unsigned Flags(tagFUNC *func)
{
    unsigned flags = func->field_e8;
    __assume(func != 0);
    return flags;
}

static __forceinline unsigned LineOf(Tuple *t)
{
    unsigned line = t->line;
    __assume(t != 0);
    return line;
}

static __forceinline void CountPush(tagFUNC *func)
{
    tls_0.field_11964++;
    func->field_98++;
}

static __forceinline void CountPushState(tagFUNC *func)
{
    MdState *state = &tls_8;
    __assume(state != 0);
    state->field_1195c++;
    func->field_98++;
}

// Takes the stack check's cookie register (0x161) off the frame pointer, after `where`.
static __forceinline Tuple *AdjustFrame(Tuple *where)
{
    where = Tuple::MakeUnary(0x1fe, g_103fa804, Tuple::MakePhysReg(5, g_103fa808), Tuple::MakePhysReg(5, g_103fa808),
                             Tuple::InsertAfter, where);
    Tuple::AppendSrc(where, Tuple::MakePhysReg(0x161, g_103fa810));
    tls_0.field_11964++;
    return where;
}

// Pushes the callee-saved registers that the prolog has to save before a call.
// @ 0x100933b0 open 86% regalloc: with `reg _number$1 ecx`, `cse L6#4 off` and `reg __tls_array$1#5 edx` every instruction but one is there (block order aside): the last block of the original reads fs:[0x2c] again, ours still has it in ecx from the second loop. Tried without success on top of these lines: every register for the six picks of __tls_array$1, every cse, copyprop, ftail and headmerge site switched off one at a time (`ftail L0#4 off` adds a read of fs:[0x2c], but in a wrong place), and 16 spellings of the last block. Reading func->field_80->field_20 before the thread's pointer with `reg t930 ecx` does give the second read, but then the two loads before it have other registers
Tuple *__fastcall SavePushCallees(tagFUNC *func, Tuple *where, int count)
{
    func->field_98 = (unsigned char)Flags(func) >> 7;
    int saved = 0;
    for (unsigned reg = 1; reg <= 0x10; reg++) {
        if ((RegAttrib[reg] & 3) == 1 && IsCalleeSaved(reg) && (func->field_ac & RegMaskReread(reg)) &&
            !MdmIsOneOfFrameRegs(func, reg))
            saved++;
    }
    count -= saved;

    if (func->field_e8 & 0x4000000) {
        where = MdmMakePushReg(6, where);
        CountPush(func);
        if (!(func->field_e4 & 0x80000)) {
            where = Tuple::MakeUnary(0x13b, g_103fa808, Tuple::MakePhysReg(6, g_103fa808), Tuple::MakePhysReg(5, g_103fa808),
                                     Tuple::InsertAfter, where);
            Tuple *p = (*(tagFUNCBody **)func->body)->first;
            do
                p = Tuple::FindNext(p, 0x16);
            while (p->opcode != 0x595);
            Tuple *except = Tuple::MakeExcept(0x577, g_103fa814);
            except->line = (unsigned short)LineOf(p);
            Tuple::AppendSrc(except, Tuple::MakePhysReg(6, g_103fa808));
            Tuple::InsertAfter(p, except);
        }
        if (func->field_e8 & 0x10000000)
            where = AdjustFrame(where);
        unsigned long r = func->field_78->field_20;
        if (r != 6 && r != 5) {
            where = MdmMakePushReg(r, where);
            CountPush(func);
        }
        r = func->field_74->field_20;
        if (r != 6 && r != 5 && func->field_74 != func->field_78) {
            where = MdmMakePushReg(r, where);
            CountPush(func);
        }
    } else {
        if (func->field_58) {
            where = MdmMakePushReg(func->field_58, where);
            CountPushState(func);
        }
        if (func->field_78->field_20 != 5) {
            where = MdmMakePushReg(func->field_78->field_20, where);
            CountPushState(func);
        }
        if (func->field_e8 & 0x10000000)
            where = AdjustFrame(where);
        if (func->field_74->field_20 != 5 && func->field_74 != func->field_78) {
            where = MdmMakePushReg(func->field_74->field_20, where);
            CountPush(func);
        }
    }

    for (unsigned reg = 1; reg <= 0x10; reg++) {
        if ((RegAttrib[reg] & 3) == 1 && IsCalleeSaved(reg) && !(func->field_ac & RegMask(reg)) &&
            !MdmIsOneOfFrameRegs(func, reg)) {
            if (count > 0) {
                count--;
            } else {
                where = LoMakePushReg(reg, where);
                where->opcode = MapOpcode(0x81);
                CountPush(func);
            }
        }
    }

    if (func->field_e4 & 0x80000) {
        MdTls *thread = &tls_0;
        __assume(thread != 0);
        unsigned long r = func->field_80->field_20;
        if (!(((RegEntry *)thread->regs)[r].flags & 0x10)) {
            where = MdmMakePushReg(r, where);
            CountPush(func);
        }
    }
    return where;
}
