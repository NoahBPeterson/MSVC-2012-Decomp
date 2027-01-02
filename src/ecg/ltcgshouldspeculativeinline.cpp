// Whole-program inlining decisions.
#include "callgraph.h"
#include "fesymbol.h"
#include "tuple.h"
#include "context.h"

int __fastcall InlMightInlineEntry(tagSYMBOL *, tagSYMBOL *);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<unsigned, ValidateNoWorkerWrite> LTCGSpeculativeInliningMaxCalleeInstructions;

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

