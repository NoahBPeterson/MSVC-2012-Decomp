// The bytes of the MSIL instructions, for objects and for reference assemblies, filled from the metadata table.
#include "wvm_opcodes.h"

struct RefOpcodeEntry {
    int opcode;
    unsigned char ref[3];
    unsigned char std[3];
    unsigned char pad[2];
};
extern const RefOpcodeEntry g_10004410[];
tagENCODEW WvmInstrEncodeRef[WVM_OPCODE_COUNT];
tagENCODEW WvmInstrEncodeStd[WVM_OPCODE_COUNT];

// @ 0x10197490 exact
void __fastcall WvmSetReferenceOpcodes()
{
    for (unsigned i = 0; i < 0x126; ++i) {
        const RefOpcodeEntry *p = &g_10004410[i];
        int index = p->opcode - 0x5bb;
        WvmInstrEncodeRef[index].size = p->ref[0];
        WvmInstrEncodeRef[index].first = p->ref[1];
        WvmInstrEncodeRef[index].last = p->ref[2];
        WvmInstrEncodeStd[index].size = p->std[0];
        WvmInstrEncodeStd[index].first = p->std[1];
        WvmInstrEncodeStd[index].last = p->std[2];
    }
}
