// One-word global initialisers from ip-MoCOM.obj. The functions and the
// address-named globals carry their addresses; GlobalAIPInfo has a public name.
#include "startup.h"

namespace MoCOM {
class AIPTagInfo;
class MergedTagInformation;
extern AccessControlled<AIPTagInfo *, ValidateNoWorkerWrite> GlobalAIPInfo;
extern AccessControlled<MergedTagInformation *, ValidateNoWorkerWrite> MergedTagsForBuffers;
} // namespace MoCOM

// @ 0x10283dd0 exact
AccessControlled<unsigned char, ValidateNoWorkerWrite> g_103e78de(1);

// @ 0x10283de0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f30;

// @ 0x10283df0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f28;

// @ 0x10283e00 exact
AccessControlled<MoCOM::AIPTagInfo *, ValidateNoWorkerWrite> MoCOM::GlobalAIPInfo;

// @ 0x10283e10 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f24;

// @ 0x10283e20 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f20;

// @ 0x10283e30 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f1c;

// @ 0x10283e40 exact
AccessControlled<MoCOM::MergedTagInformation *, ValidateNoWorkerWrite> MoCOM::MergedTagsForBuffers;

// @ 0x10283e50 exact
AccessControlled<const char *, ValidateNoWorkerWrite> g_103e7f4c("__$MoCOMBufferFormal");

// @ 0x10283e60 exact
AccessControlled<const char *, ValidateNoWorkerWrite> g_103e7f48("__$MoCOMBuffer");

// @ 0x10283e70 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f44(8);

// @ 0x10283e80 exact
TupleType g_103e7f38(TY_SIGNED, 4);

// @ 0x10283e90 exact
TupleType g_103e7f40(TY_SIGNED, 8);

// @ 0x10283ea0 exact
TupleType g_103e7f3c(TY_VOID, 0);

// @ 0x10283eb0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f2c;

// @ 0x10283ec0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f34;
