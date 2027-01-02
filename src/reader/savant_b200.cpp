// build: /GS
// Three functions of reader.obj, wpabu.obj and wpautl.obj together. Each part
// declares the shared records as its own object file sees them.
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"
#include "real_constant.h"

// ---------------------------------------------------------------------------
// wpautl.obj: the low/high tuple range implied by a comparison.

// wpautl.obj's tuple types (initializers.cpp: 0x1008, 0x2008 and 0x5008).
extern TupleType g_103f9884, g_103f9888, g_103f988c;

static __forceinline unsigned IsInteger(Tuple *t) { unsigned is = (1 << t->type.BaseType()) & 0x1e; __assume(t != 0); return is; }
static __forceinline __int64 &ValueOf(Tuple *t) { return *(__int64 *)&t->field_28; }

// @ 0x1012d7c0 forced 0,1,3,4,6,8,9,10,11,12,32,33,22,23,24,25,26,27,28,7,5,13,14,15,16,17,18,19,2,30,31,20,21,29; frame align pad; prio _low$GSCopy$1 first; reg _relation$1 al; prio _high$GSCopy$1 first; reg _high$GSCopy$1 edi; reg _kind$GSCopy$1 ecx; reg t355 edx; reg s545 esi
unsigned char __fastcall WpaSetRangeHelper(Tuple *value, Tuple *type, Tuple **low, Tuple **high,
                                           unsigned char *flags, unsigned char *kind)
{
    __int64 delta = 0;
    *kind = 0;
    int isInt = IsInteger(type);
    int above;
    if (IsInteger(type) && *flags == 4) {
        delta = 1;
        *flags = 6;
        above = 1;
    } else if (isInt && *flags == 3) {
        delta = 1;
        *flags = 5;
        above = 0;
    } else {
        // A chain of tests in the order of the profile, not a switch.
        if (*flags == 2) {
            *flags = 1;
            *kind = 1;
        }
        unsigned char relation = *(volatile unsigned char *)flags;      // the original reads it again
        if (relation == 6)
            above = 1;
        else if (relation == 5)
            above = 0;
        else if (relation == 4)
            above = 1;
        else if (relation == 3)
            above = 0;
        else {
            *high = value;
            *low = value;
            return 1;
        }
    }
    s_realt real;
    if (above) {
        if (IsInteger(type)) {
            *low = Tuple::MakeIntConst(g_103f9884, ValueOf(value) + delta);
            *high = Tuple::MakeIntConst(g_103f9884, Tuple::MaxValForType(g_103f9884));
            if (type->type.bits == g_103f9888.bits) {
                __int64 max = Tuple::MaxValForType(g_103f9888);
                if (ValueOf(*low) > max)
                    return 0;
                ValueOf(*high) = max;
            }
        } else if (type->type.BaseType() == 5) {
            *low = value;
            *(unsigned long long *)&real.value = 0x7ff0000000000000;
            real.precision = 8;
            *high = Tuple::MakeFloatConst(g_103f988c, &real);
        }
    } else {
        if (IsInteger(type)) {
            *low = Tuple::MakeIntConst(g_103f9884, Tuple::MinValForType(g_103f9884));
            *high = Tuple::MakeIntConst(g_103f9884, ValueOf(value) - delta);
            if (type->type.bits == g_103f9888.bits) {
                __int64 min = Tuple::MinValForType(g_103f9888);
                if (min > ValueOf(*high))
                    return 0;
                ValueOf(*low) = min;
            }
        } else if (type->type.BaseType() == 5) {
            *(unsigned long long *)&real.value = 0xfff0000000000000;
            real.precision = 8;
            *low = Tuple::MakeFloatConst(g_103f988c, &real);
            *high = value;
        }
    }
    return 1;
}

// ---------------------------------------------------------------------------
// reader.obj: a memory copy rebuilt as an intrinsic.

// ---------------------------------------------------------------------------
// wpabu.obj: the uses of a tuple in the bottom-up restrict analysis.

// The WPA symbol: type at 0, the full symbol at +4 through the root link.

template<class T, class V> class AccessControlled { public: T value; };

