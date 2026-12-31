// Points-to analysis: propagation of address-of facts over a symbol list.
#include "symbol.h"
#include "tuple.h"


int __fastcall sub_10234a20(tagSYM *sym);
tagSYM *__fastcall SymFindEquiv(tagSYM *sym, TupleType type, unsigned long a, long b, tagSYM **out);

struct PointsToAnalysis {
    union AddrOf {
        struct { int field_0; int field_4; };
        char raw[8];
        AddrOf() : field_0(0), field_4(0) {}
    };
private:
    static void __fastcall SetAddrOf(tagSYM *sym, AddrOf *list, AddrOf value);
    static AddrOf __fastcall GetAddrOf(tagSYM *sym, const AddrOf *list);
    static void __fastcall PropagateAddrOfForMBSyms(tagSYM *a, tagSYM *b, AddrOf *list);
};

// @ 0x10235f90 exact
void __fastcall PointsToAnalysis::PropagateAddrOfForMBSyms(tagSYM *a, tagSYM *b, AddrOf *list)
{
    for (tagSYM *cur = (tagSYM *)a->field_c_int; cur; cur = (tagSYM *)cur->field_10) {
        if (cur->offset >= a->offset && cur->size + cur->offset <= a->size + a->offset && sub_10234a20(cur)) {
            if (cur->field_18 || cur->field_3c) {
                tagSYM *equiv = SymFindEquiv(b, *(TupleType *)&cur->type, cur->size,
                    b->offset - a->offset + cur->offset, 0);
                if (equiv && (equiv->field_18 || equiv->field_3c)) {
                    AddrOf result = GetAddrOf(equiv, list);
                    SetAddrOf(cur, list, result);
                } else {
                    AddrOf arg;
                    arg.field_0 = -1;
                    arg.field_4 = 0;
                    SetAddrOf(cur, list, arg);
                }
            }
        }
    }
}
