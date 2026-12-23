// Side effects of stores.
#include "fleet/tuple_s045.h"
#include "accessors.h"

CHECKED_READ(field_58)

#pragma pack(push, 1)
struct BottomUpInformation {
    bool __thiscall get_ipIsNoReturn();
};
struct CallGraphNodeData {
    unsigned char pad[0x50];
    BottomUpInformation bui;
};
struct tagSYMBOL {
    unsigned char pad[0x20];
    unsigned char field_20;
    unsigned char pad2[0x34 - 0x21];
    unsigned char field_34;
    unsigned char pad3[0x3b - 0x35];
    int field_3b;
    unsigned char field_3f;
    unsigned char pad4[0x58 - 0x40];
    CallGraphNodeData *field_58;
};
#pragma pack(pop)

extern __declspec(thread) int tls_dd2c;

// @ 0x101e7830 exact
unsigned char __fastcall Tuple::QuerySideEffectForDeadStore(Tuple *t)
{
    if (t->kind != 0xe)
        return QuerySideEffectHelper(t, 1);
    tagSYMBOL *sym = GetCallFeSym(t);
    if (sym && (sym->field_20 & 0x80 ||
                sym->field_34 == 4 && (sym->field_3b & 0x8000) && Read_field_58(sym)->bui.get_ipIsNoReturn()))
        return true;
    if (!tls_dd2c && sym && sym->field_34 == 4 && (sym->field_3f & 4))
        return false;
    return QueryCallSideEffect(t);
}
