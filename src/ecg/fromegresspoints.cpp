struct tagBV;
struct tagRICHTYPE;
struct tagSBVNEXTPOS {
    int fields[3];
};
struct tagSYMBOL {
    char field_0[0x30];
    tagRICHTYPE *type;
};
namespace TypeSystem {
class Builder {
public:
    tagSYMBOL *LookUpSymbol(unsigned long number);
};
}
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<TypeSystem::Builder *, ValidateNoWorkerWrite> g_103f33b8;
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagRICHTYPE *ECGInvasionAnalysisGetEscapingTypeClosure(tagRICHTYPE *type, tagBV *types, int);
void ECGGetInvadingTypesFromEntryType(tagRICHTYPE *type, tagBV *types, tagRICHTYPE *(*closure)(tagRICHTYPE *, tagBV *, int));

// Collects the types that can escape through the calls out of the module.
// @ 0x1013a850 forced 0,4,1,2,3,5
void ECGGetEscapingTypesFromEgressPoints(tagBV *symbols, tagBV *types)
{
    tagSBVNEXTPOS pos;
    for (unsigned long i = SbvNextEx(symbols, &pos); i != -1; i = SbvNextEx(0, &pos)) {
        tagRICHTYPE *type = g_103f33b8.value->LookUpSymbol(i)->type;
        if (type)
            ECGGetInvadingTypesFromEntryType(type, types, ECGInvasionAnalysisGetEscapingTypeClosure);
    }
}
