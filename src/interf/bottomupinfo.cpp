// Bottom-up interface information of the register allocator: the guarded BottomUpInformation
// accessors, and two interface-list helpers.
#include "internal.h"

struct tagSSRTREE;

class BottomUpInformation {
    tagSSRTREE *ipKilledGlobs;                      // 0x00
    tagSSRTREE *ipRefdGlobs;                        // 0x04
    tagSSRTREE *ipKilledSafeGlobs;                  // 0x08
    tagSSRTREE *ipRefdSafeGlobs;                    // 0x0c
    int field_10;                                   // 0x10
    tagBV *ipNotGlobalParamsBv;                     // 0x14
    unsigned char field_18[0x21];
    unsigned char byte_39;
    unsigned char byte_3a;
    unsigned char byte_3b;
    bool CanWriteRealValue();                       // private: mangling is AAE, not QAE
    bool CanReadRealValue();
public:
    void set_ipIsNoThrow(bool value);
    tagSSRTREE *get_ipKilledGlobs();
    tagSSRTREE *get_ipRefdGlobs();
    tagSSRTREE *get_ipKilledSafeGlobs();
    tagSSRTREE *get_ipRefdSafeGlobs();
    tagBV *get_ipNotGlobalParamsBv();
};

// What a tuple keeps for an intrinsic call's arguments: offsets read off the code of
// ItfIntrinArgInterf. Tuple::field_24 points at the record, the record's field_18 at a list
// whose field_30 holds the source Tuple that ItfSrcPtrInterf receives.
struct ItfArgRec {
    char pad_0[0x18];
    struct ItfArgList *field_18;
};
struct ItfArgList {
    char pad_0[0x30];
    Tuple *field_30;
};

unsigned int __fastcall ItfSrcPtrInterf(Tuple *t, tagBV *bv, unsigned arg, tagBLOCK *block);

// @ 0x101a0730 exact
unsigned int __fastcall ItfIntrinArgInterf(Tuple *t, tagBV *bv, unsigned arg, tagBLOCK *block)
{
    Tuple *src = ((ItfArgRec *)t->field_24)->field_18->field_30;
    return ItfSrcPtrInterf(src, bv, arg, block);
}

// @ 0x1004f550 exact
void BottomUpInformation::set_ipIsNoThrow(bool value)
{
    if (CanWriteRealValue())
        byte_3a |= 0x10;
}

// @ 0x10050fc0 exact
tagSSRTREE *BottomUpInformation::get_ipKilledGlobs()
{
    if (CanReadRealValue())
        return ipKilledGlobs;
    return 0;
}

// @ 0x10050fe0 exact
tagSSRTREE *BottomUpInformation::get_ipRefdGlobs()
{
    if (CanReadRealValue())
        return ipRefdGlobs;
    return 0;
}

// @ 0x10181550 exact
tagSSRTREE *BottomUpInformation::get_ipKilledSafeGlobs()
{
    if (CanReadRealValue())
        return ipKilledSafeGlobs;
    return 0;
}

// @ 0x101a0c20 exact
tagSSRTREE *BottomUpInformation::get_ipRefdSafeGlobs()
{
    if (CanReadRealValue())
        return ipRefdSafeGlobs;
    return 0;
}

// @ 0x101094b0 exact
tagBV *BottomUpInformation::get_ipNotGlobalParamsBv()
{
    if (CanReadRealValue())
        return ipNotGlobalParamsBv;
    return 0;
}

// The tuple list of a block; walk it looking for one tuple.
struct tagTUPLIST {
    tagTUPLIST *next;
    Tuple *tuple;
};

// @ 0x1017a330 exact
int __fastcall ItfBlockHasBeenClosed(Tuple *tup, tagTUPLIST *list)
{
    for (; list; list = list->next)
        if (list->tuple == tup)
            return 1;
    return 0;
}
