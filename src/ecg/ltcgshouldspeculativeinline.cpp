// Whole-program inlining decisions.
#include "fleet/tuple_s084.h"

struct tagFUNC;
struct tagCALLGRAPHNODE;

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
extern __declspec(thread) int tls_dd08;

struct tagSYMBOL {
    char field_0[0x20];
    unsigned char field_20;
    char field_21[0x3b];
    unsigned field_5c;
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[4];
    tagSYMBOL *field_4;
    char field_8[0xaa];
    unsigned char field_b2;
    char field_b3[0x1c];
    unsigned field_cf;
    unsigned field_d3;
    char field_d7[0x25];
    unsigned field_fc;
};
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
    if (node->field_4->field_20 & 0x80)
        return 0;
    if (!InlMightInlineEntry(node->field_4, 0))
        return 0;
    return tls_dd08 != 0;
}

// @ 0x101c1840 exact
int __fastcall LTCGShouldSpeculativeInline(tagCALLGRAPHNODE *node)
{
    if (node->field_4->field_5c & 0x2000)
        return 1;
    return IsCheapToInline(node);
}

void __fastcall LTCGInsertVCallCheck(tagFUNC *func, Tuple *t, tagSYMBOL *sym, int, int);