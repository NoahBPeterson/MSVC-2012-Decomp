#include "fleet/ncolor_internal_s003.h"
#include "context.h"

// @ 0x10222230 forced frame align pad
void NColInheritTrace(int from, int to)
{
    tagNCOLTRACE *f = ((tagNCOLBLOCKDATA *&)tlsContext.blockData)[from].trace;
    if (!f) {
        f = NColNewTrace();
        NColSetBlockTrace(f, from);
    }
    tagNCOLTRACE *t = ((tagNCOLBLOCKDATA *&)tlsContext.blockData)[to].trace;
    if (!t) {
        t = NColNewTrace();
        NColSetBlockTrace(t, to);
    }
    SbvOr(f->blocks, t->blocks);
}
