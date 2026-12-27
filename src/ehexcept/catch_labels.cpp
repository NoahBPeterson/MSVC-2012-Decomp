// build: /Oi
#include "catch_records.h"
#include <string.h>
#include "context.h"
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x2d];
    unsigned char kind;
    char field_36[0x11];
    unsigned short flags;
};
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *symbol; };
tagSYMBOL *newlabel();
int WvmEHIsUnmanaged(tagSYMBOL *);
void WvmEHTransformUnmanagedHandler(Tuple *, _eh_try_info *, _catch_info *);

// @ 0x100c5530 exact
tagSYMBOL *EhNewCatchLabel()
{
    tagSYMBOL *label = newlabel();
    label->flags |= 1;
    label->kind = 0x56;
    unsigned size = strlen(tlsContext.func->symbol->name) + 21;
    char *name = getmem(4, size);
    sprintf_s(name, size, "__catch$%s$%d", tlsContext.func->symbol->name, tlsContext.funcletCount++);
    label->name = name;
    return label;
}

// @ 0x100c5490 forced 0,1,3,6,7,2,4,5; frame align pad
_catch_info *new_catch(Tuple *t, _eh_try_info *owner, unsigned long flags,
                       tagSYMBOL *type, tagSYMBOL *variable)
{
    _catch_info *handler = (_catch_info *)getmem(0, sizeof(*handler));
    handler->next = 0;
    handler->flags = flags;
    handler->type = type;
    handler->label = EhNewCatchLabel();
    handler->variable = variable;
    handler->field_9 = (exceptData(t)->flags >> 1) & 1;
    if (!owner->count)
        owner->first = handler;
    else
        owner->last->next = handler;
    ++owner->count;
    owner->last = handler;
    if (tlsContext.managed && WvmEHIsUnmanaged(type))
        WvmEHTransformUnmanagedHandler(t, owner, handler);
    else
        handler->funclet = 0;
    return handler;
}
