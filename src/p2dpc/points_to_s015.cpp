// build: /O2 ltcg
// Points-to analysis helpers.
#include <cstdarg>
#include "tuple.h"
#include "symbol.h"
extern "C" __declspec(dllimport) int __cdecl vsprintf_s(char *, unsigned int, const char *, ...);

// @ 0x10229470 exact
int __cdecl sub_10229470(char (&buf)[0x40], const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int r = vsprintf_s(buf, 0x40, fmt, args);
    va_end(args);
    return r;
}

class PointsToAnalysis {
public:
    union AddrOf {
        struct { int field_0; int field_4; };
        char raw[8];
        AddrOf();
    };

private:
    static void __fastcall SetAddrOf(tagSYM *sym, AddrOf *list, AddrOf value);
    static void __fastcall CalcOffset(unsigned long &off, unsigned long kind, Tuple *a, Tuple *b);
    static __declspec(noinline) AddrOf __fastcall FindSymToAddrOf(AddrOf const *list, tagSYM *sym);
    static AddrOf __fastcall GetAddrOf(tagSYM *sym, AddrOf const *list);
};

// @ 0x10236ca0 forced 0,1,2,3; codemotion L5 off
void __fastcall PointsToAnalysis::SetAddrOf(tagSYM *sym, AddrOf *list, AddrOf value)
{
    if (sym->field_18 != 0) {
        sym->field_40 = value.field_0;
        sym->field_44 = value.field_4;
    } else {
        unsigned index = sym->index_3c;
        list[index - 1] = value;
    }
}

// @ 0x1022c1c0 forced 0,1,2,3,4,5; codemotion L4 off; codemotion L6 off
void __fastcall PointsToAnalysis::CalcOffset(unsigned long &off, unsigned long kind, Tuple *a, Tuple *b)
{
    if (kind == 0x52c) {
        off += (unsigned long)b->field_28;
    } else if (b == a) {
        off = (unsigned long)b->field_28 - off;
    } else {
        off -= (unsigned long)b->field_28;
    }
}

// @ 0x10229e20 exact
PointsToAnalysis::AddrOf::AddrOf() : field_0(0), field_4(0)
{
}

// @ 0x1022d2a0 exact
PointsToAnalysis::AddrOf __fastcall PointsToAnalysis::FindSymToAddrOf(AddrOf const *list, tagSYM *sym)
{
    return list[sym->index_3c - 1];
}

// @ 0x10233c10 forced 0,1,2,3; reg _result$2 esi; speed off
PointsToAnalysis::AddrOf __fastcall PointsToAnalysis::GetAddrOf(tagSYM *sym, AddrOf const *list)
{
    if (sym->field_18 != 0) {
        PointsToAnalysis::AddrOf result;
        result.field_0 = sym->field_40;
        result.field_4 = sym->field_44;
        return result;
    }
    return FindSymToAddrOf(list, sym);
}
