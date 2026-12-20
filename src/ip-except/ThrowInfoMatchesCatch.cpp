// build: ltcg /Ob1
#pragma pack(push, 1)
struct tagMOD;
struct Initializer {
    int field_0;
    Initializer *next;
    unsigned long key;
    char field_c[2];
    int value;
};
struct InitList {
    int field_0;
    Initializer *first;
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x2b];
    InitList *init;
};
#pragma pack(pop)
tagSYMBOL *__fastcall symlook(unsigned long, tagMOD *);

namespace InterProceduralExceptionOptimization {
struct ThrowInfo { int attributes; };
struct CatchableType {
    int properties;
    tagSYMBOL *type;
};
struct CatchInfo {
    unsigned long flags;
    tagSYMBOL *type;
};
tagSYMBOL *__fastcall GetCatchableTypeArraySymbol(tagSYMBOL *, ThrowInfo *);
void __fastcall GetCatchableTypeFromSymbol(tagSYMBOL *, CatchableType *);
bool __fastcall TypeMatch(CatchInfo *, CatchableType *, ThrowInfo *);

// @ 0x1013a3c0 open 89% frame: original frame is 8 bytes larger (info/array/catch/ct slots shifted by an extra 4-byte local at the top)
bool __fastcall ThrowInfoMatchesCatch(tagSYMBOL *throwSym, tagSYMBOL *catchType, unsigned long catchFlags)
{
    ThrowInfo info;
    CatchableType ct;
    CatchInfo catchInfo;
    tagSYMBOL *array = GetCatchableTypeArraySymbol(throwSym, &info);
    Initializer *item = array->init->first;
    unsigned long count = item->value;
    item = item->next;
    catchInfo.type = catchType;
    catchInfo.flags = catchFlags;
    for (unsigned long i = 0; i < count; i++) {
        GetCatchableTypeFromSymbol(symlook(item->key, array->module), &ct);
        if (TypeMatch(&catchInfo, &ct, &info))
            return true;
        item = item->next;
    }
    return false;
}
}
