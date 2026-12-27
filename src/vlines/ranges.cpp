// build: /Ob1
#include "vlines.h"
#include "context.h"

// @ 0x100c0220 forced 0,1,2,4,5,10,7,6,8,9,11,12,3
tagLINERANGE *LinVirtualToLineRange(unsigned long line)
{
    if (!line || line > ((unsigned &)tlsContext.highestVirtualLine))
        return 0;
    tagLINERANGE *range = tlsContext.lastRange ? tlsContext.lastRange : tlsContext.firstRange;
    while (line < range->start || line > range->end) {
        if (line < range->start)
            range = range->prev;
        else if (line > range->end)
            range = range->next;
    }
    tlsContext.lastRange = range;
    return range;
}

// @ 0x10194250 forced 0,1,3/2; speed off; headmerge L3#1 off; reg t141 eax; reg t142 eax; reg t143 eax; reg line ebx; reg file edi; reg range esi; reg t140 ecx
unsigned long LinVirtualToPhysicalExtended(unsigned long line, unsigned short **file, tagSOURCEHASH **hash)
{
    tagLINERANGE *range = LinVirtualToLineRange(line);
    if (range) {
        tlsContext.lastRange = range;
        *file = range->filename;
        *hash = range->sourceHash;
        return range->physical - range->start + line;
    }
    *file = 0;
    *hash = 0;
    return 0;
}

struct tagMOD {
    char field_0[0x394];
    unsigned flags;
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
};
struct InlineInfo {
    char field_0[0x10];
    InlinedFrame *frame;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x24];
    InlineInfo *info;
};

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(((const unsigned short * volatile&)tlsContext.fileName)) &State_1154c()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((decltype (((const unsigned short * volatile&)tlsContext.fileName))&)state->fileName);
}

// @ 0x10196b30 forced 0,7,8,1,2,5,3,4,6; prio _func first; reg _func esi
bool LinSetInlineeLineNumber(tagFUNC *func, tagCANDIDATES *candidate, unsigned long line)
{
    if (!(func->symbol->module->flags & 0x1000) || !State_1154c())
        return false;
    InlinedFrame *frame = func->info->frame;
    tagLINERANGE *range = LinVirtualToLineRange(line + 1);
    while (range && range->candidate == candidate) {
        range->candidate = 0;
        range->frame = frame;
        range = range->next;
    }
    return true;
}

