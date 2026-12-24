// Lowering: the pushes of callee-saved registers before a call (lower.obj).
// The classes are declared here and not taken from tuple.h: the copy of a TupleType has to be __forceinline, as c2
// calls the copy constructor instead when the function is compiled with a profile.
class Tuple;
struct tagFUNC;
struct tagSYM;

class TupleType {
public:
    unsigned bits;                                          // bits 0..11: size, 12..16: base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    int vtable;
    Tuple *next;                                            // 0x04
    int opcode;                                             // 0x08
    unsigned char kind, flags, field_e, condition;          // 0x0c
    TupleType type;                                         // 0x10
    int field_14, field_18, field_1c;
    unsigned short line;                                    // 0x20

    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeExcept(unsigned long code, TupleType type);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *AppendSrc(Tuple *a, Tuple *b);
    static void InsertAfter(Tuple *where, Tuple *t);
};

struct MdTls {
    char pad_0[0x113f4];
    tagSYM *regs;                                           // 0x113f4, the machine register table
    char pad_113f8[0x11964 - 0x113f8];
    int field_11964;                                        // 0x11964
};
extern __declspec(thread) MdTls tls_0;
extern const unsigned long RegAttrib[];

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
// @ 0x100933b0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,15,16,17,18,13,14,21,22,23,24,25,26,29,30,28,19,20,27,44,45,46/47,48,31,32,33,34,35,36,37,38,39,40,41,42,43,49; counts entry=2827 fill L4=2827/42405 L6#1=22616/22616 L6#2=16543/6073 L6#3=5229/844 L6#4=0/844 L11=2826/1 L14=0/0 L20=0/0 L26=0/0 L29#1=0/0 L29#2=0/0 L34#1=0/0 L34#2=0/0 L34#3=0/0 L39=2690/137 L43=2826/1 L47=2827/0 L49#1=2826/1 L49#2=1/0 L57#1=22616/22616 L57#2=16543/6073 L57#3=844/5229 L57#4=137/5092 L58=3295/1797 L68=2822/5 L72=5/0; speed off; reg _number$1 ecx; cse L6#4 off; reg __tls_array$1#5 edx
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
