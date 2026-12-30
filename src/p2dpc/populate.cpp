#include "bitvector.h"
#include "fleet/p2dpc_s016.h"

enum tagMEMPOOL { MP_Pool8 = 8 };
extern "C++" tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool); // ?BvAllocPbv@@YIPAUtagBV@@W4tagMEMPOOL@@@Z (0x10126710)

struct BvHeader { char pad[4]; unsigned char bits; };

class PointsToAnalysis {
public:
    char pad[0x3c];
    void *field_3c;                                    // 0x3c
    void *field_40;                                    // 0x40
    void *field_44;                                    // 0x44
    void *field_48;                                    // 0x48
private:
    static void __fastcall PopulateSym(tagSYM *self);  // CIX = private static __fastcall
};

// @ 0x102353f0 exact
void PointsToAnalysis::PopulateSym(tagSYM *s)
{
    PointsToAnalysis *self = (PointsToAnalysis *)s;
    void *bv = BvAllocPbv(MP_Pool8);
    ((BvHeader *)bv)->bits = 8;
    self->field_3c = bv;
    bv = BvAllocPbv(MP_Pool8);
    ((BvHeader *)bv)->bits = 8;
    self->field_40 = bv;
    bv = BvAllocPbv(MP_Pool8);
    ((BvHeader *)bv)->bits = 8;
    self->field_44 = bv;
    bv = BvAllocPbv(MP_Pool8);
    ((BvHeader *)bv)->bits = 8;
    self->field_48 = bv;
}
