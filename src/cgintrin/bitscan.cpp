// Lowers _BitScanForward / _BitScanReverse intrinsics into UTC tuples.
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;    // 0x0c
    char pad_0d[0x0b];
    Tuple *value;          // 0x18
    char pad_1c[0x08];
    tagSYM *sym;           // 0x24
    tagSYM *reg;           // 0x28
    char pad_2c[0x08];
    Tuple *dst;            // 0x34
    static Tuple *__fastcall MakeTmpReg(TupleType type);
    static Tuple *__fastcall AppendDst(Tuple *instr, Tuple *dst);
    static Tuple *__fastcall MakeReg(unsigned long op, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b, unsigned int pas, unsigned char flags);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *pos);
};

struct tagSYM {
    char pad_00[0x08];
    unsigned char kind_8;  // 0x08
    char pad_09[0x0f];
    Tuple *value;          // 0x18
};

Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
Tuple *__fastcall LoForceOprToType(Tuple *arg, Tuple *instr, TupleType type);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
void __fastcall InsertBefore(Tuple *a, Tuple *b);
unsigned int __fastcall MscGetDstPasIndex(Tuple *instr);

extern TupleType g_103fa5dc;
extern TupleType g_103fa5e4;
extern TupleType g_103fa5e8;
extern TupleType g_103fa608;
extern const unsigned long SymExtractOpcode[];

extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) int tls_dcf4;
extern int FWvmSafe;

// @ 0x10249400 open 82% regalloc: whole body (648B vs 635B); every call, flag, offset, and SymExtractOpcode lookup matches; only ebx/esi/edi register choices and TLS add edx,8 struct offset differ
Tuple *__fastcall CgiBitScan(Tuple *instr, TupleType type, unsigned long op, Tuple **args)
{
    int hasDst = (instr->dst && instr->dst->kind != 0xb) ? 1 : 0;
    Tuple *tmp = LoMakeTmpVarReg(type);
    Tuple *res = Tuple::MakeUnary(op, type, tmp, LoForceOprToType(args[1], instr, type), InsertBefore, instr);
    Tuple *cc;
    if (hasDst) {
        cc = Tuple::MakeTmpReg(g_103fa608);
        cc->sym->value = res;
        cc->reg = (tagSYM *)(tls_113f4 + 0x89e4);
        Tuple::AppendDst(res, cc);
    }

    Tuple *ret;
    if (args[0]->kind == 3) {
        TupleType ty = g_103fa5e4;
        tagSYM *sym = args[0]->sym;
        tagSYM *s1 = SymMakeEquiv(sym, ty, ty.bits & 0xfff, 0);
        ret = Tuple::MakeUnary(
            0x13b,
            ty,
            Tuple::MakeSym(SymExtractOpcode[sym->kind_8], ty, s1),
            Tuple::MakeReg(0x4fb, ty, SymMakeEquiv(tmp->sym, ty, ty.bits & 0xfff, 0), 0),
            InsertBefore,
            instr);
    } else {
        Tuple *addr = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, addr, args[0], InsertBefore, instr);
        unsigned int pas = (tls_dcf4 && !FWvmSafe) ? MscGetDstPasIndex(instr) : 0;
        ret = Tuple::MakeUnary(
            0x13b,
            g_103fa5e4,
            Tuple::MakeIndir(0x4fe, g_103fa5e4, 0, 0, addr, 0, pas, 0xff),
            Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(tmp->sym, g_103fa5e4, 4, 0), 0),
            InsertBefore,
            instr);
    }

    if (hasDst) {
        ret = Tuple::MakeUnary(
            0x27b,
            g_103fa5dc,
            Tuple::MakeReg(0x4fb, g_103fa5dc, SymMakeEquiv(instr->dst->sym, g_103fa5dc, 1, 0), 0),
            cc,
            InsertBefore,
            instr);
    }
    return ret;
}
