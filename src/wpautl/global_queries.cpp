// build: /Ob1
#include "context.h"
struct tagSSRTREE;
class BottomUpInformation {
public:
    tagSSRTREE *get_ipKilledSafeGlobs();
    bool get_ipSafeGlobalNotKilled();
};
struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation info;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned attributes;
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;
};
#pragma pack(pop)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe, NoCodeGenPass, Fcvtcil, WpaBUPass;
int WpaSymbolCanBeGlobConst(tagSYMBOL *);
unsigned SSGetIsWpaNoConst(tagSYMBOL *);

// @ 0x10181510 exact
tagSSRTREE *WpaGet_SS_EEIPKILLEDSAFEGLOBS(tagSYMBOL *sym)
{
    if (CGnodes.value && !tlsContext.tls_dd00 && sym && (sym->attributes & 0x8000)) {
        tagCALLGRAPHNODE *node = sym->entry;
        return node->info.get_ipKilledSafeGlobs();
    }
    return 0;
}

// @ 0x10181570 exact
int WpaGet_SS_EEIPSAFEGLOBALNOTKILLED(tagSYMBOL *sym)
{
    if (CGnodes.value && !tlsContext.tls_dd00 && sym && (sym->attributes & 0x8000)) {
        // Holding the entry in a local before the member call keeps `lea ecx, [ecx + 0x50]` instead of `add ecx, 0x50`.
        tagCALLGRAPHNODE *entry = sym->entry;
        return entry->info.get_ipSafeGlobalNotKilled();
    }
    return 0;
}

// @ 0x101561b0 forced 0,1,2,4,5,6,9,11,10,3~,7,8
int WpaSymbolIsGlobConst(tagSYMBOL *sym)
{
    int result = 0;
    if (!tlsContext.optimizing || FWvmSafe.value || (NoCodeGenPass.value && WpaBUPass.value) || Fcvtcil.value)
        return 0;
    if (sym && WpaSymbolCanBeGlobConst(sym) && !SSGetIsWpaNoConst(sym))
        result = 1;
    return result;
}

struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[15];
};
struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    char field_4[0x25];
    unsigned char flags;
};
unsigned char WpaConstInRange(tagWPACONSTINFO, tagWPARANGEDESC *);

// @ 0x1012dde0 forced 0,5,1,3,4,6,2; frame align pad
void WpaCheckRangesForConst(tagWPACONSTINFO value, tagWPARANGEDESC *range)
{
    for (; range; range = range->next) {
        if (WpaConstInRange(value, range))
            range->flags &= ~2;
        else
            range->flags &= ~1;
    }
}
