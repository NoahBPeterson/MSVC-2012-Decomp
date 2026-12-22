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
extern unsigned LTCGSpeculativeInliningMaxCalleeInstructions;
extern __declspec(thread) int tls_dd08;

// @ 0x101c1120 exact
int __fastcall LTCGCanSpeculativelyInline(Tuple *t)
{
    for (Tuple *s = t->src; s; s = s->next) {
        if ((1 << s->kind) & 6) {
            SpecNode *outer = (SpecNode *)s->field_24;
            if (outer->field_18 && outer->field_18->opcode == 0x57a)
                return 0;
        }
    }
    return 1;
}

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

// @ 0x101c1840 open regalloc: needs the same shared return register and TLS accessor as the original
int __fastcall LTCGShouldSpeculativeInline(tagCALLGRAPHNODE *node)
{
    if (node->field_4->field_5c & 0x2000)
        return 1;
    if (node->field_b2 & 3)
        return 0;
    unsigned count = node->field_cf - node->field_d3;
    if (count < 1)
        return 0;
    if (count > LTCGSpeculativeInliningMaxCalleeInstructions)
        return 0;
    if (!(node->field_fc & 0x400))
        return 0;
    if (node->field_4->field_20 & 0x80)
        return 0;
    if (!InlMightInlineEntry(node->field_4, 0))
        return 0;
    return tls_dd08 != 0;
}
