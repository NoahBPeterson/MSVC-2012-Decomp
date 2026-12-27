#include "context.h"
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x38];
    unsigned entryFlags;
};
struct tagFUNC {
    tagSYMBOL *entry;
    char field_4[0xe4];
    unsigned flags;
};
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
int WvmCanInlineEntry(tagSYMBOL *, tagSYMBOL *);
int InlBadSegmentCrossing(tagSYMBOL *, tagSYMBOL *);
class Tuple {
public:
    static int NumberTuplesInRange(Tuple *, Tuple *);
};
int SduHasMballo(Tuple *, int);
Tuple *SduTreeRoot(Tuple *);
Tuple *SduTreeTop(Tuple *);
int SduHoistArgs(Tuple *, Tuple *, int);
Tuple *SduMoveExpr(Tuple *);

// @ 0x100bb9f0 forced 0,2,3,4,5,6,7,8,13,14,15,16,1/9,10,11,12; frame align pad
int InlMightInlineEntry(tagSYMBOL *entry, tagSYMBOL *caller)
{
    unsigned flags = entry->flags;
    if (flags & 0x400)
        return 0;
    if (entry->entryFlags & 0x80000)
        return 0;
    if (flags & 0x1000)
        return 0;
    if (entry->entryFlags & 0x200)
        return 0;
    if ((unsigned char)flags & 0x40)
        return 0;
    if (flags & 0x100)
        return 0;
    if (!(entry->entryFlags & 0x40))
        return 0;
    if ((tlsContext.module->flags & 2) && !WvmCanInlineEntry(entry, caller ? tlsContext.func->entry : 0))
        return 0;
    if (caller && InlBadSegmentCrossing(entry, caller))
        return 0;
    return 1;
}

// @ 0x100600f0 forced 0,5/1,2,3,4; shrinkwrap off
Tuple *GetCandidateInsertionPoint(Tuple *call, tagFUNC *func, int *hoisted)
{
    *hoisted = (func->flags >> 17) & 1;
    if (SduHasMballo(call, 0)) {
        Tuple *root = SduTreeRoot(call);
        Tuple::NumberTuplesInRange(SduTreeTop(root), root);
        if (SduHoistArgs(root, call, 1)) {
            func->flags |= 0x20000;
            SduMoveExpr(root);
        } else {
            func->flags |= 0x2000000;
        }
        *hoisted = 1;
    }
    return SduTreeTop(SduTreeRoot(call));
}
