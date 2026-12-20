// build: ltcg /Ob1 /Oi
#include <string.h>
#pragma intrinsic(strcmp)
#pragma pack(push, 1)
struct DescriptorRecord {
    int kind;
    DescriptorRecord *next;
    int field_8;
    unsigned short field_c;
    char *name;
};
struct tagSYMBOL {
    char field_0[0x37];
    DescriptorRecord *records;
};
#pragma pack(pop)

namespace InterProceduralExceptionOptimization {
struct ThrowInfo {
    unsigned isConst : 1;
    unsigned isVolatile : 1;
    unsigned field_2 : 30;
};
struct CatchableType {
    int properties;
    tagSYMBOL *type;
};
struct HandlerType {
    unsigned long flags;
    tagSYMBOL *type;
};
// Same body as descriptors.cpp: the callee sits in this file so the caller sees which registers it leaves alone.
__declspec(noinline) char *GetTypeDescriptorName(tagSYMBOL *descriptor)
{
    DescriptorRecord *record = descriptor->records;
    do {
        record = record->next;
    } while (record->kind != 1 || record->field_8 != 6);
    return record->name;
}

// Does a catch handler accept one catchable type of a thrown object?
// @ 0x1013a440 open 84% regalloc: original keeps name in edi and catchable in ebx (3 saved regs); ours puts name in edx and catchable in edi, and lays the flag checks inline instead of out of line after the ret
bool __fastcall TypeMatch(HandlerType *handler, CatchableType *catchable, ThrowInfo *thrown)
{
    tagSYMBOL *type = handler->type;
    if (type) {
        char *name = GetTypeDescriptorName(type);
        if (*name) {
            if (type != catchable->type && strcmp(name, GetTypeDescriptorName(catchable->type)) != 0)
                return false;
            if (((catchable->properties & 2) && !(handler->flags & 8)) ||
                (thrown->isConst && !(handler->flags & 1)) ||
                (thrown->isVolatile && !(handler->flags & 2)))
                return false;
        }
    }
    return true;
}
}
