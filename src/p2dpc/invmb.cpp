#include "symbol.h"
int __fastcall sub_10234a20(tagSYM *);


struct PointsToAnalysis {
    union AddrOf { int value[2]; };
private:
    static void __fastcall SetAddrOf(tagSYM *, PointsToAnalysis::AddrOf *, PointsToAnalysis::AddrOf);
    void __thiscall InvaidateMBSym(tagSYM *, PointsToAnalysis::AddrOf *);
};

// @ 0x10234740 exact
void __thiscall PointsToAnalysis::InvaidateMBSym(tagSYM *s, PointsToAnalysis::AddrOf *a)
{
    tagSYM *cur = (tagSYM *)s->field_c_int;
    while (cur) {
        int end = s->size + s->offset;
        if (cur->offset >= s->offset && cur->size + cur->offset <= end && sub_10234a20(cur)) {
            if (cur->field_18 || cur->field_3c) {
                PointsToAnalysis::AddrOf arg3;
                arg3.value[0] = -1;
                arg3.value[1] = 0;
                SetAddrOf(cur, a, arg3);
            }
        }
        cur = (tagSYM *)cur->field_10;
    }
}
