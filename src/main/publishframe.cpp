// Publishes frame metrics from the current function into BottomUpInformation.
#include "context.h"
struct tagFUNC {
    char pad_00[0x6c];
    int field_6c; // 0x6c
    int field_70; // 0x70
};

class BottomUpInformation {
public:
    char pad_00[0x30];
    int field_30; // 0x30
    int field_34; // 0x34

    void PublishFrame();

private:
    bool CanWriteRealValue();
};

// @ 0x1004f610 forced conv ?CanWriteRealValue@BottomUpInformation@@AAE_NXZ dead=0
void BottomUpInformation::PublishFrame()
{
    if (CanWriteRealValue())
        field_34 = tlsContext.func->field_6c;
    if (CanWriteRealValue())
        field_30 = tlsContext.func->field_70;
}
