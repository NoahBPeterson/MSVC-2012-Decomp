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


#pragma pack(push, 1)
#pragma pack(pop)
