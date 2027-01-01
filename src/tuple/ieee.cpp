// IEEE semantics of a call.
#include "fesymbol.h"
#include "bottomup.h"
#include "fleet/tuple_s045.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    unsigned char pad[0x50];
    BottomUpInformation bui;
    int after;
};
#pragma pack(pop)

// @ 0x101e7350 exact
int __fastcall Tuple::CallHasIEEE(Tuple *t)
{
    if (CGnodes.value && !tlsContext.tls_dd00) {
        tagSYMBOL *sym = Tuple::GetCallFeSym(t);
        if (sym && sym->field_34 == 4 && (sym->field_3b_int & 0x8000)) {
            tagCALLGRAPHNODE *node = sym->field_58_callgraphnode;
            if (node->bui.get_hasNoIEEE())
                return 0;
        }
    }
    return 1;
}
