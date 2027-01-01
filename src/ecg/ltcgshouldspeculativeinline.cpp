// Whole-program inlining decisions.
#include "callgraph.h"
#include "fesymbol.h"
#include "fleet/tuple_s084.h"
#include "context.h"

struct tagFUNC;

struct SpecNode {
    char field_0[8];
    int opcode;                 // 0x8
    char field_c[0xc];
    SpecNode *field_18;         // 0x18
};

int __fastcall InlMightInlineEntry(tagSYMBOL *, tagSYMBOL *);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<unsigned, ValidateNoWorkerWrite> LTCGSpeculativeInliningMaxCalleeInstructions;


#pragma pack(push, 1)
#pragma pack(pop)

// Whether the callee is small and simple enough. An inline function of its own: with these tests written out in the
// caller, the compiler keeps the symbol in eax instead of esi.
static __forceinline int IsCheapToInline(tagCALLGRAPHNODE *node)
{
    if (node->field_b2 & 3)
        return 0;
    unsigned count = node->field_cf - node->field_d3;
    if (count < 1)
        return 1;
    if (count > LTCGSpeculativeInliningMaxCalleeInstructions.value)
        return 0;
    if (!(node->field_fc & 0x400))
        return 0;
    if (node->symbol->flags_u8 & 0x80)
        return 0;
    if (!InlMightInlineEntry(node->symbol, 0))
        return 0;
    return tlsContext.favorSpeed != 0;
}

// @ 0x101c1840 exact
int __fastcall LTCGShouldSpeculativeInline(tagCALLGRAPHNODE *node)
{
    if (node->symbol->field_5c & 0x2000)
        return 1;
    return IsCheapToInline(node);
}

void __fastcall LTCGInsertVCallCheck(tagFUNC *func, Tuple *t, tagSYMBOL *sym, int, int);