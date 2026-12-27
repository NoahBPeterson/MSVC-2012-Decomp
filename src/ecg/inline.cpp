// Whole-program inlining decisions.
#include "fleet/tuple_s084.h"
#include "context.h"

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
