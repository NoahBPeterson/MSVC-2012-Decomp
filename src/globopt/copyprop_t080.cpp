// build: ltcg /O1 /Ob1
// Copy propagation into the instruction that follows the copy.
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(dst)
CHECKED_READ(next)
CHECKED_READ(prev)

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    int IsCompatibleWith(TupleType other) const;
};
class Tuple;
struct tagSYM {
    char pad_0[0xc];
    tagSYM *base;                // 0xc, the symbol itself unless it is part of another
    char pad_10[8];
    Tuple *def;                  // 0x18
    char pad_1c[0x20];
    void *field_3c;              // 0x3c
    char pad_40[8];
    void *field_48;              // 0x48
};
class Tuple {
public:
    char pad_0[4];
    Tuple *next;                 // 0x4
    unsigned opcode;             // 0x8
    unsigned char kind;          // 0xc
    unsigned char isInstr : 1;   // 0xd
    char pad_e[2];
    TupleType type;              // 0x10
    char pad_14[4];
    Tuple *prev;                 // 0x18
    unsigned char operandFlags;  // 0x1c
    char pad_1d[7];
    tagSYM *sym;                 // 0x24
    tagSYM *field_28;            // 0x28
    char pad_2c[4];
    Tuple *src;                  // 0x30
    Tuple *dst;                  // 0x34

    static Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **operand);
    static Tuple *__fastcall ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *src);
    static Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    static void Free(Tuple *t);
};
struct tagGOPTLIST;
struct GloboptTls {
    char pad_0[0xde44];
    tagGOPTLIST *copies;         // 0xde44
    char pad_1[0x123f4 - 0xde48];
    int wvm;                     // 0x123f4
};
__declspec(thread) GloboptTls tls_0;

tagGOPTLIST *__fastcall GoptListRemove(tagGOPTLIST *list, void *item);
void __fastcall SymFree(tagSYM *sym);
unsigned char __fastcall GoptWvmCanCopyProp(Tuple *use, Tuple *copy);
unsigned char __fastcall GoptWvmCanCopyPropValue(tagSYM *used, tagSYM *copied, Tuple *src);

// The callee is given with its body (its own unit is globopt/goptwvmcancopypropinto.cpp): the caller keeps the source
// in edx across the call because the compiler knows that the callee leaves edx alone.
static __forceinline bool IsRef(Tuple *t)
{
    int base = t->type.BaseType();
    return base == 6 || base == 7;
}
__declspec(noinline) unsigned char GoptWvmCanCopyPropInto(Tuple *t, Tuple *src)
{
    unsigned char kind = src->kind;
    if (kind == 6 && IsRef(src) && t->opcode != 0x525)
        return 0;
    if (src->kind == 2) {
        tagSYM *sym = src->sym;
        if (sym != sym->base && IsRef(src) && t->opcode != 0x525)
            return 0;
    }
    if (t->opcode == 0x510) {
        int base = t->dst->type.BaseType();
        if ((base == 6 || base == 7) && ((1u << kind) & 0x18) && t->src->kind != 6)
            return 0;
    }
    return 1;
}

// The state is asked for anew at each use, as an accessor would.
static __forceinline GloboptTls *State()
{
    GloboptTls *state = &tls_0;
    __assume(state != 0);
    return state;
}

// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md);
// the expression in place lets the compiler narrow the test.
static __forceinline int SymKindMask(unsigned kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *NextInstrBB(Tuple *t)
{
    // The next instruction of the block. Kind 0x19 ends the block: nothing behind it counts,
    // so the answer is 0 there as well as at the end of the list.
    for (Tuple *next = t->next; next; next = next->next) {
        if (next->isInstr)
            return next;
        if (next->kind == 0x19)
            break;
    }
    return 0;
}

// `x = y` whose x is used by the next instruction only: let that instruction read y and delete the copy.
// @ 0x100624b0 forced 0,1,21,22,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20~,23,24/25,26,27,28,29,30,31; speed off; frame align on; prio copy$1 6; reg s307 ecx; corder @1<@0; counts entry=10000000 fill L4#2=4626886/3390764 L8#1=4387261/239625 L11#1=4378486/8775 L13#1=4369729/8757 L17#1=8739/4360990 L17#2=4352268/8722 L19#1=8722/4352285 L19#2=4343580/8705 L21#1=4321996/21584 L24#1=4322039/0 L29#1=4272738/49301 L31#1=4322039/0 L36#1=8644/4313395 L36#2=8627/4304768 L21#2=43/21541 L24#2=0/0 L24#3=0/0 L24#4=0/0 L42#1=8017650/1982350 L43#1=9254/4617632 L44#1=0/4617632 L46#1=0/0
unsigned char __fastcall GoptLocalForwardCopyPropagation(Tuple *copy)
{
    Tuple *src = copy->src;
    Tuple *dst = copy->dst;
    if (!SymKindMask(Read_kind(copy->dst)) || !Read_sym(copy->dst)->def)
        return 0;
    Tuple *found;
    Tuple *use = Tuple::FindUseSym(copy, Read_sym(copy->dst), &found);
    if (use != NextInstrBB(copy))
        return 0;
    Tuple *operand = found;
    if (!copy->type.IsCompatibleWith(operand->type))
        return 0;
    if (use->opcode == 0x577)
        return 0;
    tagSYM *copied = dst->sym;
    tagSYM *used = operand->sym;
    if (Read_kind(operand) == 1 && used != operand->field_28)
        return 0;
    if (copied != used || used->base != used)
        return 0;
    if ((operand->operandFlags & 0x80) && Read_kind(src) != 1)
        return 0;
    if (State()->wvm && (!GoptWvmCanCopyProp(use, copy) || !GoptWvmCanCopyPropValue(used, copied, src) ||
                         !GoptWvmCanCopyPropInto(use, src)))
        return 0;
    TupleType type = operand->type;
    Tuple *result = Tuple::ReplaceAndUnlinkSrc(use, found, src);
    Tuple::Free(found);
    if (result->type.bits != type.bits)
        Tuple::ChangeLeafType(result, type);
    if (State()->copies)
        State()->copies = GoptListRemove(State()->copies, copy);
    Read_prev(copy)->next = Read_next(copy);
    Read_next(copy)->prev = Read_prev(copy);
    Tuple::Free(copy);
    if (!used->field_3c && !used->field_48)
        SymFree(used);
    return 1;
}
