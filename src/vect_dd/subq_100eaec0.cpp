// Extracting one loop bound of a dependence-test loop.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct LoopLur;
class Tuple {
public:
    char field_0[0x10];
    TupleType type;
    char field_14[0x14];
    __int64 value;
    char field_30[0xc];
    LoopLur *loopInfo;
    static __int64 FixIval(__int64, TupleType);
};

struct IVInfo {
    IVInfo *next;              // 0x0
    Tuple *field_4;            // 0x4
    Tuple *field_8;            // 0x8
    int field_c;               // 0xc
    Tuple *field_10;           // 0x10
};

struct LoopLur {
    char field_0[0x39];
    unsigned char field_39;    // 0x39
    char field_3a[0xa8 - 0x3a];
    IVInfo *field_a8;          // 0xa8
    IVInfo *field_ac;          // 0xac
};

class DataDependence {
    static int __fastcall DD_ExtractLoopBound(Tuple *loop, bool upper, int index, int level);
public:
    static int DD_DeriveDoLoopLevelFromIv(Tuple *);
};

// @ 0x100eaec0 forced 0,1,3,4,5,6,7,15,17,18,22,23,2,8,10,11,13,14,16,19,21,9,12/20
int __fastcall DataDependence::DD_ExtractLoopBound(Tuple *loop, bool upper, int index, int level)
{
    LoopLur *lur = loop->loopInfo;
    IVInfo *iv = upper ? lur->field_ac : lur->field_a8;
    if (level == 0) {
        // Keep the type from the first read and fetch the value at the call.
        Tuple *bound = iv->field_8;
        if (bound) {
            if (!iv->field_c) {
                if (!upper)
                    return (int)Tuple::FixIval(iv->field_8->value, bound->type);
                if (lur->field_39 == 5)
                    return (int)Tuple::FixIval(iv->field_8->value, bound->type);
                if (lur->field_39 == 3)
                    return (int)((unsigned)Tuple::FixIval(iv->field_8->value, bound->type) - 1);
                return (int)0x80000000;
            }
        } else if (!iv->field_c)
            return 0;
        return upper ? 0x7fffffff : (int)0x80000000;
    }

    do {
        if (iv->field_4 && DD_DeriveDoLoopLevelFromIv(iv->field_4) == level) {
            Tuple *factor = iv->field_10;
            if (factor)
                return (int)Tuple::FixIval(iv->field_10->value, factor->type);
            return 1;
        }
        iv = iv->next;
    } while (iv);
    return 0;
}
