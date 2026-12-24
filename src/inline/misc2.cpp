// Whether a value that is copied to a temporary can be used in the temporary's place.
#include "inl_b226.h"

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
struct TLSSTATE {
    char field_0[0x123f4];
    int linkTime;
};
extern __declspec(thread) TLSSTATE tls_0;

int KilledBetween(Tuple *leaf, Tuple *start, Tuple *end);
int TreeKilledBetween(Tuple *tree, Tuple *start, Tuple *end);

// @ 0x10193b00 forced 0,5,9,10,11,16,12,13,14,1,4,6,7,8,15/2,3; reg t274 eax; reg t273 ecx
int CanAvoidTempCopy(Tuple *copy, Tuple *value)
{
    Tuple *leaf;
    Tuple *use = Tuple::FindUseSym(copy, copy->dst->sym, &leaf);
    if (KindIs(value, 0x18)) {
        if (tls_0.linkTime && value->kind == KIND_DATA_ADDR && (value->symbol->flags & 0x440))
            return 0;
        return (((unsigned short)leaf->type.bits ^ (unsigned short)value->type.bits) & 0xfff) == 0;
    }
    if (KindIs(value, 0x180)) {
        if (KindIs(leaf, 0xffe) && leaf->isBase)
            return 0;
        return 1;
    }
    if (value->kind == KIND_SYM)
        return !KilledBetween(value, copy, use);
    if (((1 << value->kind) & 6) && Read_def(Read_sym(value)))
        return !TreeKilledBetween(Read_def(Read_sym(value)), copy, use);
    return 0;
}
