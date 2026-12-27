// build: /Ob1
#include "context.h"
struct tagMOD {
    char field_0[0x394];
    unsigned flags;
    int flags398;
};
struct DiffSizeNode;

extern tagMOD MainMod;
enum tagMEMPOOL { POOL_DIFFERENT_SIZE = 0x11 };
void freemem(tagMEMPOOL);
void LtcgWarnAboutDifferentSizeSymbols();
void ModResetSsrList();
void ModResetReplacedSymtab();
void build_Text_seg();
void build_Symbols_seg();
void build_Types_seg();

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<DiffSizeNode *, ValidateNoWorkerWrite> g_103e7f68;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e81b8;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> AllocationGranularity;

// @ 0x100fda20 exact
unsigned roundUp(unsigned size) throw()
{
    unsigned remainder = size % AllocationGranularity.value;
    if (remainder)
        size += AllocationGranularity.value - remainder;
    return size;
}

// @ 0x100f80a0 exact
void LtcgCleanupPreviousModule()
{
    LtcgWarnAboutDifferentSizeSymbols();
    g_103e7f68.value = 0;
    ModResetSsrList();
    ModResetReplacedSymtab();
    freemem(POOL_DIFFERENT_SIZE);
}

// @ 0x101a7570 exact
void LtcgInitCodegen()
{
    tlsContext.module = 0;
    LtcgCleanupPreviousModule();
    g_103e81b8.value = 1;
}

// @ 0x100f2be0 exact
void LtcgBuildSegments()
{
    build_Text_seg();
    build_Symbols_seg();
    if (tlsContext.module->flags & 0x1000)
        build_Types_seg();
}

// @ 0x101ad8c0 forced 0,1,3,5,7,8,2,4,6
unsigned long LtcgGetCilObjHeaderSize()
{
    int flags = MainMod.flags398;
    int version = (flags & 2) || ((flags & 8) && flags >= 0) ? 2 : 1;
    switch (version) {
    case 1: return 0x20;
    default: return 0x2c;
    }
}
