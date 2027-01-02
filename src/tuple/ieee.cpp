// IEEE semantics of a call.
#include "callgraphnode.h"
#include "fesymbol.h"
#include "bottomup.h"
#include "tuple.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

// @ 0x101e7350 exact
int __fastcall Tuple::CallHasIEEE(Tuple *t)
{
    if (CGnodes.value && !tlsContext.tls_dd00) {
        tagSYMBOL *sym = Tuple::GetCallFeSym(t);
        if (sym && sym->field_34 == 4 && (sym->field_3b_int & 0x8000)) {
            tagCALLGRAPHNODE *node = sym->field_58_callgraphnode;
            if (node->bottomUp.get_hasNoIEEE())
                return 0;
        }
    }
    return 1;
}
