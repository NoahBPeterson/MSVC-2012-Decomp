class TupleType {
public:
    unsigned value;
    unsigned short Size() const { return (unsigned short)value & 0xfff; }
    unsigned Kind() const { return (value >> 12) & 0x1f; }
    int Is128(unsigned kind) const { return Kind() == kind && Size() <= 16; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};
class Tuple;
struct Definition {
    char field_0[0x18];
    Tuple *instr;
};
class Tuple {
public:
    char field_0[0x10];
    TupleType type;
    int field_14;
    Tuple *source;
    char field_1c[8];
    Definition *def;
    char field_28[0xc];
    Tuple *dst;
};
extern const TupleType g_103e7368;
extern const TupleType g_103e736c;
extern const TupleType g_103e7370;

// Finds the vector a scalar was taken from, or the operand itself when it is already a vector.
// @ 0x101755b0 forced 0,1,2,3,5,7,9,11,8,10,6,4
Tuple *VECT_CgGetVectorSource(Tuple *t)
{
    if (TupleType::EquivType(t->type, g_103e7370) || TupleType::EquivType(t->type, g_103e736c)
        || TupleType::EquivType(t->type, g_103e7368) || (t->type.Kind() == 0xc && t->type.Size() <= 16)
        || (t->type.Kind() == 0xd && t->type.Size() <= 16) || (t->type.Kind() == 0xe && t->type.Size() <= 16))
        return t;
    return t->def->instr->source->dst;
}
