// build: ltcg /Ob1
// Is a leaf a float or vector constant, and what is its value? Returns the constant's size in bytes, 0 when it is none.
#include <string.h>


struct tagSYMBOL;
struct s_realt {
    double value;
    short precision;
};
union tagXMMVALTYPE { unsigned __int64 lanes[2]; };
union tagYMMVALTYPE { unsigned __int64 lanes[4]; };

struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;                              // 0x04
    char field_8[4];
    tagSYM *base;                                   // 0x0c, the whole object this symbol is a part of
    char field_10[0x14];
    int size;                                       // 0x24
    long offset;                                    // 0x28
};

class TupleType {
public:
    unsigned bits;                                  // the size in bits 0..11, the base type in bits 12..16
};

class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;                             // 0x0c
    char field_d[3];
    TupleType type;                                 // 0x10
    char field_14[0x10];
    tagSYM *sym;                                    // 0x24
};

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

s_realt *MscFindFloatValue(tagSYMBOL *symbol, int size, long offset);
tagSYMBOL *MscIsXmmConst(tagSYMBOL *symbol, tagXMMVALTYPE *value);
tagSYMBOL *MscIsYmmConst(tagSYMBOL *symbol, tagYMMVALTYPE *value);
int MscGetMaximumVectorSize(int isFloat);
int __cdecl _FMcheck(double *value, short precision, int round);

// The body stands here so that the link passes the arguments in registers; its marker is in fmath/fmrt_r4.cpp.
extern "C" __declspec(noinline) int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}

#define SIZE_OF(t) (*(unsigned short *)&(t)->type & 0xfff)
#define BASE_OF(t) (((t)->type.bits >> 12) & 0x1f)

// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

// @ 0x10068180 forced 0,1,2,3,4,6,8,34,35,5,10,11,12,13,15,22,23,24,25,26,27,28,29,31,32,33,16,19,20,21,14~,17,18,9~,7,30; frame align pad; copyprop L32#4 off; reg _size$1 ebx
int MscIsFloatOrVectorConstant(Tuple *t, tagYMMVALTYPE *out)
{
    int size = SIZE_OF(t);
    int vectorSize = 16;
    unsigned base = BASE_OF(t);
    if (!(base == 5 || t->type.bits == g_103e7370.bits || t->type.bits == g_103e736c.bits || t->type.bits == g_103e7368.bits
          || (base == 0xc && SIZE_OF(t) <= (unsigned short)vectorSize) || (base == 0xd && SIZE_OF(t) <= (unsigned short)vectorSize)
          || (base == 0xe && SIZE_OF(t) <= (unsigned short)vectorSize)))
        return 0;
    if (!In(t->kind, 6))
        return 0;
    if (!t->sym)
        return 0;
    tagSYMBOL *symbol = t->sym->base->symbol;
    if (!symbol)
        return 0;
    if (size == 8 || size == 4) {
        s_realt *real = MscFindFloatValue(symbol, size, t->sym->offset);
        if (real) {
            if (size == 4) {
                if (out)
                    _FMrt_r4(real, (float *)out);
            } else {
                if (out)
                    *(double *)out = real->value;
            }
            return size;
        }
    }
    tagSYM *sym = t->sym;
    int length = sym->base->size;
    int divisor = 16;       // a variable, as the original divides by it (idiv)
    if (length < divisor || length % divisor != 0)
        return 0;
    if (length > MscGetMaximumVectorSize(1))
        return 0;
    if (sym->base->offset != sym->offset)
        return 0;
    tagYMMVALTYPE value;
    if (length == vectorSize) {
        if (!MscIsXmmConst(symbol, (tagXMMVALTYPE *)&value))
            return 0;
    } else {
        if (!MscIsYmmConst(symbol, &value))
            return 0;
    }
    if (out)
        memcpy(out, &value, length);
    return length;
}
