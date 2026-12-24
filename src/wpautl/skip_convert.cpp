class TupleType {
public:
    union {
        unsigned bits;
        unsigned short size : 12;
    };
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 31; }
};
class Tuple {
public:
    char field_0[0x10];
    TupleType type;
    char field_14[0x1c];
    Tuple *src, *dst;
};

static __forceinline int IsFloat(unsigned base)
{
    int isFloat = base == 5;
    __assume(base < 32);    // after the test, which keeps the two tests in the order they are written
    return isFloat;
}

// @ 0x1012dec0 forced 0,2,3,4,5,7,8,6,1; reg _src$1 ebx; reg t193 di; prio _rbase$1 1; reg _input$1#2 ecx; order 0 10 < 8
int WpaRangeCanSkipConvert(Tuple *instr)
{
    Tuple *src = instr->src, *dst = instr->dst;
    if (dst->type.size < src->type.size)
        return 0;
    unsigned result = dst->type.bits, rbase = (result >> 12) & 31;
    int resultIsFloat = IsFloat(rbase);
    unsigned input = src->type.bits, ibase = (input >> 12) & 31;
    int inputIsFloat = IsFloat(ibase);
    if (inputIsFloat ^ resultIsFloat)
        return 0;
    if (((1u << rbase) & 0x1e) && ((1u << ibase) & 0x1e) &&
        dst->type.size == src->type.size && result != input)
        return 0;
    return 1;
}
