// Lowering of SLWPCB intrinsic (cgintrin.obj).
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
    char pad_0d[0x03];
    TupleType type;        // 0x10
    char pad_14[0x20];
    Tuple *dst;            // 0x34

    static void __fastcall InsertBefore(Tuple *a, Tuple *b);
    static void __fastcall InsertAfter(Tuple *a, Tuple *b);
    static Tuple *__fastcall AppendSrc(Tuple *instr, Tuple *src);
    static Tuple *__fastcall AppendDst(Tuple *instr, Tuple *dst);
    static Tuple *__fastcall MakeSymSet(unsigned int pas);
    static Tuple *__fastcall MakeExcept(unsigned long op, TupleType type);
    static Tuple *__fastcall MakeTmpInstrNoSrc(unsigned long op, TupleType type, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *pos);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *pos);
};

extern TupleType g_103fa5bc;
extern TupleType g_103fa5ec;

// @ 0x1024a040 exact
Tuple *__fastcall CgiExpandSLWPCB(Tuple *self, Tuple **args)
{
    (void)args;
    Tuple *tmp = Tuple::MakeTmpInstrNoSrc(0x46c, self->type, Tuple::InsertBefore, self);
    Tuple *result;
    if (self->dst && self->dst->kind != 0xb) {
        result = Tuple::MakeUnary(0x13b, g_103fa5bc, self->dst, tmp->dst, Tuple::InsertBefore, self);
    } else {
        Tuple *except = Tuple::MakeExcept(0x577, g_103fa5ec);
        Tuple::AppendSrc(except, tmp->dst);
        Tuple::InsertAfter(self, except);
        result = except;
    }
    Tuple::AppendSrc(tmp, Tuple::MakeSymSet(1));
    Tuple::AppendDst(tmp, Tuple::MakeSymSet(1));
    return result;
}
