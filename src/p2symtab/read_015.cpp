// build: /Zc:wchar_t-
// Reading a record's type and alignment from the IL.
#include "context.h"
struct tagILMAP;
unsigned primtype_read(tagILMAP *);

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
    char field_35[6];
    unsigned primitive : 5;
    unsigned field_3b : 27;
    unsigned char flags;
    unsigned char field_40 : 4;
    unsigned char alignment : 4;
    unsigned char field_41;
    unsigned char field_42 : 1;
    unsigned char originalAlignment : 4;
    unsigned char explicitAlignment : 1;
};
#pragma pack(pop)

// The two __assumes below always hold: one keeps the tests of the kind apart, as the original has them, the other gives
// the bit-field store of a checked value.
static __forceinline int KindOf(tagSYMBOL *sym)
{
    int kind = sym->kind;
    __assume(kind >= 0);
    return kind;
}

static __forceinline void SetPrimitive(tagSYMBOL *sym, unsigned primitive)
{
    __assume(primitive < 32);
    sym->primitive = primitive;
}

// @ 0x101978d0 forced 0,2,9,3,5,6,8,1,4/7
void read_015(tagILMAP *map, tagSYMBOL *sym)
{
    unsigned type = primtype_read(map);
    char primitive = type & 31;
    if (primitive & 16) {
        primitive &= ~16;
        sym->flags |= 0x40;
    }
    SetPrimitive(sym, primitive);
    if (KindOf(sym) == 1 && (type & 0x40000))
        sym->flags |= 1;
    if (KindOf(sym) == 1) {
        unsigned char alignment = (type >> 9) & 15;
        if (type & 0x10000) {
            sym->explicitAlignment = 1;
            CContext *state = &tlsContext;
            __assume(state != 0);
            state->hasExplicitAlignment = 1;
        }
        sym->alignment = alignment - 1;
        sym->originalAlignment = sym->alignment;
    }
}
