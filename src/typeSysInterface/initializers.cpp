// One-word global initialisers from typeSysInterface.obj. The functions
// carry their addresses; the TypeSystem globals are named, the two
// address-named ones are not.
#include "startup.h"

struct tagBV;
namespace TypeSystem {
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> closenessExceptions;
extern AccessControlled<int, ValidateNoWorkerWrite> fEasyDebugHelper;
extern AccessControlled<int, ValidateNoWorkerWrite> fTypesAreClosedByDefault;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> typeOptCfgFileName;
}

// @ 0x10294ec0 exact
TupleType g_103f34e4(TY_UNSIGNED, 4);

// @ 0x10294ed0 exact
TupleType g_103f35ec(TY_VOID, 0);

// @ 0x10294ee0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> TypeSystem::closenessExceptions;

// @ 0x10294f10 exact
AccessControlled<int, ValidateNoWorkerWrite> TypeSystem::fEasyDebugHelper;

// @ 0x10294f20 exact
AccessControlled<int, ValidateNoWorkerWrite> TypeSystem::fTypesAreClosedByDefault;

// @ 0x10294f50 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> TypeSystem::typeOptCfgFileName;
