#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe, Ltcg;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned attributes;
};
#pragma pack(pop)
struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind, flags, field_a, flags_b;
    tagSYM *root;
    int field_10;
};

// @ 0x1010e0e0 forced 0,1,2,3,4,5,6,7,8,9,14,15,16,17/10,11,12,13
int WpaSymCanBeRestrict(tagSYM *sym)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (!state->optimizing || FWvmSafe.value)
        return 0;
    tagSYM *root = sym->root;
    tagSYMBOL *symbol = root->symbol;
    if (!symbol || !(sym->flags_b & 0x20) || (sym->flags & 4) || root->field_10)
        return 0;
    if (symbol->kind != 1 || (symbol->attributes & 0x1e0) == 0x40 || (symbol->flags & 0x2080))
        return 0;
    return Ltcg.value || sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6;
}
