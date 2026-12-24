// The range of a negated comparison, turned into a plain one (wpautl).
// build: ltcg
struct s_realt {
    double value;
    short field_8, precision;
};

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103f9884;                            // wpautl's 64-bit integer type (0x1008)

class Tuple {
public:
    static __int64 MaxValForType(TupleType type);
    static __int64 MinValForType(TupleType type);
};

enum FPMOperation { FPM_NEGATE_RANGE = 0x21 };
unsigned char FPMOperationIsAllowed(FPMOperation operation);

// fmath.obj's negation (0x100f3460), here so that the whole-program link passes it its pointers in registers.
extern "C" int __cdecl _FMput(s_realt *out, double value, short precision, int round);
extern "C" __declspec(noinline) int __cdecl _FMneg(const s_realt *src, s_realt *out, int round)
{
    volatile double value = src->value;
    return _FMput(out, -value, src->precision, round);
}

struct tagWPACONSTINFO {
    unsigned char kind;                                 // 1: integer, 2: real
    char field_1[7];
    union {
        __int64 integer;
        s_realt *real;
    };
};
struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    int field_4;
    tagWPACONSTINFO low, high;                          // 0x08, 0x18
    unsigned char kind;                                 // 0x28  a comparison code
    unsigned char normalized : 1;                       // 0x29
    unsigned char negated : 1;
};
extern const unsigned char TupCCInverse[];

// @ 0x101ed420 forced frame align pad; reg _changed$1 eax
int WpaNormalizeRange(tagWPARANGEDESC *dst, tagWPARANGEDESC *src)
{
    int changed = 0;
    if (src->negated) {
        *dst = *src;
        changed = 1;
        dst->kind = TupCCInverse[src->kind];
        dst->negated = 0;
        dst->normalized = 1;
        switch (src->kind) {
        case 4:
        case 6:
            dst->high = src->low;
            switch (src->low.kind) {
            case 1:
                dst->low.integer = Tuple::MinValForType(g_103f9884);
                break;
            default:
                _FMneg(src->high.real, dst->low.real, FPMOperationIsAllowed(FPM_NEGATE_RANGE));
                break;
            }
            break;
        case 3:
        case 5:
            dst->low = src->high;
            switch (src->low.kind) {
            case 1:
                dst->high.integer = Tuple::MaxValForType(g_103f9884);
                break;
            default:
                _FMneg(src->low.real, dst->high.real, FPMOperationIsAllowed(FPM_NEGATE_RANGE));
                break;
            }
            break;
        }
        src = dst;
    }
    if (src->low.kind == 1) {
        if (src->kind == 3) {
            changed = 1;
            *dst = *src;
            dst->high.integer--;
            dst->kind = 5;
        } else if (src->kind == 4) {
            changed = 1;
            *dst = *src;
            dst->low.integer++;
            dst->kind = 6;
        }
    }
    return changed;
}
