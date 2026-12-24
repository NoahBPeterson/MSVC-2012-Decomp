// build: ltcg /Ob1
// Whole-program alias analysis: the value ranges of the parameters a tuple compares or passes (wpabu.obj).
#include "accessors.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
struct SwitchCase;
class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    char field_14[0x10];
    tagSYM *sym;                    // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    unsigned char setCondition;     // 0x3c: the condition a tuple of kind 0x10 tests
    SwitchCase *cases;              // 0x40
    static tagSYMBOL *GetCallFeSym(Tuple *);
    static Tuple *FindDef(Tuple *, Tuple *, Tuple **);
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
};

enum tagMEMPOOL { POOL_WPA = 0x12 };
struct tagWPARANGEPARAMINFO;
struct tagWPARANGEDESC;
struct tagCALLGRAPHNODE {
    char field_0[0x34];
    tagWPARANGEPARAMINFO *ranges;   // 0x34
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char kind;             // 0x34
    char field_35[6];
    unsigned attributes;            // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;        // 0x58
    char field_5c[0x4e];
    tagSYMBOL *original;            // 0xaa
    unsigned flags_ae;              // 0xae
};
#pragma pack(pop)
struct tagSYM {
    unsigned type;                  // 0x00
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *root;                   // 0x0c
    tagSYM *next;                   // 0x10
    int field_14;
    Tuple *def;                     // 0x18
    char field_1c[0x28];
    unsigned char flags;            // 0x44
};
// A case of a switch: the range of values that goes to one label.
struct SwitchCase {
    int field_0;
    SwitchCase *next;               // 0x04
    int field_8;
    int field_c;
    long low;                       // 0x10
    long high;                      // 0x14
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern const unsigned char TupCCReverse[];
extern TupleType g_103f9848;        // a 4-byte integer

unsigned char WpaGetFormalParamPos(tagFUNC *, tagSYM *);
void WpaBUCopyRanges(unsigned char, tagWPARANGEPARAMINFO *, tagWPARANGEDESC *);
tagWPARANGEDESC *WpaGetRangeParameterInfo(tagWPARANGEPARAMINFO *, int);
int WpaRangeCanSkipConvert(Tuple *);
void NoteRange(int, tagWPARANGEPARAMINFO *, Tuple *, Tuple *, unsigned char);
void NoteSwitchRange(int, tagWPARANGEPARAMINFO *, long, long);

// The callees' bodies: their callers rely on the registers they leave alone and the arguments they do not read.
__declspec(noinline) int WpaEntryMightBeTrackable(tagSYMBOL *sym)
{
    if (!sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    return !(sym->flags & 0x2400);
}
__declspec(noinline) int MscCanReorderParams(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 && (sym->flags_ae & 0x400))
        sym = sym->original;
    return !(sym->flags & 0x2440);
}
__declspec(noinline) tagWPARANGEPARAMINFO *WpaEntryRangeParamInfo(tagSYMBOL *sym)
{
    return sym->entry ? sym->entry->ranges : 0;
}
__declspec(noinline) void WpaSetRange(int param, tagWPARANGEPARAMINFO *info, Tuple *leaf, Tuple *value,
                                      unsigned char condition, tagMEMPOOL)
{
    NoteRange(param, info, leaf, value, condition);
}
__declspec(noinline) void WpaSetSwitchRange(int param, tagWPARANGEPARAMINFO *info, Tuple *, long low, long high,
                                            tagMEMPOOL)
{
    NoteSwitchRange(param, info, low, high);
}

CHECKED_READ(def)
CHECKED_READ(next)

static __forceinline int IsRegOrSym(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsConst(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline bool HasDef(Tuple *t)
{
    return IsRegOrSym(t) && Read_def(t->sym);
}
static __forceinline bool IsTemp(Tuple *t)
{
    return IsRegOrSym(t) && t->sym->kind == 3 && !Read_def(t->sym);
}
static __forceinline Tuple *DefOf(Tuple *t, Tuple *leaf, Tuple **dst)
{
    if (HasDef(leaf))
        return Read_def(leaf->sym);
    return Tuple::FindDef(t, leaf, dst);
}
// A copy or a conversion that keeps the range. The four opcodes are tested in another order at each of the three
// places: the profile put the frequent one first, here the order is written down.
template<int A, int B, int C, int D> static __forceinline bool IsCopy(Tuple *t)
{
    return (t->opcode == A || t->opcode == B || t->opcode == C || t->opcode == D)
        && (t->opcode != 0x514 || WpaRangeCanSkipConvert(t));
}
// Goes from a leaf back to the value it is a copy of; t is the tuple that uses the leaf.
template<int A, int B, int C, int D> static __forceinline void SkipCopies(Tuple *&t, Tuple *&leaf, Tuple **dst)
{
    while (HasDef(leaf) || IsTemp(leaf)) {
        t = DefOf(t, leaf, dst);
        if (!t || !IsCopy<A, B, C, D>(t))
            break;
        leaf = t->src;
    }
}
static __forceinline bool IsParam(tagSYM *sym)
{
    return sym->root->symbol && sym->kind == 5 && !sym->root->next && !(sym->flags & 8);
}
static __forceinline unsigned char ConditionOf(Tuple *t)
{
    if (t->kind == 0x10)
        return t->setCondition;
    return t->condition & 0x1f;
}

// @ 0x100cff20 forced 0,1,2,3,4,104,26,27,28,29,30,31,37,52,53,60,61,62,32,33,34,35,36,40,41,42,44,45,49,51,54,55,56,57,58,59,63,65,66,67,68,72,73,74,76,77,78,79,80,81,82,83,38,39~,69,70,84,85,86,87,88,89,90,91,92,93,94,96,97,98,99,101,103,46,47,48,64,50~,43,71~,75,100,5,6,10,12,13,14,15,16,17,18,19,20,21,22,24,25,102,95,23/7,8,9,11; copyprop L45#3 off; spill t1272; reg _def$1 esi; reg s1386 ecx; reg t1264 eax; reg _sym$1 esi; reg s1385 ecx; reg t1269 edx; slot _index$1 -8; slot _t$1 -12; slot _func$1 -16; slot _condition -24; slot _value$1 -20; frame align pad; prio _from$1 first; reg _from$1 edi
void WpaBUProcessRanges(tagFUNC *func, Tuple *t, tagWPARANGEPARAMINFO *info)
{
    switch (t->opcode) {
    case 0x53d:
    case 0x552: {
        Tuple *leaf = t->src;
        Tuple *value;
        bool swapped = false;
        if (IsConst(leaf)) {
            value = leaf;
            leaf = Read_next(leaf);
            swapped = true;
        } else if (IsConst(leaf->next)) {
            _ReadWriteBarrier();                    // the original reads leaf->next again
            value = leaf->next;
        } else {
            return;
        }
        Tuple *from = t;
        Tuple *other;
        SkipCopies<0x514, 0x510, 0x517, 0x50d>(from, leaf, &other);
        if (leaf->kind != 2 && leaf->kind != 1)
            return;
        if (!IsParam(leaf->sym) || (leaf->sym->root->symbol->flags & 0x2000))
            return;
        Tuple *use = Tuple::FindUse(t, &other);
        if (!use || (use->kind != 0x10 && use->kind != 0x11))
            return;
        unsigned char condition = ConditionOf(use);
        if (condition == 1 || condition == 2)
            swapped = false;
        if (swapped)
            condition = TupCCReverse[condition];
        WpaSetRange(WpaGetFormalParamPos(func, leaf->sym), info, leaf, value, condition, POOL_WPA);
        return;
    }
    case 0x545: {
        int index = 0;
        Tuple *first = t->src;
        tagSYMBOL *callee = Tuple::GetCallFeSym(t);
        if (!callee || !Ltcg.value || !WpaEntryMightBeTrackable(callee) || !MscCanReorderParams(callee))
            return;
        tagWPARANGEPARAMINFO *ranges = WpaEntryRangeParamInfo(callee);
        if (!ranges)
            return;
        for (Tuple *arg = first; arg; arg = arg->next) {
            Tuple *use = t;
            Tuple *leaf = arg;
            if (arg != first)
                index++;
            SkipCopies<0x50d, 0x514, 0x510, 0x517>(use, leaf, 0);
            if (leaf->kind == 2 || leaf->kind == 1) {
                tagSYM *sym = leaf->sym;
                if (IsParam(sym)) {
                    if (sym->type != leaf->type.bits)
                        return;
                    WpaBUCopyRanges(WpaGetFormalParamPos(func, sym), info, WpaGetRangeParameterInfo(ranges, index));
                }
            }
        }
        return;
    }
    case 0x550: {
        Tuple *leafTuple;
        Tuple *def = Tuple::FindDef(t, t->src, &leafTuple);
        if (!def || !IsCopy<0x510, 0x514, 0x50d, 0x517>(def))
            return;
        Tuple *leaf = def->src;
        if (!leaf || (leaf->kind != 1 && leaf->kind != 2))
            return;
        if (!IsParam(leaf->sym))
            return;
        for (SwitchCase *c = t->cases; c; c = c->next) {
            if (c->low == c->high) {
                Tuple *value = Tuple::MakeIntConst(g_103f9848, c->low);
                WpaSetRange(WpaGetFormalParamPos(func, leaf->sym), info, leaf, value, 1, POOL_WPA);
            } else
                WpaSetSwitchRange(WpaGetFormalParamPos(func, leaf->sym), info, leaf, c->low, c->high, POOL_WPA);
        }
        return;
    }
    }
}
