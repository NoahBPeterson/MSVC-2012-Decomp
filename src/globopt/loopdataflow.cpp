// Run the data-flow passes over a loop: availability, live out, altered symbols and exit availability.
#include "context.h"
struct tagLOOP;
struct tagBV;

void __fastcall GdfCalcLoopAvail(tagLOOP *loop, int flag);
void __fastcall GoptCalcLoopLiveOut(tagLOOP *loop, tagBV *out);
void __fastcall GoptCalcLoopAltered(tagLOOP *loop);
void __fastcall GoptCalcLoopExitAvailOut(tagLOOP *loop);
void __fastcall SbvFreeList(tagBV *bv);

struct Inner {
    char pad_0[4];
    void *field_4;                          // 4
};
struct Inner2 {
    char pad_0[0x30];
    void *field_30;                         // 0x30
    char pad_34[8];
    void *field_3c;                         // 0x3c
};
struct tagLOOP {
    char pad_0[0x14];
    Inner *field_14;                        // 0x14
};

// @ 0x1015cdd0 forced frame align pad
void __fastcall GoptCalcLoopDataFlow(tagLOOP *loop, int flag)
{
    GdfCalcLoopAvail(loop, flag);
    ((void *&)tlsContext.tls_de18) = ((Inner2 *)loop->field_14->field_4)->field_30;
    ((void *&)tlsContext.tls_de38) = ((Inner2 *)loop->field_14->field_4)->field_3c;
    GoptCalcLoopLiveOut(loop, tlsContext.liveOut);
    GoptCalcLoopAltered(loop);
    GoptCalcLoopExitAvailOut(loop);
    SbvFreeList(tlsContext.tls_de1c);
}
