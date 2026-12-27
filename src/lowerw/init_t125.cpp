// One-time initialization of the lowerer.
#include "fleet/lowerw_s007.h"

struct tagSYMBOL;
struct InitMod {
    InitMod *next_0;
    void *field_4;
    char pad[0x390];
    unsigned char flags_398;
};

extern __declspec(thread) void *tls_854;

void __fastcall WvmSetReferenceOpcodes();
void __fastcall WvmCreateIndirCallSymbol();
unsigned long __fastcall newkey();
tagSYMBOL *__fastcall newseg(const char *, char *, unsigned long, int, int);
tagSYMBOL *__fastcall seginit(tagSYMBOL *);

struct tagMOD;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmAmbientManaged;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> WvmFuncPtrRelocsKey;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmMbRequiresIndir;

// @ 0x10197400 forced 0,1,2,3,4,5,7,6; shrinkwrap off
void __fastcall WvmInit()
{
    WvmSetReferenceOpcodes();

    // Up to the first module with flag 2; each one passed on the way is stored in the thread block.
    InitMod *mod;
    for (mod = (InitMod *)ModListHead.value; mod; mod = mod->next_0) {
        tls_854 = mod->field_4;
        if (mod->flags_398 & 2)
            break;
    }
    if (!mod && !FWvmAmbientManaged.value)
        return;

    WvmCreateIndirCallSymbol();
    unsigned long key = newkey();
    WvmFuncPtrRelocsKey.value = key;
    tagSYMBOL *seg = newseg(".rdata$ilfixup", "WVMFUNCPTRRELOCS", key, 0x18, 1);
    seginit(seg);
    *(int *)((char *)seg + 0x43) = 4;
    FWvmMbRequiresIndir.value = 0;
}
