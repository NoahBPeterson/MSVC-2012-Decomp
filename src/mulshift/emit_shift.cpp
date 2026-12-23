struct msnode;
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    char field_0[0x10];
    TupleType type;
    char field_14[0x20];
    Tuple *dst;
    static Tuple *MakeIntConst(TupleType, __int64);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *,
                                void (*)(Tuple *, Tuple *), Tuple *);
};
extern TupleType g_103e81bc;
extern __declspec(thread) msnode **tls_f600;
msnode *MsLookup(msnode **, __int64);
__int64 MsEmitCode(msnode *, Tuple **, Tuple *);

// @ 0x10195d00 forced 0,1,2,3,4,6,5; conv ?MsLookup@@YIPAUmsnode@@PAPAU1@_J@Z align; frame align on
void MsEmitShift(__int64 target, __int64 value, Tuple **result, Tuple *where)
{
    unsigned shift = 0;
    do {
        value <<= 1;
        ++shift;
    } while (target != value);
    if (shift <= 3) {
        MsEmitCode(MsLookup(tls_f600, 1i64 << shift), result, where);
    } else {
        Tuple *count = Tuple::MakeIntConst(g_103e81bc, shift);
        *result = Tuple::MakeTmpBinary(0x530, where->type, *result, count,
                                       Tuple::InsertBefore, where)->dst;
    }
}
