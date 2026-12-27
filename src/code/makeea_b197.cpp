// build: ltcg
// makeEA: writes the ModRM byte, the SIB byte and the displacement of a memory or register operand.

struct tagSYM {
    char field_0[4];
    tagSYM *field_4;                                // 0x04
    unsigned char kind;                             // 0x08
    char field_9[3];
    tagSYM *field_c;                                // 0x0c: of an operand's register, the hardware register
    char field_10[0x10];
    unsigned long field_20;                         // 0x20: number of a hardware register, or flags
    char field_24[4];
    long offset;                                    // 0x28
    unsigned code;                                  // 0x2c: the register's number in an instruction
    char field_30[0x12];
    unsigned char field_42;                         // 0x42
    char field_43[0x21];
};

class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &a, const TupleType &b);
    __forceinline unsigned Base() const { return bits >> 12 & 0x1f; }
    __forceinline unsigned short Size() const { return *(const unsigned short *)&bits & 0xfff; }
};
extern const TupleType g_103e7368, g_103e736c, g_103e7370;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;                                     // 0x08
    int field_c;
    TupleType type;                                 // 0x10
    int field_14;
    int field_18;
    unsigned char scale;                            // 0x1c
    char field_1d[7];
    tagSYM *sym;                                    // 0x24
    tagSYM *reg;                                    // 0x28
    tagSYM *indirectSym;                            // 0x2c
    Tuple *base;                                    // 0x30
    Tuple *index;                                   // 0x34
    long disp;                                      // 0x38
};

struct tagFUNC {
    char field_0[0x50];
    int field_50;
    char field_54[4];
    int field_58;
    unsigned char field_5c;
    char field_5d[0x17];
    tagSYM *field_74;
    tagSYM *field_78;
    char field_7c[0x44];
    int field_c0;
    char field_c4[0x20];
    unsigned field_e4;
    unsigned field_e8;
};
struct ThreadState {
    char field_0[0xdccc];
    tagFUNC *func;                                  // 0xdccc
    char field_dcd0[0x113f4 - 0xdcd0];
    tagSYM *regs;                                   // 0x113f4
    char field_113f8[0x115bc - 0x113f8];
    unsigned char *Cp;                              // 0x115bc: where the next byte of code goes
};
__declspec(thread) ThreadState tls_0;

struct tagSYMBOL;
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> STls;
extern const int g_1001b2dc[5];                            // displacement size (0, 1 or 4) -> mod bits

int get_mod(Tuple *, Tuple *, int *);
int sign_extend(long);
tagSYM *get_local_base_reg(Tuple *, long *);
int immed(unsigned char, Tuple *, Tuple *, int, int, int, char);

static __forceinline int IsSigned(tagSYM *type) { return type ? type->field_42 >> 7 : 0; }

static __forceinline int SignExtend(long value) { return (char)value == value; }

// The thread's function and register table through a pointer that is known not to be null. Whether a place below reads
// them so or as a plain member of tls_0 is found by trying: it decides which reads share one register in the forced build.
static __forceinline tagFUNC *FuncOf(ThreadState *s) { __assume(s != 0); return s->func; }
static __forceinline int FrameReg(tagFUNC *f) { __assume(f != 0); return f->field_58; }
static __forceinline tagSYM *RegsOf(ThreadState *s) { __assume(s != 0); return s->regs; }

