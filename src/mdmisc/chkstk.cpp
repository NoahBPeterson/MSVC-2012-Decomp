// Growing the stack by an amount that may need its pages touched (mdmisc.obj).
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103fa808;        // the type of an address
extern TupleType g_103fa810;        // the type of the condition codes

struct tagSYMBOL;
struct tagSYM {
    unsigned char field_0[0x64];
};
struct ThreadState {
    unsigned char field_0[0x10734];
    int probe;                      // 0x10734
    unsigned char field_10738[0x113ec - 0x10738];
    tagSYM *registers;              // 0x113ec (0x113f4 of the thread's block)
};
extern __declspec(thread) ThreadState tls_8;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c: 7 a constant
    unsigned char flags;            // 0x0d: bit 0: an instruction
    unsigned char field_e[0x28 - 0xe];
    union {
        tagSYM *reg;                // 0x28
        struct { unsigned long low, high; } value;
    };

    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBinary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *left, Tuple *right,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *address, unsigned char convention,
                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeCodeAddr(unsigned long opcode, tagSYMBOL *symbol);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
};

tagSYMBOL *libentry(const char *name, int, unsigned long);
Tuple *LoMakeTmpVarReg(TupleType type);

Tuple *LoMakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *address, unsigned char convention,
                  void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
int MdmNeedChkstk(unsigned __int64 size);

enum { REG_AX = 1, REG_SP = 5, REG_R10 = 0xb, REG_R11 = 0xc, REG_FLAGS = 0x161 };

// Subtracts size from the stack pointer in front of `where`; a call of __chkstk goes first unless size is a constant
// that needs none. Returns the subtraction.
// @ 0x100e8a90 forced conv ?LoMakeCall@@YIPAVTuple@@KVTupleType@@PAV1@1EP6IX11@Z1@Z dead=0,4,5; conv ?MakeCodeAddr@Tuple@@SIPAV1@KPAUtagSYMBOL@@@Z align; frame align on
Tuple *MdmGenChkstk(Tuple *size, Tuple *where)
{
    Tuple *amount = LoMakeTmpVarReg(g_103fa808);
    ThreadState *state = &tls_8;
    __assume(state != 0);
    amount->reg = &state->registers[REG_AX];
    Tuple *last = Tuple::MakeUnary(0x13b, g_103fa808, amount, size, Tuple::InsertBefore, where);
    // volatile, and the assumption: the original reads the kind into a register before it compares it.
    unsigned char kind = *(volatile unsigned char *)&size->kind;
    __assume(kind <= 0x1f);
    if (kind != 7 || MdmNeedChkstk(*(unsigned __int64 *)&size->value)) {
        tagSYMBOL *chkstk = libentry("__chkstk", 0, 0);
        last = LoMakeCall(0, g_103fa808, Tuple::MakePhysReg(REG_FLAGS, g_103fa810),
                          Tuple::MakeCodeAddr(0x505, chkstk), 0, Tuple::InsertBefore, where);
        Tuple::AppendSrc(last, amount);
        Tuple::AppendDst(last, Tuple::MakePhysReg(REG_R10, g_103fa808));
        Tuple::AppendDst(last, Tuple::MakePhysReg(REG_R11, g_103fa808));
    }
    Tuple *grow = Tuple::MakeBinary(0x29e, g_103fa808, Tuple::MakePhysReg(REG_SP, g_103fa808),
                                    Tuple::MakePhysReg(REG_SP, g_103fa808), amount, Tuple::InsertAfter, last);
    Tuple::AppendDst(grow, Tuple::MakePhysReg(REG_FLAGS, g_103fa810));
    return grow;
}
