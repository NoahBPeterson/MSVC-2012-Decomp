// @ 0x100c3d80 forced 0,1,2,11,17,18,12,16,4,5,19,20,6,7,8,9,13,14,15,3,10/21,22,23,26,27,24,25,28; speed off; counts entry=1000 fill; cse L20#5 off; cse L26#5 off; reg t405 edi
// get_local_base_reg: the base register symbol and displacement of a local-variable operand.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYM;
class Tuple;
struct tagFUNC;

class Tuple {
public:
    void *vtable;              // 0
    Tuple *next;               // 4
    int opcode;                // 8
    char pad_c[0x18];
    tagSYM *sym;               // 24
    char pad_28[4];
    tagSYM *indirectSym;       // 2c
    char pad_30[8];
    int field_38;              // 38
    char pad_3c[6];
    unsigned char field_42;    // 42
};

struct tagSYM {
    char field_0[8];
    unsigned char field_8;     // 8
    char field_9[3];
    Tuple *field_c;            // c
    char field_10[0x18];
    int offset;                // 28
    char field_2c[0x64 - 0x2c];
};

struct tagFUNC {
    char field_0[0x50];
    int field_50;              // 50
    char field_54[4];
    int field_58;              // 58
    unsigned char field_5c;    // 5c
    char field_5d[0x17];
    tagSYM *field_74;          // 74
    tagSYM *field_78;          // 78
    char field_7c[0x44];
    int field_c0;              // c0
    char field_c4[0x20];
    unsigned field_e4;         // e4
    unsigned field_e8;         // e8
};

struct TlsState {
    char pad_0[0xdccc];
    tagFUNC *func;             // dccc
    char pad_dcd0[0x113f4 - 0xdcd0];
    tagSYM *regs;       // 113f4
};
extern __declspec(thread) TlsState tls_0;

// The barrier keeps a value the compiler would otherwise fold into the test, as the original has it.
static __forceinline int flag7(Tuple *t) { int v = t->field_42 >> 7; _ReadWriteBarrier(); return v; }
static __forceinline bool IsByte(int v) { return v >= -128 && v <= 127; }

// Accessors with their assertion: each use reads the field again, as in the original.
static __forceinline tagFUNC *FuncOf(TlsState *s) { __assume(s != 0); return s->func; }
static __forceinline int FrameReg(tagFUNC *f) { __assume(f != 0); return f->field_58; }

tagSYM *__fastcall get_local_base_reg(Tuple *t, long *out)
{
    tagSYM *base;
    int disp;
    if (t->opcode == 0x4fc) {
        base = t->sym;
        disp = 0;
    } else {
        base = t->indirectSym;
        disp = t->field_38;
    }
    disp += base->offset;

    tagSYM *reg;
    if (base->field_8 == 5 || base->field_c->next && flag7(base->field_c->next))
        reg = FuncOf(&tls_0)->field_78;
    else
        reg = FuncOf(&tls_0)->field_74;

    if (FrameReg(tls_0.func)) {
        int d = disp - tls_0.func->field_50;
        if (disp < -128 || disp > 127 || d >= -128 && d <= 127) {
            reg = &tls_0.regs[FrameReg(tls_0.func)];
            disp = d;
        }
    } else if (!(tls_0.func->field_e4 & 0x80000) && (tls_0.func->field_e8 & 0x4000000)
            && !(tls_0.func->field_5c & 1)) {
        tagSYM *sp = &tls_0.regs[6];
        if (reg != sp) {
            int d = disp - tls_0.func->field_c0;
            if ((disp < -128 || disp > 127) && d >= -128 && d <= 127) {
                disp = d;
                reg = sp;
            }
        }
    }
    if (out)
        *out = disp;
    return reg;
}
