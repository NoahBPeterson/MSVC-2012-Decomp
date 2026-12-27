// Extracting a function's size estimate from its call-graph node.
#include "fleet/tuple_s012.h"
#include "context.h"

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

struct tagFUNC {
    char pad_0[0x84];
    int size;                                   // +0x84: what this function returns
    char pad_88[0xfc - 0x88];
    int flags_fc;                               // +0xfc
};
struct tagSYMBOL {
    char pad_0[0x58];
    tagFUNC *func;                              // +0x58
};
struct CompileState {
    char pad_0[0x58];
    tagFUNC *func;                              // +0x58
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char pad_0[4];
    tagSYMBOL *sym;                             // +4
    char pad_8[0xbb - 8];
    int field_bb;                               // +0xbb: the recorded size
};
#pragma pack(pop)

struct ProfileState {
    char pad_0[0x398];
    unsigned char flag_398;
};

// @ 0x1010af20 forced 0,1,2,4,5,6/3
int __fastcall InlExtractFuncSize(tagCALLGRAPHNODE *node)
{
    tagSYMBOL *sym = node->sym;
    if (!NoCodeGenPass.value &&
        !(((ProfileState *)((void *&)tlsContext.module))->flag_398 & 2) &&
        (!tlsContext.profileMode || (((CompileState *)((void *&)tlsContext.funcSymbol))->func->flags_fc & 0x40000)))
        return sym->func->size;
    return node->field_bb;
}
