// IEEE semantics of a call.
#include "fleet/tuple_s045.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

#pragma pack(push, 1)
struct BottomUpInformation {
    bool __thiscall get_hasNoIEEE();
};
struct CallGraphNodeData {
    unsigned char pad[0x50];
    BottomUpInformation bui;
    int after;
};
struct tagSYMBOL {
    unsigned char pad[0x34];
    unsigned char field_34;
    unsigned char pad2[0x3b - 0x35];
    int field_3b;
    unsigned char pad3[0x58 - 0x3f];
    CallGraphNodeData *field_58;
};
#pragma pack(pop)

// @ 0x101e7350 exact
int __fastcall Tuple::CallHasIEEE(Tuple *t)
{
    if (CGnodes.value && !tlsContext.tls_dd00) {
        tagSYMBOL *sym = Tuple::GetCallFeSym(t);
        if (sym && sym->field_34 == 4 && (sym->field_3b & 0x8000)) {
            CallGraphNodeData *node = sym->field_58;
            if (node->bui.get_hasNoIEEE())
                return 0;
        }
    }
    return 1;
}
