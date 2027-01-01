// Closes the metadata section of the object file.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagCILMETASCOPE;
struct tagMOD {
    char field_0[8];
    void *metadata;
    char field_c[0x2e8];
    char scope[0x94];
    unsigned char field_388;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> obj_setcurrent;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmAmbientManaged;
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();
unsigned long newkey();
tagSYMBOL *newseg(const char *, char *, unsigned long, int, int);
tagSYMBOL *seginit(tagSYMBOL *);
void IMetaWrite(tagCILMETASCOPE *);
void IMetaEmit(tagCILMETASCOPE *, unsigned long (*)(unsigned char *, unsigned long));
// @ 0x100f1f20 forced 0,1,2,3,4/5,6,7; conv ?IMetaEmit@@YIXPAUtagCILMETASCOPE@@P6IKPAEK@Z@Z dead=1; frame align pad
void CoffCloseMetaData()
{
    unsigned long key = newkey();
    tagSYMBOL *segment = newseg(".cormeta", "CORMETA", key, 0x1a, 1);
    seginit(segment);
    segment->alignment = 1;
    obj_setcurrent.value(segment);
    tagMOD *mod = tlsContext.module;
    if ((mod->field_388 & 4) || FWvmAmbientManaged.value) {
        if (mod->metadata)
            IMetaEmit((tagCILMETASCOPE *)mod->scope, 0);
        return;
    }
    if (mod->metadata)
        IMetaWrite((tagCILMETASCOPE *)mod->scope);
    CoUninitialize();
}
