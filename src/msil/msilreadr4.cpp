// build: ltcg /Ob1 /GS
// Reads a four-byte float operand into a float constant tuple.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; unsigned long token; };
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakeFloatConst(TupleType, struct s_realt *);
};
#pragma pack(push, 4)
struct s_realt {
    double value;
    short field_8;
    short precision;
};
#pragma pack(pop)
struct tagCILMETASCOPE;
struct MsilState { char field_0[0x129a8]; int noConsts; };
struct MsilTls { int field_0[2]; MsilState state; };
__declspec(thread) MsilTls tls_0;
extern TupleType g_103fa194;
extern "C" {
__declspec(noinline) int __cdecl _FMr4_rt(const float *src, s_realt *out)
{
    out->value = *src;
    out->precision = 4;
    return 0;
}
__declspec(noinline) int __cdecl _FMr8_rt(const double *src, s_realt *out)
{
    out->value = *src;
    out->precision = 8;
    return 0;
}
}
// @ 0x10200360 exact
Tuple *MSILReadR4(tagCILMETASCOPE *scope, unsigned char **pp, unsigned *counter)
{
    MsilState *state = &tls_0.state;
    Tuple *t = 0;
    if (!state->noConsts) {
        float value = *(float *)*pp;
        s_realt real;
        _FMr4_rt(&value, &real);
        t = Tuple::MakeFloatConst(g_103fa194, &real);
    }
    *counter -= 4;
    *pp += 4;
    return t;
}
