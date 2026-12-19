// Checks whether rich type t2 derives from t1, optionally only one level deep.
struct tagRICHTYPE;

struct BaseList {
    tagRICHTYPE *type; // 0x00
    BaseList *next;    // 0x04
};

struct tagRICHTYPE {
    char pad_00[0x10];
    BaseList *bases;   // 0x10
};

namespace TypeSystem {
// @ 0x1012fd70 forced 0,5,6,8,9,1,2,4,7/3
int __fastcall Type1DerivesType2(tagRICHTYPE *t1, tagRICHTYPE *t2, int shallow)
{
    for (BaseList *b = t2->bases; b; b = b->next) {
        if (b->type == t1)
            return 1;
        if (!shallow && Type1DerivesType2(t1, b->type, 0))
            return 1;
    }
    return 0;
}
} // namespace TypeSystem
