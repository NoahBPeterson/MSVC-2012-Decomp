#include "bottomup.h"
#include "fleet/tuple_s021.h"

// A probe's data, as kept on a tuple (Tuple::field_28).
struct PogoProbeData {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    Tuple *field_1c;
    void *field_20;
    int field_24;
    union { void *field_28; __int64 nonreturn; };       // 0x28
    int field_30[6];
    unsigned char field_48;
    unsigned char field_49;                             // 0x49
};

void __fastcall PogoTupRemoveBranch(Tuple *t);
void __fastcall PogoTupRemoveCall(Tuple *t);
void __fastcall PogoTupRemoveProbe(Tuple *t);

// @ 0x10207a40 exact
void __fastcall PogoTupRemove(Tuple *t)
{
    if (!(t->flags & TUPLE_IS_INSTR))
        return;
    PogoProbeData *p = (PogoProbeData *)t->field_28;
    if (!p)
        return;
    // The probe kind is compared in place twice; it is not loaded into a register.
    if (*(volatile int *)((char *)p + 4) == 0x13)
        PogoTupRemoveBranch(t);
    else if (*(volatile int *)((char *)p + 4) == 0x12)
        PogoTupRemoveCall(t);
    else if (t->kind == 0x14 && t->opcode == 0x58f)
        PogoTupRemoveProbe(t);
    t->field_28 = 0;
}

struct ArgSymbol {
    char field_0[0x18];
    Tuple *definition;
};

// The bottom-up information is a member at 0x50 of the symbol's call graph node, and the method is its own:
// the original calls ?get_ipIsNoReturn@BottomUpInformation@@QAE_NXZ.
struct CallGraphNodeData {
    unsigned char pad[0x50];
    BottomUpInformation bui;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0[8];
    unsigned char field_20;                             // 0x20
    unsigned char pad21[0x13];                          // 0x21..0x33
    unsigned char field_34;                             // 0x34
    unsigned char pad35[6];                             // 0x35..0x3a
    unsigned int field_3b;                              // 0x3b
    unsigned char pad3f[0x19];                          // 0x3f..0x57
    CallGraphNodeData *node;                            // 0x58
};
#pragma pack(pop)
int __fastcall InlMightInlineEntry(tagSYMBOL *, tagSYMBOL *);

// Whether a symbol might be inlined at its entry point.
// @ 0x102055c0 exact
int __fastcall PogoMightInline(tagSYMBOL *sym)
{
    if (InlMightInlineEntry(sym, 0) && !(sym->field_20 & 0x80)) {
        if (sym->field_34 != 4 || !(sym->field_3b & 0x8000))
            return 1;
        // Holding the node in a local before the member call keeps `lea ecx, [ecx + 0x50]` instead of `add ecx, 0x50`.
        CallGraphNodeData *node = sym->node;
        if (!node->bui.get_ipIsNoReturn())
            return 1;
    }
    return 0;
}
