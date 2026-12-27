// Initialisers of lowerw.obj's opcode tables, which are indexed by TupleType::GetIndex(). The entries left out here
// stay 0. The functions and the tables have no public names, so they carry their addresses.
// build: /O2
// /O2: the original stores every constant directly; /O1 would share repeated ones in a register.
#include "startup_table.h"
#include "typemap.h"
#include "opcodes.h"
#include "wvm_opcodes.h"

// What loads an element of an array, by its type.
// @ 0x10295900 exact
TypeMap<unsigned long> g_103f9b18(
    WVM_LDELEM_I1, WVM_LDELEM_I2, WVM_LDELEM_I4, WVM_LDELEM_I8,
    WVM_LDELEM_U1, WVM_LDELEM_U2, WVM_LDELEM_U4, WVM_LDELEM_I8,
    WVM_LDELEM_R4, WVM_LDELEM_R8, WVM_LDELEM_REF, WVM_LDELEM_REF);

// What loads a constant.
// @ 0x10295980 exact
TypeMap<unsigned long> g_103f99c8(
    WVM_LDC_I4, WVM_LDC_I4, WVM_LDC_I4, WVM_LDC_I8,
    WVM_LDC_I4, WVM_LDC_I4, WVM_LDC_I4, WVM_LDC_I8,
    WVM_LDC_R4, WVM_LDC_R8, WVM_LDNULL, WVM_LDNULL);

// What loads through an address.
// @ 0x10295a00 exact
TypeMap<unsigned long> g_103f9a70(
    WVM_LDIND_I1, WVM_LDIND_I2, WVM_LDIND_I4, WVM_LDIND_I8,
    WVM_LDIND_U1, WVM_LDIND_U2, WVM_LDIND_I4, WVM_LDIND_I8,
    WVM_LDIND_R4, WVM_LDIND_R8, WVM_LDIND_REF, WVM_LDIND_REF);

// What converts a signed number with a check for overflow.
// @ 0x10295a80 exact
TypeMap<unsigned long> g_103f9db8(
    WVM_CONV_OVF_I1, WVM_CONV_OVF_I2, WVM_CONV_OVF_I4, WVM_CONV_OVF_I8,
    WVM_CONV_OVF_U1, WVM_CONV_OVF_U2, WVM_CONV_OVF_U4, WVM_CONV_OVF_U8,
    OPCODE_COUNT, OPCODE_COUNT, OPCODE_COUNT, OPCODE_COUNT);

// The same for an unsigned one.
// @ 0x10295b00 exact
TypeMap<unsigned long> g_103f9e60(
    WVM_CONV_OVF_I1_UN, WVM_CONV_OVF_I2_UN, WVM_CONV_OVF_I4_UN, WVM_CONV_OVF_I8_UN,
    WVM_CONV_OVF_U1_UN, WVM_CONV_OVF_U2_UN, WVM_CONV_OVF_U4_UN, WVM_CONV_OVF_U8_UN,
    OPCODE_COUNT, OPCODE_COUNT, OPCODE_COUNT, OPCODE_COUNT);

// What stores an element of an array.
// @ 0x10295b80 exact
TypeMap<unsigned long> g_103f9c68(
    WVM_STELEM_I1, WVM_STELEM_I2, WVM_STELEM_I4, WVM_STELEM_I8,
    WVM_STELEM_I1, WVM_STELEM_I2, WVM_STELEM_I4, WVM_STELEM_I8,
    WVM_STELEM_R4, WVM_STELEM_R8, WVM_STELEM_REF, WVM_STELEM_REF);
