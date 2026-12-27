// Unroll a do loop (lur.obj).
#include "lur.h"
#include "context.h"

struct tagFUNC;

int __fastcall LurCanRemoveEntireLoop(tagLOOP *loop);
int __fastcall LurDivisableFixedTrip(tagLOOP *loop, int trip);
void __fastcall LurCompletelyUnrollLoop(tagLOOP *loop, __int64 count);
int __fastcall LurWorthGeneratingRemLoop(tagLOOP *loop);
void __fastcall LurUnrollModuloDoLoop(tagFUNC *func, tagLOOP *loop, int trip, int flag);
void __fastcall LurUnrollDoFixedAmount(tagLOOP *loop, int trip, int flag);
void __fastcall LurPeelLoop(tagFUNC *func, tagLOOP *loop, int amount);

struct StateA { char pad_0[0x28]; __int64 stride; };
struct StateB { char pad_0[0xb]; unsigned char flags_b; };
struct StateC { char pad_0[0x24]; StateB *field_24; };
struct LurInfo {
    int field_0;
    char pad_4[4];
    int field_8;
    char pad_c[4];
    int field_10;
    int field_14;
    char pad_18[0x2c];
    StateA *field_44;
    StateC *field_48;
};

// @ 0x10172c90 forced 0,1,5,7,8,9,10,20,11,12,14,16,17,18,6,19,2,3,4,13/15; frame align pad
int __fastcall LurUnrollDoLoop(tagLOOP *loop, tagLUR *lur, tagFUNC *func)
{
    LurInfo *info = (LurInfo *)lur;
    StateA *a = info->field_44;
    if (a->stride != 1 && a->stride != -1 && !(info->field_48->field_24->flags_b & 0x20)) {
        info->field_0 = 9;
        return 0;
    }
    if (LurCanRemoveEntireLoop(loop)) {
        info->field_0 = 0xa;
        return 0;
    }
    int trip = info->field_10;
    int complete = info->field_8;
    int div = LurDivisableFixedTrip(loop, trip);
    if (complete && tlsContext.tls_efa4) {
        LurCompletelyUnrollLoop(loop, complete);
        ++tlsContext.tls_ef88;
        return 1;
    }
    if (tlsContext.tls_efac && div) {
        LurUnrollDoFixedAmount(loop, trip, 0);
        ++tlsContext.tls_ef80;
        return 1;
    }
    int peel = info->field_14;
    if (peel > 0) {
        LurPeelLoop(func, loop, peel);
        ++tlsContext.tls_ef7c;
        return 1;
    }
    if (!tlsContext.tls_efb4 || !LurWorthGeneratingRemLoop(loop))
        return 0;
    LurUnrollModuloDoLoop(func, loop, info->field_10, 0);
    ++tlsContext.tls_ef84;
    return 1;
}
