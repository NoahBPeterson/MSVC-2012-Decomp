// One-word global initialisers from symbolemission.obj: each clears the
// wrapped global it names. The functions carry their addresses.
#include "startup.h"

struct tagMOD;
class SymbolEmission {
public:
    static AccessControlled<tagMOD *, ValidateNoWorkerWrite> CompilerGeneratedModule;
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

// @ 0x10294e40 exact
AccessControlled<tagMOD *, ValidateNoWorkerWrite> SymbolEmission::CompilerGeneratedModule;

// @ 0x10294e50 exact
AccessControlled<bool, ValidateNoWorkerWrite> SymbolEmission::DeferSymbolEmission;
