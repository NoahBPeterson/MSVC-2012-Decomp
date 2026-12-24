// build: ltcg
// Whether one call tuple is a candidate for inlining: the per-call test of the inline pass.
#include <intrin.h>
#include "accessors.h"

struct tagSYMBOL;
struct tagFUNC;
struct tagCALLGRAPHNODE;
class Tuple;

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                              // 0x4
    int field_8;
    tagSYM *base;                                   // 0xc
    int field_10;
    int field_14;
    Tuple *definition;                              // 0x18
};

class Tuple {
public:
    void *vtable;                                   // 0
    Tuple *next;                                    // 4
    int opcode;                                     // 8
    unsigned char kind;                             // 0xc
    char pad_d[0x24 - 0xd];
    union { int field_24; tagSYMBOL *symbol; tagSYM *sym; }; // 0x24
    unsigned field_28;                              // 0x28
    char pad_2c[0x30 - 0x2c];
    Tuple *src;                                     // 0x30
    char pad_34[0x48 - 0x34];
    unsigned short field_48;                        // 0x48

    __forceinline unsigned short get_number() const { unsigned short number = field_48; __assume(this != 0); return number; }
};

struct tagCALLGRAPHNODE {
    char pad_0[0xfc];
    unsigned flags_fc;                              // 0xfc
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x28];
    unsigned field_28;                              // 0x28: the function's number
    char pad_2c[0x58 - 0x2c];
    tagCALLGRAPHNODE *cg;                           // 0x58
    unsigned field_5c;                              // 0x5c: flags
    unsigned short field_60;                        // 0x60: instruction size
    char pad_62[0xaa - 0x62];
    tagSYMBOL *field_aa;                            // 0xaa
    unsigned flags_ae;                              // 0xae
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *entry;                               // 0
};

struct tagMAPENTRY {
    tagMAPENTRY *next;                              // 0
    tagSYMBOL *symbol;                              // 4
    char pad_8[4];
    unsigned char field_c;                          // 0xc
};

// The symbols that are being expanded, hashed by their number.
struct SymbolMap {
    tagMAPENTRY *buckets[0x400];

    __forceinline tagMAPENTRY *GetEntry(tagSYMBOL *symbol)
    {
        tagMAPENTRY *entry = buckets[symbol->field_28 & 0x3ff];
        while (entry && entry->symbol != symbol)
            entry = entry->next;
        return entry;
    }
    __forceinline int GetIsExpanding(tagSYMBOL *symbol)
    {
        tagMAPENTRY *entry = GetEntry(symbol);
        return entry ? entry->field_c & 1 : 0;
    }
};

struct ThreadState {
    char pad_0[0x858];
    SymbolMap symbols;                              // 0x858
    char pad_1858[0xdcf4 - 0x1858];
    int field_dcf4;
    char pad_dcf8[0xdd00 - 0xdcf8];
    int field_dd00;
    int field_dd04;
    int field_dd08;
    char pad_dd0c[0xdd24 - 0xdd0c];
    tagSYMBOL *field_dd24;
    char pad_dd28[0x1073c - 0xdd28];
    int field_1073c;
    char pad_10740[0x11598 - 0x10740];
    int field_11598;
    char pad_1159c[0x123f4 - 0x1159c];
    int field_123f4;
};

extern "C" unsigned long __readfsdword(unsigned long offset);
extern "C" int _tls_index;

static __forceinline ThreadState *State()
{
    int index = _tls_index;
    _ReadWriteBarrier();
    ThreadState *state = (ThreadState *)((void **)__readfsdword(0x2c))[index];
    __assume(state != 0);
    return state;
}

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass, MaxInlineeSize, NoCodeGenPass, FWvmSafe;

int __fastcall is_entrypoint_helper(tagSYMBOL *sym, int flag);
int __fastcall InlCallTupleIsPtInlCandidate(Tuple *t, tagFUNC *f, tagSYMBOL *sym, int flag);
int __fastcall InlMightInlineEntry(tagSYMBOL *entry, tagSYMBOL *caller);
// Its own body (src/pogo/pogo.cpp): the caller keeps a value in edx over the call, because this leaves edx alone.
struct tagPROBEINFO {
    char pad_0[0x4a];
    unsigned char field_4a;                         // 0x4a
};
__declspec(noinline) int __fastcall PogoIsNormalInlinee(Tuple *t)
{
    tagPROBEINFO *info = (tagPROBEINFO *)t->field_28;
    if (!info)
        return (int)info;
    return (info->field_4a >> 2) & 1;
}
CHECKED_READ(definition)
CHECKED_READ(src)
static __forceinline int InModule(ThreadState *state)
{
    if (!state->field_dd24)
        return 0;
    _ReadWriteBarrier();                            // the original reads it again
    return 1;
}

