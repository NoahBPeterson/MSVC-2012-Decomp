// build: ltcg /Ob1
// The parameters of a call that are constant (wpatd.obj): the first call of a function lists them in its call graph
// entry, and every later call strikes out the ones it passes another value for.
#include "tuple.h"

struct s_realt;
struct tagWPACONSTINFO {
    unsigned char kind;                                 // 0: not known, 5: the address of a symbol
    char field_1[7];
    union {
        __int64 integer;
        s_realt *real;
        tagSYMBOL *symbol;
    };
};
struct tagCONSTPARAMINFO {
    unsigned char param;                                // from 1; 0 ends the list, 0xff: struck out
    char field_1[7];
    tagWPACONSTINFO value;
};
struct tagCALLGRAPHNODE {
    char field_0[0x28];
    tagCONSTPARAMINFO *constParams;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                                     // 0x20
    char field_24[0x10];
    unsigned char kind;                                 // 0x34
    unsigned char field_35;
    unsigned char flags36;                              // 0x36
    char field_37[4];
    unsigned attributes;                                // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;                            // 0x58
    char field_5c[0x4e];
    tagSYMBOL *original;                                // 0xaa
    unsigned flagsAe;                                   // 0xae
};
#pragma pack(pop)
struct tagSYM {
    TupleType type;                                     // 0
    tagSYMBOL *symbol;                                  // 4
    unsigned char storage;                              // 8
    char field_9[3];
    tagSYM *base;                                       // c
    tagSYM *next;                                       // 10
    int field_14;
    Tuple *def;                                         // 18
    int field_1c;
    unsigned reg;                                       // 20
};
struct tagFUNC {
    char field_0[0xe8];
    unsigned flagsE8;                                   // e8
};
struct tagBV {
    void *words;
    char pool;
};
enum tagMEMPOOL { MEMPOOL_WPA_BV = 9 };
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, Ltcg;
extern const unsigned long RegAttrib[];
extern tagWPACONSTINFO *g_103f985c;                     // what is known of each SSA name's value

int MscNumActualParameters(Tuple *);
int MscNumFormalParameters(tagSYMBOL *);
int WpaWpaParamIsConst(unsigned, tagSYMBOL *, unsigned char *);
int WpaEqualConstInfo(tagWPACONSTINFO *, tagWPACONSTINFO *);
char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvFree(tagBV *);

// The callees stand here so that c2 sees which registers they leave alone.
__declspec(noinline) int WpaEntryMightBeTrackable(tagSYMBOL *sym)
{
    if (!sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    return !(sym->flags & 0x2400);
}
__declspec(noinline) int MscCanReorderParams(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 && (sym->flagsAe & 0x400))
        sym = sym->original;
    return !(sym->flags & 0x2440);
}
__declspec(noinline) tagCONSTPARAMINFO *WpaEntryConstParamInfo(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *entry = sym->entry;
    if (!entry)
        return 0;
    return entry->constParams;
}
__declspec(noinline) void WpaClearConstParamInfo(unsigned char index, tagCONSTPARAMINFO *info)
{
    if (PogoMasterFlag.value != 1)
        info[index].param = 0xff;
}
__declspec(noinline) void WpaClearEntryConstParamInfo(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *entry = sym->entry;
    if (entry)
        entry->constParams = (tagCONSTPARAMINFO *)getmem(5, sizeof(tagCONSTPARAMINFO));
}
__declspec(noinline) int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->base->symbol;
    return symbol && (symbol->flags36 & 0x20);
}

static __forceinline bool IsMachineReg(Tuple *leaf)
{
    return leaf->kind == KIND_REG && leaf->reg && leaf->reg->storage == 1 && (RegAttrib[leaf->reg->reg] & 4);
}
static __forceinline unsigned SsaNumber(Tuple *t)
{
    return (unsigned)t->field_14 >> 2;
}
static __forceinline bool IsParameter(Tuple *arg)
{
    return ((1 << arg->kind) & 6) != 0;
}
static __forceinline bool IsParameterDef(Tuple *def)
{
    return def->opcode == 0x50d || def->opcode == 0x524;
}
static __forceinline int IsVariable(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    __assume(leaf != 0);
    return mask;
}
static __forceinline int IsMemory(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    int mask = (1 << kind) & 0x60;
    __assume(leaf != 0);
    return mask;
}
static __forceinline Tuple *DefOf(tagSYM *sym)
{
    Tuple *tuple = sym->def;
    __assume(sym != 0);
    return tuple;
}
static __forceinline tagWPACONSTINFO &ConstOf(unsigned number)
{
    tagWPACONSTINFO *constants = g_103f985c;
    __assume(number != 0);
    return constants[number];
}
static __forceinline bool IsKind(const tagWPACONSTINFO &constant, unsigned char kind)
{
    return constant.kind == kind;
}
// Whether the value is an SSA name whose constant is known; its number.
static __forceinline bool HasKnownConst(Tuple *dst, unsigned &number)
{
    if (!(IsVariable(dst) || IsMemory(dst)) || IsMachineReg(dst))
        return false;
    number = SsaNumber(dst);
    return number && !IsKind(g_103f985c[number], 0);
}

