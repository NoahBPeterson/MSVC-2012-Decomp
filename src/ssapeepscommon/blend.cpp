#include "tuple.h"
#include "context.h"
struct tagMOD {
    char field_0[0x363];
    unsigned char field_363;
};



extern const TupleType g_103e8184, g_103e8188, g_103e818c;
extern const __int64 Opcode_dope[];
unsigned long __fastcall MapOpcode(unsigned long);

static __forceinline tagMOD *CurrentFunction()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->module;
}

static __forceinline unsigned char Read_field_363(tagMOD *info)
{
    unsigned char value = info->field_363;
    __assume(info != 0);
    return value;
}

static __forceinline Tuple *Read_next(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}

static __forceinline bool isWide(const TupleType &ty)
{
    return TupleType::EquivType(ty, g_103e8184) ||
           TupleType::EquivType(ty, g_103e8188) ||
           TupleType::EquivType(ty, g_103e818c);
}

// @ 0x101b2430 forced 0,1,2/3,4,5,6,9,10,11,12,18,19,20,21,30,37,38,43,44,25,26,27,39,40,41,45,28,31,32,33,42,13,22,23,24,34,14,15,16,17,35,36,29,7,8; speed off; counts entry=1000 fill v@1=2:200,4:200,6:200,8:200,10:200; cse L9#2 off
int __fastcall PpSsaShuffleToBlend(Tuple *t, Tuple **out)
{
    if (!Read_field_363(CurrentFunction()))
        return 0;
    Tuple *src = t->src;
    if (!src)
        return 0;
    if (!Read_next(src))
        return 0;
    Tuple *candidate = Read_next(Read_next(src));
    if (!candidate || candidate->kind != 7)
        return 0;

    __int64 mask = candidate->immediate;
    unsigned op = t->opcode_u32;
    unsigned blend = 0;                     // stays 0 for a selector that is not a blend
    switch (op) {
    case 0x28c:
    case 0x3d5:
        if (isWide(t->type)) {
            mask &= 0xf;
            if (mask != 0xa)
                break;
        } else {
            mask &= 3;
            if (mask != 2)
                break;
        }
        blend = (Opcode_dope[op] & 0x4000000) ? 0x2e6 : 0x241;
        break;
    case 0x28d:
    case 0x3d6:
        if ((mask & 0xff) != 0xe4)
            break;
        if (isWide(t->type))
            mask = 0xcc;
        else
            mask = 0xc;
        blend = (Opcode_dope[op] & 0x4000000) ? 0x2e7 : 0x242;
        break;
    case 0x370:
        mask &= 0xbb;
        if (mask == 0x30)
            mask = 0xc;
        else if (mask == 0x12)
            mask = 3;
        else
            break;
        blend = 0x2e6;
        break;
    }
    if (!blend)
        return 0;
    candidate->immediate = mask;
    t->opcode_u32 = MapOpcode(blend);
    *out = t->next;
    return 1;
}
