// build: /O2
// Fills the run-time part of the table of store opcodes, by type index (WvmMakeIndirLoadStore reads it).
#include "startup_table.h"
#include "typemap.h"
#include "wvm_opcodes.h"

// What stores through an address.
// @ 0x10295c00 exact
TypeMap<unsigned long> g_103f9bc0(
    WVM_STIND_I1, WVM_STIND_I2, WVM_STIND_I4, WVM_STIND_I8,
    WVM_STIND_I1, WVM_STIND_I2, WVM_STIND_I4, WVM_STIND_I8,
    WVM_STIND_R4, WVM_STIND_R8, WVM_STIND_REF, WVM_STIND_REF);
