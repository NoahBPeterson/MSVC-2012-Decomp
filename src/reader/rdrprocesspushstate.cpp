// Handles the push-state marker of an inlined call: notes whether the inlinee needs its exception state saved and clears the marker.
#include "fesymbol.h"
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
class BottomUpInformation { public: bool get_ipIsNoThrow(); };
struct tagFUNCINFO { char field_0[0x50]; BottomUpInformation bui; };
struct tagFUNC { tagSYMBOL *sym; char field_4[0xe0]; unsigned flags; };
struct InlineInfo { char field_0[8]; unsigned flags; int field_c; unsigned char state; };
#include "accessors.h"
CHECKED_READ(info)
static __forceinline bool NoThrow(tagSYMBOL *sym)
{
    return (sym->flags & 0x800) || sym->storage == 4 && (sym->bits & 0x8000) && Read_info(sym)->bui.get_ipIsNoThrow();
}
// @ 0x101a2c20 forced 0,1,2,3,25,26,4,5,8,9,10,11,12,14,23,24,15,16,17,18,19~,13,20,21,22/6,7
int RdrProcessPushState(Tuple *t, int *pushed, tagFUNC *func)
{
    if (pushed)
        *pushed = 0;
    if (!(t->flags & 1) || t->opcode != 0x579)
        return 0;
    InlineInfo *info = (InlineInfo *)t->field_3c;
    if (!(info->state & 1))
        return 0;
    if (info->flags & 0x10) {
        if (pushed)
            *pushed = 1;
    } else if (func->flags & 0x20) {
        if (NoThrow(func->sym) && !(func->flags & 0x800000)
            || tlsContext.func && NoThrow(tlsContext.func->sym) && !(tlsContext.func->flags & 0x800000)) {
            if (pushed)
                *pushed = 1;
            ((InlineInfo *)t->field_3c)->flags |= 0x10;
        }
    }
    ((InlineInfo *)t->field_3c)->state &= ~1;
    return 1;
}