void __fastcall PogoInlineWarn(tagFUNC *f, Tuple *t, char *msg);
int __fastcall SSGetIsExpanding(tagSYMBOL *sym);
class BottomUpInformation {
public:
    static bool __fastcall IsReadDeterministic(tagSYMBOL *sym);
};
unsigned short *__fastcall und_namew(tagSYMBOL *sym, int flags);
unsigned short *__fastcall GetDPCallSiteInfoStr();
void __cdecl error(int number, ...);

extern char g_10028148[];

static __forceinline unsigned KindMask(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    unsigned mask = (1u << kind) & 6;
    __assume(mask <= 6);
    return mask;
}
static __forceinline unsigned char HasSummary(ThreadState *state, tagSYMBOL *callee)
{
    tagCALLGRAPHNODE *node = callee->cg;
    if (CGnodes.value && !state->field_dd00 && node)
        return (node->flags_fc >> 8) & 1;
    return 0;
}
// Whether an argument is the result of intrinsic 0x21e or 0x608, seen through a conversion.
static __forceinline int TakesIntrinsicResult(Tuple *call)
{
    for (Tuple *arg = call->src; arg; arg = arg->next) {
        if (KindMask(arg) && Read_definition(arg->sym)) {
            Tuple *value = Read_definition(arg->sym);
            if ((value->opcode == 0x50d || value->opcode == 0x524) && KindMask(Read_src(value)) &&
                Read_definition(Read_src(value)->sym)) {
                Tuple *source = Read_definition(Read_src(value)->sym);
                if (source->kind == 0x12 && (source->get_number() == 0x21e || source->get_number() == 0x608))
                    return 1;
            }
        }
    }
    return 0;
}

// @ 0x100bc330 forced 0,1,2,3,10,21,22,23,46,12,14,15,18,28,19,31,32,33,34,40,35,36,37,47,48,50,51,53,30,55,5,44,45,39,4,20,38,13,11,59,60,54/6,7,8,9,24,26,41,42,64,65,43,61,62,63,69,70,74,75,76,27,25~,16,17,29,58,56,57,49,71,72,73,52,66,67,68,77,78,79,80,81; lines docs/forced/100bc330.txt
int __fastcall InlCallTupleIsCandidate(Tuple *call, tagFUNC *func, int a3, int flags, int a5)
{
    Tuple *target = call->src;
    tagSYMBOL *callee;
    if (target->kind == 4)
        callee = target->symbol;
    else
        callee = target->sym->base->symbol;
    ThreadState *state = State();

    if (state->field_123f4) {
        if (is_entrypoint_helper(callee, 0))
            return 0;
        if (FWvmSafe.value && TakesIntrinsicResult(call))
            return 0;
    }
    if (call->field_48 & 1)
        return 0;
    if (!HasSummary(state, callee) || WpaBUPass.value) {
        if (!InlCallTupleIsPtInlCandidate(call, func, callee, a5))
            return 0;
    }
    if (state->field_1073c == 1 && (callee->flags_ae & 0x400))
        callee = callee->field_aa;
    if (InModule(state) && (state->field_dd24->field_5c & 0x8000000)) {
        if (!SSGetIsExpanding(callee))
            return 1;
        error(0x617, und_namew(callee, 1), GetDPCallSiteInfoStr());
        state->field_11598 = 1;
        return 0;
    }
    if (state->symbols.GetIsExpanding(callee) && !(flags & 0xf00))
        return 0;
    if (!InlMightInlineEntry(callee, func->entry))
        return 0;
    if (a3 && (callee->field_5c & 0x100))
        return 0;

    unsigned forced = callee->field_5c & 0x2000;
    if (!forced && (callee->field_5c & 0x200) && state->field_dcf4 && !FWvmSafe.value) {
        if (state->field_1073c == 2)
            PogoInlineWarn(func, call, g_10028148);
        return 0;
    }
    if (state->field_1073c == 2 && !PogoIsNormalInlinee(call))
        return 1;
    if (!state->field_dd08 && callee->field_60 >= MaxInlineeSize.value && !forced &&
        (!state->field_dcf4 || !callee->cg ||
         (!BottomUpInformation::IsReadDeterministic(callee) && !NoCodeGenPass.value) || SSGetIsExpanding(callee)))
        return 0;
    if (!state->field_dcf4 && !(callee->field_5c & 0x2080))
        return 0;
    return 1;
}