// @ 0x10107420 open 85% regalloc: whole body; the best forced build still differs in about 50 instructions. The zero in ebx comes back with copyprop off for the first use of none, prio _none$1=1 and recalc _none$1#1=off; left are the spills of call, dst and the table index in the first loop, the byte counters of the last, and the block order
void WpaCollectCallConstParamInfo(tagFUNC *func, Tuple *call, tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 || !sym || !Ltcg.value || !WpaEntryMightBeTrackable(sym) || !MscCanReorderParams(sym))
        return;
    if (MscNumActualParameters(call) != MscNumFormalParameters(sym) || (func->flagsE8 & 0x800000)) {
        WpaClearEntryConstParamInfo(sym);
        return;
    }
    tagCALLGRAPHNODE *entry = sym->entry;
    tagCONSTPARAMINFO *info = WpaEntryConstParamInfo(sym);
    if (info) {
        unsigned char index;
        unsigned char param = 0;
        for (Tuple *arg = call->src->next; arg; arg = arg->next) {
            if (!IsParameter(arg))
                continue;
            Tuple *def = arg->sym->def;
            if (!def || !IsParameterDef(def))
                continue;
            if (def->opcode == 0x50d && WpaWpaParamIsConst(param + 1, sym, &index)) {
                Tuple *dst = def->dst;
                unsigned number;
                tagWPACONSTINFO *expected, *actual;
                if (((1 << dst->kind) & 0x66) && !IsMachineReg(dst) && (number = SsaNumber(dst)) != 0 &&
                    (expected = &info[index].value, actual = &g_103f985c[number], expected->kind == actual->kind)) {
                    if (!WpaEqualConstInfo(expected, actual))
                        WpaClearConstParamInfo(index, info);
                } else if (IsKind(info[index].value, 5)) {
                    Tuple *src = def->src;
                    if (src->kind != 2 || !src->sym || src->sym->base->next || !src->sym->base->symbol ||
                        !WpaSymIsGlobal(src->sym) || src->sym->symbol != info[index].value.symbol)
                        WpaClearConstParamInfo(index, info);
                } else
                    WpaClearConstParamInfo(index, info);
            }
            ++param;
        }
        return;
    }

    tagBV *constants = BvAllocPbv(MEMPOOL_WPA_BV);
    constants->pool = MEMPOOL_WPA_BV;
    unsigned char count = 0;
    unsigned char position = 0;
    for (Tuple *passed = call->src->next; passed; passed = passed->next) {
        if (!IsVariable(passed) || !DefOf(passed->sym))
            continue;
        Tuple *setter = DefOf(passed->sym);
        if (!IsParameterDef(setter))
            continue;
        if (setter->opcode == 0x50d) {
            unsigned known;
            Tuple *source;
            tagSYM *address;
            if (HasKnownConst(setter->dst, known) ||
                ((source = setter->src)->kind == 2 && (address = source->sym) != 0 && address->base->symbol &&
                 !address->base->next && address->symbol->kind == 1 && WpaSymIsGlobal(address) &&
                 address->type.BaseType() != 6 && address->type.BaseType() != 7)) {
                ++count;
                SbvSetBit(constants, position);
            }
        }
        if (++position == 0xfe)
            break;
    }

    tagCONSTPARAMINFO *list = (tagCONSTPARAMINFO *)getmem(0x12, (count + 1) * sizeof(tagCONSTPARAMINFO));
    entry->constParams = list;
    if (count) {
        Tuple *none = 0;                                // keeps the zero apart from place when copyprop is forced off
        unsigned char place = 0;
        unsigned char next = 0;
        for (Tuple *listed = call->src->next; listed; listed = listed->next) {
            if (!IsVariable(listed) || DefOf(listed->sym) == none)
                continue;
            Tuple *origin = DefOf(listed->sym);
            if (!IsParameterDef(origin))
                continue;
            if (SbvTestBit(constants, place)) {
                unsigned constant;
                if (HasKnownConst(DefOf(listed->sym)->dst, constant)) {
                    list[next].param = place + 1;
                    list[next].value = ConstOf(constant);
                } else {
                    list[next].param = place + 1;
                    list[next].value.kind = 5;
                    list[next].value.symbol = origin->src->sym->symbol;
                }
                if (++next == count)
                    break;
            }
            if (++place == 0xfe)
                break;
        }
    }
    SbvFree(constants);
}
