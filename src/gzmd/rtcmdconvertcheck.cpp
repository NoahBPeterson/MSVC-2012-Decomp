// Inserts a call to the runtime check of a narrowing conversion that loses data.
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;                 // 0x10
    char field_14[0x1c];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
};
struct TLSSTATE {
    char field_0[0xdcd0];
    int rtcConvert;                 // 0xdcd0
};
extern __declspec(thread) TLSSTATE tls_8;
extern TupleType g_103fa6f8;
Tuple *RtcMDGetOverflowFnName(Tuple *);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long MapOpcode(unsigned long);
Tuple *LoLowerTuple(Tuple *);
// @ 0x10154ff0 forced 0,1,4/2,3
int RtcMDConvertCheck(Tuple *t)
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    Tuple *src = t->src;
    if (!state->rtcConvert)
        return 0;
    if (t->type.size() >= src->type.size())
        return 0;
    Tuple *name = RtcMDGetOverflowFnName(t);
    Tuple *value = Tuple::MakeTmpUnary(0x50d, src->type, src, Tuple::InsertBefore, t);
    Tuple *call = Tuple::MakeCall(0x545, g_103fa6f8, 0, name, 4, Tuple::InsertAfter, value);
    Tuple::AppendSrc(call, value->dst);
    Tuple::AppendDst(call, LoMakeTmpVarReg(t->type));
    Tuple::ReplaceSrc(t, src, call->dst);
    t->opcode = MapOpcode(0x510);
    LoLowerTuple(call);
    LoLowerTuple(t);
    return 1;
}