// The body of get_local_base_reg where it stands inline, once in makeEA (0) and once in Mod<1> (1). The two say the same
// and differ only in how and when they read the thread's state. `place`, here and below, is not from the original: it gives every
// copy a name of its own, so that each can have its own branch counts.
template <int place> static __forceinline tagSYM *LocalBase(Tuple *op, long *out);
template <> static __forceinline tagSYM *LocalBase<0>(Tuple *op, long *out)
{
    tagSYM *sym;
    long disp;
    if (op->opcode == 0x4fc) {
        sym = op->sym;
        disp = 0;
    } else {
        sym = op->indirectSym;
        disp = op->disp;
    }
    disp += sym->offset;
    tagSYM *base;
    if (sym->kind == 5 || IsSigned(sym->field_c->field_4))
        base = tls_0.func->field_78;
    else
        base = FuncOf(&tls_0)->field_74;
    if (FrameReg(FuncOf(&tls_0))) {
        long d = disp - tls_0.func->field_50;
        if (disp < -128 || disp > 127 || d >= -128 && d <= 127) {
            disp = d;
            base = &RegsOf(&tls_0)[FuncOf(&tls_0)->field_58];
        }
    } else if (!(FuncOf(&tls_0)->field_e4 & 0x80000) && (tls_0.func->field_e8 & 0x4000000) && !(tls_0.func->field_5c & 1)) {
        if (base != &tls_0.regs[6]) {
            long d = disp - FuncOf(&tls_0)->field_c0;
            if ((disp < -128 || disp > 127) && d >= -128 && d <= 127) {
                disp = d;
                base = &RegsOf(&tls_0)[6];
            }
        }
    }
    if (out)
        *out = disp;
    return base;
}

template <> static __forceinline tagSYM *LocalBase<1>(Tuple *op, long *out)
{
    tagSYM *sym;
    long disp;
    if (op->opcode == 0x4fc) {
        sym = op->sym;
        disp = 0;
    } else {
        sym = op->indirectSym;
        disp = op->disp;
    }
    disp += sym->offset;
    tagSYM *base;
    if (sym->kind == 5 || IsSigned(sym->field_c->field_4))
        base = FuncOf(&tls_0)->field_78;
    else
        base = FuncOf(&tls_0)->field_74;
    if (FuncOf(&tls_0)->field_58 != 0) {
        long d = disp - tls_0.func->field_50;
        if (disp < -128 || disp > 127 || d >= -128 && d <= 127) {
            disp = d;
            base = &tls_0.regs[tls_0.func->field_58];
        }
    } else if (!(tls_0.func->field_e4 & 0x80000) && (FuncOf(&tls_0)->field_e8 & 0x4000000) && !(tls_0.func->field_5c & 1)) {
        tagSYM *frame = &tls_0.regs[6];
        if (base != frame) {
            long d = disp - tls_0.func->field_c0;
            if ((disp < -128 || disp > 127) && d >= -128 && d <= 127) {
                disp = d;
                base = frame;
            }
        }
    }
    if (out)
        *out = disp;
    return base;
}

// As in savant_b152.cpp: with the body here the compiler knows that the first argument is not read and that the address
// of `size` is not kept. It stays a call where makeEA calls it. (immed has no body here: a stand-in that does not read
// `extra` made the compiler drop the constant argument too, which the original passes.)
__declspec(noinline) int get_mod(Tuple *, Tuple *op, int *size)
{
    tagSYM *sym = op->opcode == 0x4fc ? op->sym : op->indirectSym;
    if (!sym) {
        long disp = op->disp;
        if (disp || op->base->reg->field_c->field_20 == 0xe || op->base->reg->field_c->field_20 == 6)
            *size = SignExtend(disp) ? 1 : 4;
        else
            *size = 0;
    } else if (op->opcode == 0x4fc || op->opcode == 0x500) {
        long disp;
        tagSYM *base = get_local_base_reg(op, &disp);
        if (disp || base == &tls_0.regs[6] || base == &tls_0.regs[14])
            *size = SignExtend(disp) ? 1 : 4;
        else
            *size = 0;
    } else {
        tagSYM *type = sym->field_c->field_4;
        if (type && (type->field_20 & 0x1000) && (tagSYMBOL *)type->field_c == STls.value)
            *size = 1;
        else
            *size = 4;
    }
    return g_1001b2dc[*size];
}

// The body of get_mod where it stands inline: in case 0x4fc (1) and in case 0x4fe (2). The first has get_local_base_reg
// inline and calls sign_extend for an operand without a symbol, the second calls both for a local.
template <int place> static __forceinline tagSYM *LocalBaseAt(Tuple *op, long *out) { return get_local_base_reg(op, out); }
template <> static __forceinline tagSYM *LocalBaseAt<1>(Tuple *op, long *out) { return LocalBase<1>(op, out); }
template <int place, int direct> static __forceinline int SignExtendAt(long value) { return SignExtend(value); }
template <> static __forceinline int SignExtendAt<1, 1>(long value) { return sign_extend(value); }
template <> static __forceinline int SignExtendAt<2, 0>(long value) { return sign_extend(value); }

