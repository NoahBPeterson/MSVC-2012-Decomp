// build: ltcg /Ob1
#include "real_constant.h"

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM {
    TupleType type;
    char pad_4[8];
    tagSYM *base;                        // 0xc
    char pad_10[0x18];
    int offset;                          // 0x28
    char pad_2c[0xc];
    unsigned field_38;                   // 0x38
};
#pragma pack(push, 4)
class Tuple {
public:
    char pad[0xc];
    unsigned char kind;
    char pad_d[3];
    TupleType type;
    char pad_14[0x10];
    union {
        tagSYM *sym;                     // 0x24
        s_realt real;
        struct { int field_24; __int64 integer; };
    };
};
#pragma pack(pop)

int __cdecl _FMcheck(double *, short, int);
extern "C" int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)value;
    return _FMcheck(&value, 4, 1);
}

// The bits of a real constant as the listing prints them, in double or single precision.
union RealBits {
    double value;
    __int64 bits;
    float single;
    unsigned singleBits;
};

extern char g_100176cc[], g_1002bb2c[], g_1002853c[], g_10028750[], g_1002a958[];
extern char g_1003da40[], g_1003da44[], g_1003da54[];
class DPCCodeEmitter {
protected:
    class TextBuffer {
    public:
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
    };
    char pad[0x18];
    TextBuffer buf;                       // 0x18

    static int UseArray(tagSYM *);
    void GenPrimType(TupleType);
    void GenDefaultPrimType();
    void GenSymName(tagSYM *, int);
    void GenDeclForSymUsingArray(tagSYM *, int);
    void GenArrayUse(tagSYM *, unsigned, int);
    void GenVar(Tuple *, int, int, int, int);
    void GenVarDecl(Tuple *, int);
    void GenVarWithOptions(Tuple *, int, int, int);
};

// Other callers vary both declaration mode and scale. Keep those live in this LTCG link.
void DPCCodeEmitter::GenVarWithOptions(Tuple *t, int declare, int alternate, int scale)
{
    GenVar(t, declare, 0, alternate, scale);
}

// @ 0x102337c0 forced frame align pad
void DPCCodeEmitter::GenVarDecl(Tuple *t, int alternate)
{
    GenVar(t, 1, 0, alternate, 0);
    buf.Append(";");
}

// @ 0x10233640 forced 0,1,2,7,8,9,3,4,5,6,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26; frame align pad; copyprop L20#6 off; csplit _single$2742
void DPCCodeEmitter::GenVar(Tuple *t, int declare, int, int alternate, int scale)
{
    switch (t->kind) {
    case 0: case 1: case 2: {
        tagSYM *sym = t->sym;
        tagSYM *base = sym->base;
        int elementSize = 4;            // a variable: the original divides with idiv, not with a shift
        if (!UseArray(base)) {
            if (declare) {
                if (alternate) {
                    GenDefaultPrimType();
                } else {
                    GenPrimType(base->type);
                    buf.Append(g_100176cc);
                }
            }
            GenSymName(base, alternate);
        } else if (declare) {
            GenDeclForSymUsingArray(base, alternate);
        } else {
            GenArrayUse(base, sym->offset / elementSize, alternate);
        }
        break;
    }
    case 3:
        if (alternate) {
            buf.Format(g_10028750, t->sym->base->field_38);
        } else {
            unsigned offset = t->sym->offset;
            if (scale && offset)
                offset >>= 2;
            buf.Format(g_1002a958, offset);
        }
        break;
    case 7:
        buf.Append(g_1002bb2c);
        buf.Append(t->integer);
        if (t->type.bits == 0x2001 || t->type.bits == 0x2004)
            buf.Append(g_1003da40);
        buf.Append(g_1002853c);
        break;
    default:
        buf.Append(g_1002bb2c);
        if (((unsigned short)t->type.bits & 0xfff) != 4) {
            RealBits wide;
            wide.value = t->real.value;
            buf.Format(g_1003da54, wide.bits);
        } else {
            RealBits single;
            _FMrt_r4(&t->real, &single.single);
            buf.Format(g_1003da44, single.singleBits);
        }
        buf.Append(g_1002853c);
    }
}
