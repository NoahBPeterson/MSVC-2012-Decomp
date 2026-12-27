#include "fleet/p2dpc_s016.h"

callStubInfo *__fastcall sub_102342d0();

struct tagFUNC { char pad[1]; };

class PointsToAnalysis {
public:
    tagFUNC *func;                              // 0
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    void *field_14;
    int field_18;
    void __thiscall PostProcessBufAndTexInfoIntrinsics(tagFUNC *func);
    PointsToAnalysis(tagFUNC *func);
};

// @ 0x1022a040 exact
PointsToAnalysis::PointsToAnalysis(tagFUNC *f)
{
    this->PostProcessBufAndTexInfoIntrinsics(f);
    callStubInfo *st = sub_102342d0();
    PointsToAnalysis *self = this;
    self->func = f;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_10 = 0;
    self->field_14 = *(void **)((char *)st + 0x3c);
    self->field_c = *(int *)((char *)st + 0x54);
    self->field_18 = 0;
}
