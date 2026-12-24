// build: ltcg
// The callback ECGInvasionAnalysisProcessGlobals gives to the walk over all symbols: notes the
// types of visible variables, and the functions whose addresses their initial values take.
struct tagMOD;
struct tagBV;
struct TypeModifier {
    unsigned flags;
    TypeModifier *next;
};
struct tagRICHTYPE {
    unsigned field_0;
    unsigned char kind;
    char field_5[0xb];
    TypeModifier *modifiers;
    tagRICHTYPE *base;
};
struct InitialValue {
    int kind;
    InitialValue *next;
    unsigned long key;
};
struct Initializer {
    int field_0;
    InitialValue *values;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x24];
    tagRICHTYPE *type;
    unsigned char kind;
    char field_35[2];
    Initializer *initializer;
    unsigned field_3b_0 : 5;
    unsigned storage : 4;
};
#pragma pack(pop)
int ECGIsVftableSymbol(tagSYMBOL *);
tagRICHTYPE *ECGInvasionAnalysisGetInvadingTypeClosure(tagRICHTYPE *, tagBV *, int);
tagSYMBOL *symlookglobal(unsigned long key, tagMOD *module);
void ECGMarkAddressTakenFunction(tagSYMBOL *);

static __forceinline unsigned KindOf(tagSYMBOL *symbol)
{
    unsigned kind = symbol->kind;
    __assume(symbol != 0);
    return kind;
}
// As in queries.cpp. It leaves edx alone, which the function below relies on.
__declspec(noinline) int ECGTypeIsPointerOrReferenceType(tagRICHTYPE *type)
{
    while (type->kind == 5) {
        for (TypeModifier *m = type->modifiers; m; m = m->next)
            if (m->flags & 0x40)
                return 1;
        type = type->base;
    }
    return type->kind == 7;
}

// @ 0x1005f240 forced 0,13,1,2,5,6,7,12,8,11,9,10,3,4; frame align on
void sub_1005f240(void *context, tagSYMBOL *symbol)
{
    switch (KindOf(symbol)) {
    case 1:
    case 2:
        break;
    default:
        return;
    }
    if (symbol->storage == 2 || symbol->storage == 8) {
        tagRICHTYPE *type = symbol->type;
        if (type)
            ECGInvasionAnalysisGetInvadingTypeClosure(type, (tagBV *)context, ECGTypeIsPointerOrReferenceType(type));
    }
    if (symbol->initializer && !ECGIsVftableSymbol(symbol))
        for (InitialValue *value = symbol->initializer->values; value; value = value->next)
            if (value->kind == 2) {
                tagSYMBOL *function = symlookglobal(value->key, symbol->module);
                if (function)
                    ECGMarkAddressTakenFunction(function);
            }
}
