#include "fesymbol.h"
#pragma pack(push, 1)
struct tagMOD;
struct Initializer {
    int field_0;
    Initializer *next;
    unsigned long key;
    char field_c[2];
    int value;
};
struct initil {
    int field_0;
    Initializer *first;
};
#pragma pack(pop)
tagSYMBOL *symlook(unsigned long key, tagMOD *module);
namespace InterProceduralExceptionOptimization {
struct CatchableType {
    int properties;
    tagSYMBOL *type;
};
struct HandlerType {
    unsigned long adjectives;
    tagSYMBOL *type;
};
struct ThrowInfo { int attributes; };
tagSYMBOL *GetCatchableTypeArraySymbol(tagSYMBOL *, ThrowInfo *);
bool TypeMatch(HandlerType *, CatchableType *, ThrowInfo *);

// Reads the fields of a catchable type out of its initializer.
// @ 0x1013a4f0 forced 0,5,6,1,2,3,4,7,8
void GetCatchableTypeFromSymbol(tagSYMBOL *sym, CatchableType *type)
{
    Initializer *item = sym->init->first;
    for (int i = 0; item; i++) {
        if (i == 0)
            type->properties = item->value;
        if (i == 1) {
            type->type = symlook(item->key, sym->module);
            break;
        }
        item = item->next;
    }
}

// @ 0x1013a3c0 forced frame align pad
bool ThrowInfoMatchesCatch(tagSYMBOL *thrown, tagSYMBOL *caught, unsigned long adjectives)
{
    ThrowInfo info;
    tagSYMBOL *array = GetCatchableTypeArraySymbol(thrown, &info);
    initil *list = array->init;
    HandlerType handler;
    handler.type = caught;
    Initializer *head = list->first;
    unsigned count = head->value;
    Initializer *item = head->next;
    handler.adjectives = adjectives;
    for (unsigned i = 0; i < count; ++i, item = item->next) {
        CatchableType type;
        GetCatchableTypeFromSymbol(symlook(item->key, array->module), &type);
        if (TypeMatch(&handler, &type, &info))
            return true;
    }
    return false;
}
}
