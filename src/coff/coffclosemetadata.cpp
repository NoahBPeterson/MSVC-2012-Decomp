// Closes the metadata section of the object file.
#include "context.h"
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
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