template <int place> static __forceinline int Mod(Tuple *op, int *size);
template <> static __forceinline int Mod<1>(Tuple *op, int *size)
{
    tagSYM *sym = op->opcode == 0x4fc ? op->sym : op->indirectSym;
    if (!sym) {
        long disp = op->disp;
        if (disp || op->base->reg->field_c->field_20 == 0xe || op->base->reg->field_c->field_20 == 6)
            *size = SignExtendAt<1, 1>(disp) ? 1 : 4;
        else
            *size = 0;
    } else if (op->opcode == 0x4fc || op->opcode == 0x500) {
        long disp;
        tagSYM *base = LocalBaseAt<1>(op, &disp);
        if (disp || base == &tls_0.regs[6] || base == &tls_0.regs[14])
            *size = SignExtendAt<1, 0>(disp) ? 1 : 4;
        else
            *size = 0;
    } else {
        tagSYM *type = sym->field_c->field_4;
        if (type && (type->field_20 & 0x1000) && (tagSYMBOL *)type->field_c == STls.value)
            *size = 1;
        else
            *size = 4;
    }
    return g_1001b2dc[*size];
}

template <> static __forceinline int Mod<2>(Tuple *op, int *size)
{
    tagSYM *sym = op->opcode == 0x4fc ? op->sym : op->indirectSym;
    if (!sym) {
        long disp = op->disp;
        if (disp || op->base->reg->field_c->field_20 == 0xe || op->base->reg->field_c->field_20 == 6)
            *size = SignExtendAt<2, 1>(disp) ? 1 : 4;
        else
            *size = 0;
    } else if (op->opcode == 0x4fc || op->opcode == 0x500) {
        long disp;
        tagSYM *base = LocalBaseAt<2>(op, &disp);
        if (disp || base == &tls_0.regs[6] || base == &tls_0.regs[14])
            *size = SignExtendAt<2, 0>(disp) ? 1 : 4;
        else
            *size = 0;
    } else {
        tagSYM *type = sym->field_c->field_4;
        if (type && (type->field_20 & 0x1000) && (tagSYMBOL *)type->field_c == STls.value)
            *size = 1;
        else
            *size = 4;
    }
    return g_1001b2dc[*size];
}

static __forceinline bool IsSmallVector(const TupleType &type)
{
    return type.Base() == 0xc && type.Size() <= 0x10 || type.Base() == 0xd && type.Size() <= 0x10 ||
           type.Base() == 0xe && type.Size() <= 0x10;
}

// The hardware register of an index operand: a vector register stands for itself.
template <int place> static __forceinline tagSYM *IndexReg(Tuple *t)
{
    tagSYM *reg = t->reg;
    const TupleType &type = t->type;
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368) || IsSmallVector(type))
        return reg;
    return reg->field_c;
}

// The same with EquivType's body in place of the calls.
template <int place> static __forceinline tagSYM *IndexRegInline(Tuple *t)
{
    tagSYM *reg = t->reg;
    const TupleType &type = t->type;
    if (type.bits == g_103e7370.bits || type.bits == g_103e736c.bits || type.bits == g_103e7368.bits || IsSmallVector(type))
        return reg;
    return reg->field_c;
}

// Writes a byte of code. Three places in makeEA do the same through a local `state`, which gives the address of the thread's
// state its own register there; in case 0x4fc the two branches then end in the same instruction, which they share.
#define EMIT(byte) *tls_0.Cp++ = (unsigned char)(byte)

#define REX_REG()          \
    if (reg > 7) {         \
        if (reg < 0x10)    \
            rex |= 4;      \
        else               \
            rex |= 0x40;   \
    }

