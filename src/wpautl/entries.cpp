// build: ltcg /Ob1
#include "fesymbol.h"
#include "tuple.h"

struct tagBV;
struct tagSSRTREE {
    tagBV *reads;
    tagBV *writes;
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[0x1c];
    unsigned scratch;
    char field_24[0x72];
    tagSSRTREE *unaliased;
    char field_9a[0x18];
    unsigned char flags;
    char field_b3[0x36];
    unsigned short scratchLow, scratchHigh; // cleared together with a single store at +0xe9
};

#pragma pack(pop)

struct SymbolInfo {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[8];
    int field_10;
};
struct tagSYM {
    TupleType type;
    char field_4[8];
    SymbolInfo *info;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaModConservativeSummarySideEffect;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
tagCALLGRAPHNODE *WpaChkCallCG(Tuple *);
int WpaSbvTestBit(tagBV *, unsigned long);
int WpaSymbolCanBeGlobConst(tagSYMBOL *);
int WpaSsrIsCtor(tagSYMBOL *);
Tuple *GoptFindCopyInitValue(tagFUNC *, tagSYM *, TupleType, int);
Tuple *WpaGenRangeAssume(Tuple *, Tuple *, TupleType, unsigned char);

// @ 0x100cf4c0 forced 0,1,2,3,4,6,7,8,5~
int WpaEntryIsInWPAScope(tagSYMBOL *sym)
{
    if (!Ltcg.value || !sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    unsigned storage = (sym->attributes >> 5) & 15;
    if (storage != 5 && storage != 3)
        return 0;
    return 1;
}

// @ 0x100cead0 exact
tagCALLGRAPHNODE *WpaChkEntryCG(tagSYMBOL *sym)
{
    if (Ltcg.value && WpaEntryIsInWPAScope(sym))
        return sym->entry;
    return 0;
}

// @ 0x10109ff0 exact
int WpaEntryMightBeTrackable(tagSYMBOL *sym)
{
    if (!sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    return !(sym->flags & 0x2400);
}

// @ 0x100cea50 exact
int WpaSymIsSafe(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->info->symbol;
    return symbol && symbol->kind == 1 && (symbol->attributes & 0x1e0) != 0x40 &&
           !(symbol->flags & 0x2000);
}

// @ 0x10156180 forced 0,1,2,4,3; speed off
int WpaSymCanBeGlobConst(tagSYM *sym)
{
    int result = 0;
    SymbolInfo *info = sym->info;
    if (info->symbol && !info->field_10 && WpaSymbolCanBeGlobConst(info->symbol))
        result = 1;
    return result;
}

// @ 0x100cf940 forced 0,1,2,3,6,7,4,5; speed off
int WpaTupIsNoAliasCall(Tuple *call)
{
    if (call->kind != 0xe)
        return 0;
    tagSYMBOL *sym = Tuple::GetCallFeSym(call);
    return sym && sym->kind == 4 && !WpaEntryIsInWPAScope(sym) && (sym->flags & 0x8000000);
}

// @ 0x101acc40 exact
int WpaTupIsCtorCall(Tuple *call)
{
    // The call flags are tested a byte at a time.
    const unsigned char *flags = (const unsigned char *)&call->field_40;
    return call->kind == 0xe && ((flags[1] & 8) || WpaSsrIsCtor(Tuple::GetCallFeSym(call)));
}

// Missing summaries conservatively allow unknown effects.
// @ 0x100ced00 exact
int WpaCallHasUnknownUnaliasedSideEffect(Tuple *call)
{
    tagCALLGRAPHNODE *node = WpaChkCallCG(call);
    return node ? (node->flags >> 2) & 1 : 1;
}

// @ 0x10137790 exact
int WpaEntryHasUnknownUnaliasedSideEffect(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *node = WpaChkEntryCG(sym);
    return node ? (node->flags >> 2) & 1 : 1;
}

// @ 0x1016a590 forced 0,1,3,2,4,5
tagBV *WpaGetEntryUnaliasedGlobalsAccessed(tagSYMBOL *sym, int writes)
{
    tagCALLGRAPHNODE *node = WpaChkEntryCG(sym);
    if (node) {
        tagSSRTREE *effects = node->unaliased;
        if (writes)
            return effects->writes;
        return effects->reads;
    }
    return 0;
}

// @ 0x1016a480 exact
int WpaSymbolIsKilledBeforeDynInitializers(tagSYMBOL *sym)
{
    tagSSRTREE *summary = WpaModConservativeSummarySideEffect.value;
    return summary ? WpaSbvTestBit(summary->writes, sym->key) : 1;
}

// @ 0x101a0c40 exact
void WpaClearScratchFields()
{
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        node->scratch = 0;
        node->scratchLow = node->scratchHigh = 0;
    }
}

// @ 0x1012cf10 exact
Tuple *WpaConstructGlobInitValue(tagFUNC *func, tagSYM *sym)
{
    return GoptFindCopyInitValue(func, sym, sym->type, 0);
}

// @ 0x101b0860 exact
Tuple *WpaGenConstGlobAssume(Tuple *instr, Tuple *value, TupleType type)
{
    return WpaGenRangeAssume(instr, value, type, 1);
}
