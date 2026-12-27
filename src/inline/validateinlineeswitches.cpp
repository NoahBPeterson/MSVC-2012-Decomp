// build: ltcg
// ValidateInlineeSwitches (inline.obj): may a function of another module be inlined, as far as the options go?
#include "context.h"
struct tagMOD {
    char field_0[0x394];
    int options;                    // 0x394
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;                 // 0x08
    char field_c[0x5c - 0xc];
    int flags;                      // 0x5c
};
struct DpContext {
    char field_0[0x5c];
    unsigned long flags;            // 0x5c
};

// As in p2dpc/stubprocessing.cpp. It stands here because the whole-program link knows that it leaves edx alone.
__declspec(noinline) int InDPStubProcessing()
{
    DpContext *context = ((DpContext *&)tlsContext.funcSymbol);
    if (context && (context->flags & 0x8000000))
        return 1;
    return 0;
}

// @ 0x101a9bf0 forced 0,1,2,5,6,3,4
int ValidateInlineeSwitches(tagMOD *caller, tagSYMBOL *callee)
{
    if (!InDPStubProcessing()) {
        tagMOD *module = callee->module;
        if (caller != module && (callee->flags & 0x300) && ((module->options ^ caller->options) & 0x2000))
            return 0;
    }
    return 1;
}