// @ 0x100c2d20 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,54,107,53,64,65,66,55,56,82,83,52,57,58,59,67,68,69,60,61,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,71,72,62,63,70,73,74,75,76,77,79,80,81,105,115,116,118,123,124,125,126,127,128,129,130,131,132,133,134,154,114,111,112,113,78,135,136,137,138,139,140,141,142,143,144,145,146,117,122,155,121,148,149,159,147,151,119,120,160,150,168,156,110,167,166,164,165/215,216,217,218,219,220,209,210,211,212,213,214,196,197,198,199,200,201,202,203,204,205,206,207,208,108,109,190,191,192,193,194,195,221,169,170,171,172,173,174,175,152,161,162,163,153,176,177,178,179,180,181,182,183,157,158,106,184,185,186,187,188,189; lines docs/forced/100c2d20.txt
void makeEA(Tuple *instr, Tuple *op, int number, char *allRex, int extra, unsigned char flag)
{
    int size;
    int reg = number;
    if (number > 0xf)
        number -= 0xf;
    int modrm = (number & 7) << 3;
    unsigned char rex = 0;

    switch (op->opcode) {
    case 0x4fb: {
        int code = op->reg->code;
        if (code > 7) {
            if (code >= 0x10) {
                code -= 0xf;
                rex = 0x40;
            } else {
                rex = 1;
            }
        }
        EMIT(code % 8 | modrm | 0xc0);
        REX_REG();
        *allRex |= rex;
        return;
    }
    case 0x4fc: {
        tagSYM *base = LocalBase<0>(op, 0);
        int code = base->code;
        if (base == &RegsOf(&tls_0)[5]) {
            EMIT(Mod<1>(op, &size) | modrm | 4);
            ThreadState *state = &tls_0;
            *state->Cp++ = (unsigned char)((code & 7) << 3 | code & 7);
        } else {
            ThreadState *state = &tls_0;
            *state->Cp++ = (unsigned char)(get_mod(instr, op, &size) | code & 7 | modrm);
        }
        if (code > 7)
            rex |= 1;
        REX_REG();
        break;
    }
    case 0x4fd:
    case 0x502:
    case 0x505:
    case 0x506:
        EMIT(modrm | 5);
        size = 4;
        REX_REG();
        break;
    case 0x4fe: {
        int code = op->base->reg->field_c->code;
        if (op->base->reg->field_c->field_20 == 5 || op->base->reg->field_c->field_20 == 0xd) {
            EMIT(get_mod(instr, op, &size) | modrm | 4);
            unsigned char stack = tls_0.regs[5].code & 7;
            EMIT(stack << 3 | stack);
        } else {
            ThreadState *state = &tls_0;
            *state->Cp++ = (unsigned char)(Mod<2>(op, &size) | code & 7 | modrm);
        }
        if (code > 7)
            rex |= 1;
        REX_REG();
        break;
    }
    case 0x4ff: {
        if (IndexRegInline<0>(op->index)->field_20 == 5) {
            Tuple *t = op->base;
            op->base = op->index;
            op->index = t;
        }
        int index = IndexRegInline<1>(op->index)->code;
        int base = op->base->reg->field_c->code;
        EMIT(get_mod(instr, op, &size) | modrm | 4);
        EMIT((op->scale << 3 | index & 7) << 3 | base & 7);
        if (base > 7)
            rex |= 1;
        REX_REG();
        if (index > 7)
            rex |= 2;
        break;
    }
    case 0x500: {
        tagSYM *base = get_local_base_reg(op, 0);
        int index = IndexReg<0>(op->index)->code;
        EMIT(get_mod(instr, op, &size) | modrm | 4);
        EMIT((op->scale << 3 | index & 7) << 3 | base->code & 7);
        if (base->code > 7)
            rex |= 1;
        REX_REG();
        if (index > 7)
            rex |= 2;
        break;
    }
    case 0x501: {
        int index = IndexReg<1>(op->index)->code;
        EMIT(modrm | 4);
        EMIT((op->scale << 3 | index & 7) << 3 | 5);
        size = 4;
        if (index > 7)
            rex |= 2;
        REX_REG();
        break;
    }
    case 0x504:
        EMIT(modrm | 4);
        EMIT(0x25);
        size = 4;
        REX_REG();
        break;
    default:
        __assume(0);
    }
    *allRex |= rex;
    immed(flag, instr, op, size, 0, extra, *allRex);
}
