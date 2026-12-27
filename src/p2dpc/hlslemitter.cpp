// HLSLEmitter helpers from p2dpc.obj.
#include "fleet/p2dpc_s018.h"


// HLSLEmitter derives from DPCCodeEmitter: the text buffer is at +0x18 (a vptr precedes it).
struct HLSLEmitter {
    char field_0[0x14];
    DPCCodeEmitter::TextBuffer text;
private:
    virtual void GenGroupVarStorageClass();
};

// (also written as 0x102303d0 in src/p2dpc/emit.cpp, exact there; that one counts)
void HLSLEmitter::GenGroupVarStorageClass() { text.Append("groupshared "); }
