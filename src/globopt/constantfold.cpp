// build: ltcg /O2
// Constant folding of one instruction of the global optimiser (globopt.obj). OptConstFold (src/optimize/constfold.cpp) is its
// sister in the local optimiser.
#include "accessors.h"

// Where the original loads a field again that one plain access would load once, it is read through a checked pointer.
CHECKED_READ(kind)
CHECKED_READ(dst)
CHECKED_READ(label)
CHECKED_READ(sym)

class Tuple;
struct tagSYM;
struct tagFUNC;
struct tagBLOCK;

enum TyBaseType { TY_POINTER = 6 };
enum TyFEAlign { ALIGN_NONE = 0 };

class TupleType {
public:
    unsigned bits;                                  // 0..11: the size, 12..16: the base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    friend Tuple *__fastcall GoptConstantFold(Tuple *t, tagBLOCK *block, tagFUNC *func);
};

typedef void (__fastcall *InsertFunction)(Tuple *where, Tuple *t);

// The members of a tuple that this function uses; src/include/tuple.h has the whole class.
#pragma pack(push, 4)
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                                    // +4
    unsigned opcode;                                // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf: the low five bits are a condition or an address mode
    TupleType type;                                 // +0x10: of a switch case, the first value
    int caseHigh;                                   // +0x14: of a switch case, the last value
    union { Tuple *prev; Tuple *caseLabel; };       // +0x18
    unsigned operandFlags;                          // +0x1c
    unsigned line;                                  // +0x20
    tagSYM *sym;                                    // +0x24
    union {
        struct { int valueLow, valueHigh; };
        __int64 value;                              // +0x28: of a constant
        tagBLOCK *block;                            // +0x28: of a label or a block's marker
    };
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34
    int field_38;
    union {
        unsigned char moveCondition;                // +0x3c: of a conditional move
        Tuple *defaultLabel;                        // +0x3c: of a switch
    };
    Tuple *cases;                                   // +0x40: of a switch
    int field_44;
    unsigned short intrinNum;                       // +0x48

    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *leaf);
    static void __fastcall SwapSrcs(Tuple *t);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **operand);
    static Tuple *__fastcall FindPrev(Tuple *t, unsigned char kind);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall RemoveFromCondSetterList(Tuple *user, Tuple *setter);
    static void __fastcall RemoveSwitch(Tuple *t);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flags);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, InsertFunction insert,
                                       Tuple *where);
    static Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char condition, Tuple *label, Tuple *a, Tuple *b,
                                        InsertFunction insert, Tuple *where);
};

#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYM {
    char pad_0[0xa];
    unsigned char field_a;                          // +0xa: flags
    char pad_b[1];
    tagSYM *root;                                   // +0xc
    tagSYM *nextEquiv;                              // +0x10
    char pad_14[4];
    Tuple *def;                                     // +0x18: its one definition
    char pad_1c[8];
    int size;                                       // +0x24
    int offset;                                     // +0x28
    char pad_2c[0xb];
    Tuple *label;                                   // +0x37: of a label symbol
};
#pragma pack(pop)

struct tagBLOCK {
    tagBLOCK *next;
};

unsigned long __fastcall MapOpcode(unsigned long opcode);
void __fastcall GoptRemove(Tuple *t);
void __fastcall GoptUnlinkAndFreeArgs(Tuple *t);
void __fastcall GoptDeleteFlowArc(tagBLOCK *source, tagBLOCK *destination, tagFUNC *func, int flag);
Tuple *__fastcall OptApplyIntArith(Tuple *t, TupleType type, Tuple *a, Tuple *b);
Tuple *__fastcall OptApplyFloatArith(Tuple *t, TupleType type, Tuple *a, Tuple *b);
unsigned char __fastcall GoptCompareSpecialCase(Tuple *t, __int64 *sa, __int64 *sb, unsigned __int64 *ua, unsigned __int64 *ub,
                                                unsigned char *isUnsigned);
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int isUnsigned, unsigned size, unsigned char condition);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long n, long offset);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
Tuple *__fastcall GoptConvertConstant(TupleType type, Tuple *t);
Tuple *__fastcall GoptFoldRotate(Tuple *t);
Tuple *__fastcall GoptFoldByteSwap(Tuple *t);
Tuple *__fastcall GoptFoldConstantStrlen(Tuple *t);
Tuple *__fastcall GoptFoldConstantWcslen(Tuple *t);
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int taken);
void __fastcall GCSetPtrRefTuple(Tuple *t);
Tuple *__fastcall GoptRemoveRedundantCmp(Tuple *t, Tuple *user, Tuple *operand, tagBLOCK *block, tagFUNC *func, int holds);

// The thread's state, as far as this function reads it.
struct ThreadState {
    char field_0[0xde40];
    Tuple *next;                                    // +0xde40: the instruction after the one being optimised
    char field_de44[0xde5c - 0xde44];
    unsigned char foldBranches;                     // +0xde5c
    char field_de5d[0x1073c - 0xde5d];
    int hasProfile;                                 // +0x1073c
};
__declspec(thread) ThreadState tls_0;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// The kind in a register of its own: the original loads the byte and compares the register, where a plain `t->kind == 7` compares
// memory. The barrier keeps the load apart; that t is not 0 is plain here and only keeps c2 from folding the two.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    _ReadWriteBarrier();
    return kind;
}

// Whether t's kind is one of `kinds` (a bit for each). The mask in a local, returned by value, keeps the full-width `and` of the
// original (docs/codegen.md).
static __forceinline int KindIn(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int BaseTypeIn(Tuple *t, int types)
{
    int mask = (1 << (t->type.bits >> 12 & 0x1f)) & types;
    if (!mask)
        return 0;
    return mask;
}

// Makes t the definition of the symbol it sets, when that is a symbol with one definition.
static __forceinline void SetDefinition(Tuple *t)
{
    if (KindIn(t->dst, 6) && Read_sym(t->dst)->def) {
        tagSYM *sym = Read_dst(t)->sym;
        if (sym->root->nextEquiv)
            SymSetSyDef(sym, t);
        else
            sym->def = t;
    }
}

// The end of every fold: the operand goes, the instruction becomes an assignment and its constant is converted.
static __forceinline Tuple *FinishFold(Tuple *t, Tuple *operand)
{
    if (operand)
        Tuple::RemoveSrc(t, operand);
    t->opcode = MapOpcode(0x510);
    Tuple *dst = t->dst;
    if (KindIn(dst, 6) && dst->sym->def)
        GCSetPtrRefTuple(t);
    t->src->type = t->type;
    if (t->src->kind == 7)
        GoptConvertConstant(t->src->type, t->src);
    return t;
}

static __forceinline bool IsZero(Tuple *constant)
{
    return constant->value == 0;
}

// A compare of two constants: the conditional move or the branch that reads it is decided.
static __forceinline Tuple *FoldCompare(Tuple *t, tagBLOCK *block, tagFUNC *func, __int64 x, __int64 y, unsigned char isUnsigned)
{
    Tuple *operand;
    Tuple *use = Tuple::FindUse(t, &operand);
    if (use->kind == 0x10) {
        unsigned char condition = use->moveCondition;
        unsigned char taken = (unsigned char)GoptIntCmpEval(x, y, isUnsigned, (unsigned short)t->type.bits & 0xfff, condition);
        Tuple *chosen = taken ? use->src->next : use->src->next->next;
        Tuple *move = Tuple::MakeUnary(0x510, use->type, use->dst, chosen, Tuple::InsertAfter, use);
        SetDefinition(move);
        GoptRemove(t);
        GoptRemove(use);
        tls_0.next = move->next;
        return move;
    }
    if (!tls_0.foldBranches)
        return t;
    unsigned char condition = use->condition & 0x1f;
    unsigned char taken = (unsigned char)GoptIntCmpEval(x, y, isUnsigned, (unsigned short)t->type.bits & 0xfff, condition);
    if (tls_0.hasProfile)
        PogoTupCondToUncondBranch(use, taken);
    Tuple::RemoveFromCondSetterList(use, t);
    GoptRemove(t);
    tagBLOCK *dead;
    if (taken) {
        dead = block->next;
        use->opcode = MapOpcode(0x547);
        Tuple::RemoveSrc(use, operand);
        use->condition &= 0xe0;
    } else {
        dead = use->src->sym->label->block;
        if (!dead)
            dead = Tuple::FindPrev(Read_label(Read_sym(use->src)), 0x19)->block;
        if (tls_0.next == use)
            tls_0.next = use->next;
        GoptRemove(use);
    }
    GoptDeleteFlowArc(block, dead, func, 0);
    return 0;
}

// A switch on a constant: only the arc to the case that holds it stays.
static __forceinline Tuple *FoldSwitch(Tuple *t, tagBLOCK *block, tagFUNC *func, __int64 x, unsigned char isUnsigned)
{
    Tuple *chosen = 0;
    for (Tuple *c = t->cases; c; c = c->next) {
        unsigned size = (unsigned short)t->type.bits & 0xfff;
        if (GoptIntCmpEval((int)c->type.bits, x, isUnsigned, size, 5) && GoptIntCmpEval(x, c->caseHigh, isUnsigned, size, 5))
            chosen = c;
        else
            GoptDeleteFlowArc(block, c->caseLabel->block, func, 0);
    }
    Tuple *target;
    if (chosen) {
        target = chosen->caseLabel;
        GoptDeleteFlowArc(block, t->defaultLabel->block, func, 0);
    } else {
        target = t->defaultLabel;
    }
    Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertAfter, t);
    Tuple::RemoveSwitch(t);
    return 0;
}

// A bit test of two constants.
static __forceinline Tuple *FoldBitTest(Tuple *t, tagBLOCK *block, tagFUNC *func, __int64 x, __int64 y)
{
    Tuple *operand;
    Tuple *use = Tuple::FindUse(t, &operand);
    bool holds;
    if ((1 << ((int)y & 0x3f)) & x)
        holds = (use->condition & 0x1f) == 3;
    else
        holds = (use->condition & 0x1f) == 6;
    GoptRemoveRedundantCmp(t, use, operand, block, func, holds);
    return 0;
}

static __forceinline int SharesStorage(tagSYM *a, tagSYM *b)
{
    return a == b || (a->root == b->root && a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// The next two functions are called, not inlined. Their bodies stand here because the link learns from them that they keep
// no pointer to a local of the caller, so that the local's stack slot is free again afterwards.
__declspec(noinline) Tuple *Tuple::FindUse(Tuple *t, Tuple **operand)
{
    tagSYM *sym = t->dst->sym;
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1) {
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
                if (((1 << leaf->kind) & 6) && SharesStorage(leaf->sym, sym)) {
                    if (operand)
                        *operand = leaf;
                    return t;
                }
        } else if (((1 << t->kind) & 6) && SharesStorage(t->sym, sym)) {
            if (operand)
                *operand = t;
            return 0;
        }
    }
    return 0;
}

// A stand-in for the real body (comparespecial.cpp): it only stores through its pointers, as the real one does.
__declspec(noinline) unsigned char GoptCompareSpecialCase(Tuple *t, __int64 *sa, __int64 *, unsigned __int64 *ua,
                                                          unsigned __int64 *ub, unsigned char *isUnsigned)
{
    if (Tuple::CmpLeafs(t->src, t->src->next))
        return 0;
    *sa = 1;
    *ua = t->src->value;
    *ub = t->src->next->value;
    *isUnsigned = t->flags & 1;
    return 1;
}

// Folds t if its operands are constants. Returns the instruction to go on with, 0 if t is gone.
// @ 0x10061140 forced 0,1,2,3,4,5,6,7,8,138,9,10,11,12,13,14,15,16,17,18,19,20,21,120,22,23,73,67,68,69,70,71,72,24,25,26,27,28,29,30,32,33,34,35,66,147,148,149,150,151,152,154,155,156,157,159,36,37,38,31,39,40,41,42,43,59,44,45,46,121,122,123,146,85,74,75,76,108,109,110,111,112,86,87,88,89,91,92,57,58,60,47,119,48,49,50,51,52,53,54,94,95,96,97,136,137~,113,77,78,79,80,81,82,83,98,99,100,101,90,64,65,61,62,63,115,116,117,55,56,114,102,103,104,105,106,107,93,153,133,134,84,118,158/124,125,126,127,128,129,130,131,144,135,139,140,141,142,143,132,145,160,161,162,163,164,165,166,167,168; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; counts entry=220886000 fill L3#1=219959000/927000 L6#1=291452000/118860000 L9#1=190353000/194897000 L10#1=56000/194841000 L10#2=1311000/193530000 L10#3=192350000/1180000 L19#1=707001/193009999 L21#1=193006139/3860 L30#1=191695164/1310975 L98#1=156167863/32721344 L120#1=152026946/4140917 L136#1=96841054/55185892 L141#1=93992110/2848944 L162#1=137905425/50416694 L163#1=24468366/163227769 L165#1=10953716/13514650 L165#2=1314966/12199684 L168#1=10953716/1314966 L6#2=93798000/25062000 L91#2=229995/4330913 L91#3=217996/4112917 L137#1=55184788/1104 L99#1=32691345/29999 L105#1=32289351/431993 L119#1=7281857/25007509 L162#2=625984/49790710 L121#1=3297934/842983 L126#1=238995/3901922 L128#1=3689926/211996 L133#1=3461931/227995 L22#1=473572/237289 L24#1=710861/0 L51#1=107998/4000 L11#1=1180000/0 L11#2=0/0 L39#1=251995/676987 L42#1=7/7 L42#2=7/0 L142#1=8000/2840944 L143#1=2816943/24001 L143#2=23999/2 L143#3=1/1 L108#1=9/431984 L108#2=349986/81998 L108#3=2/81996 L108#4=2/81992 L174#2=0/0 L60#1=0/0 L63#1=0/0 L75#1=1/1 L81#1=1/1 L55#1=0/0 L112#1=0/81992 L118#1=81992/32289351 L119#2=24971509/36000 L156#1=95000000/565984 L174#1=1/0 L84#1=1310975/0 v@1=1:220000,5:46000,6:170000,8:250000,10:200000,13:356000,33:69000 v@2=1:11559000,2:710000; prio _result$1#1 114; prio _c$1#1 117; prio _factor$2#1 121; prio _length$1#1 123; prio _sym$1#4 124; prio t1719#1 128; prio _use$1#1 129; prio _y$1#1 132; prio _y$2#1 133; prio _address$1#1 135; prio _x$1#1 136; prio _x$2#1 139; prio t1754#1 145; reg _isUnsigned$1#1 dl; reg t1722#1 ecx; reg t1721#1 edx; reg t1723#1 edx; reg t1724#1 ecx; reg _dead$1#1 edi; reg t1684#1 eax; csplit @9; cjoin @13 @7; cjoin @19 @6; csplit @20; csplit @24; cjoin @28 @20; cjoin @29 @9; cjoin @30 @7; corder @20 < @9 < @7 < @24 < @6 < @5; tailmerge L76,L82#1 on; lines docs/forced/10061140.txt
Tuple *__fastcall GoptConstantFold(Tuple *t, tagBLOCK *block, tagFUNC *func)
{
    Tuple *leaf = t->src;
    if (!leaf)
        return t;
    do {
        if (KindOf(leaf) == 7 && (leaf->condition & 0x1f) == 0x1e)
            return t;
        leaf = leaf->next;
    } while (leaf);
    if (t->opcode != 0x550 && t->kind != 0x12 && Tuple::QuerySideEffectHelper(t, 1)) {
        if (t->opcode == 0x577 && KindOf(t->src) == 7) {
            GoptRemove(t);
            return 0;
        }
        return t;
    }

    Tuple *folded = OptApplyIntArith(t, t->type, t->src, t->src->next);
    if (!folded)
        folded = OptApplyFloatArith(t, t->type, t->src, t->src->next);
    if (folded) {
        if (t->src->next)
            Tuple::RemoveSrc(t, t->src->next);
        if (folded != t->src)
            Tuple::ReplaceSrc(t, t->src, folded);
        t->opcode = MapOpcode(0x510);
        return t;
    }

    if (t->kind == 0x12) {
        Tuple *result;
        bool dropCall = false;
        switch (t->intrinNum) {
        case 0xac:
        case 0xad: {
            // Nothing is copied when the length is 0: the result is the destination's address.
            Tuple *address = t->src->sym->def->src;
            Tuple *length = t->src->next->next->sym->def->src;
            if (length->kind == 7 && IsZero(length)) {
                Tuple *dst = t->dst;
                result = 0;
                if (dst && dst->kind != 0xb) {
                    result = Tuple::MakeUnary(0x510, t->type, dst, address, Tuple::InsertAfter, t);
                    SetDefinition(result);
                }
                dropCall = true;
            }
            break;
        }
        case 0xa7:
            if (Read_kind(t->src->sym->def->src) == 3)
                return GoptFoldConstantStrlen(t);
            break;
        case 0x34f:
            if (Read_kind(t->src->sym->def->src) == 3)
                return GoptFoldConstantWcslen(t);
            break;
        case 0xd8: {
            Tuple *argument = t->src->sym->def->src;
            if (argument->kind == 7 && IsZero(argument)) {
                Tuple *dst = t->dst;
                result = 0;
                if (dst) {
                    result = Tuple::MakeUnary(0x510, t->type, dst, argument, Tuple::InsertAfter, t);
                    SetDefinition(result);
                }
                dropCall = true;
            }
            break;
        }
        case 0x347:
        case 0x348:
        case 0x349:
            result = GoptFoldByteSwap(t);
            dropCall = result != 0;
            break;
        case 0x9f: case 0xa0:
        case 0x32d: case 0x32e:
        case 0x5f5: case 0x5f6: case 0x5f7: case 0x5f8:
            result = GoptFoldRotate(t);
            dropCall = result != 0;
            break;
        }
        if (dropCall) {
            GoptUnlinkAndFreeArgs(t);
            GoptRemove(t);
            return result;
        }
    }

    if (!BaseTypeIn(t, 0x1e) && t->opcode != 0x53d && t->opcode != 0x514)
        return t;

    Tuple *a = t->src;
    Tuple *b = a->next;
    bool dropSecond = false;                            // the first operand alone is the result
    unsigned opcode = t->opcode;
    if (opcode == 0x52c) {
        if (a->kind == 7) {
            Tuple::SwapSrcs(t);
            a = t->src;
            b = a->next;
        }
        // The address of a symbol + a constant is the address of a part of the symbol.
        if (a->kind == 3) {
            tagSYM *sym = a->sym;
            if (!(sym->field_a & 0x40) && b->kind == 7
                && ((unsigned short)(b->type.bits & 0xfff) <= 4 || b->valueLow == b->value)) {
                TupleType type;
                type.Init(TY_POINTER, 0, ALIGN_NONE);
                long offset = b->valueLow;
                if (sym->offset + offset >= 0) {
                    a->sym = SymMakeEquiv(sym, type, 0, offset);
                    dropSecond = true;
                }
            }
        }
        if (!dropSecond)
            dropSecond = b->kind == 7 && IsZero(b);
    } else if (opcode == 0x52e) {
        if (a->kind == 7) {
            Tuple::SwapSrcs(t);
            a = t->src;
            b = a->next;
        }
        if (b->kind == 7) {
            __int64 factor = b->value;
            if (factor == 0) {
                Tuple::SwapSrcs(t);
                b = t->src->next;
                dropSecond = true;
            } else {
                dropSecond = factor == 1;
            }
        }
    } else if (opcode == 0x510) {
        if (!Tuple::CmpLeafs(t->dst, a)) {
            GoptRemove(t);
            return 0;
        }
    } else if (opcode == 0x52d) {
        if (Tuple::CmpLeafs(a, b)) {
            if (a->kind == 3 && b->kind == 3 && a->sym->root == b->sym->root) {
                TupleType type = t->type;
                Tuple::ReplaceSrc(t, a, Tuple::MakeIntConst(type, a->sym->offset - b->sym->offset));
                dropSecond = true;
            }
        } else {
            a = t->src;
            b = a->next;
            Tuple *zero = Tuple::MakeIntConst(a->type, 0);
            Tuple::ReplaceSrc(t, t->src, zero);
            dropSecond = true;
        }
    }
    if (dropSecond)
        return FinishFold(t, b);

    unsigned __int64 x, y;
    unsigned char isUnsigned;
    __int64 unused;
    if (t->opcode != 0x53d || !GoptCompareSpecialCase(t, &unused, 0, &x, &y, &isUnsigned)) {
        if (a->kind != 7)
            return t;
        if (b && b->kind != 7)
            return t;
        x = a->value;
        y = b ? b->value : 0;
        isUnsigned = (t->type.bits & 0x1f000) == 0x1000;
        switch (t->opcode) {
        case 0x53d:
            break;
        case 0x53e:
            if (!KindIn(t->dst, 6) || !t->dst->sym->def)
                return t;
            FoldBitTest(t, block, func, x, y);
            return 0;
        case 0x550:
            return FoldSwitch(t, block, func, x, isUnsigned);
        default:
            return t;
        }
    }
    return FoldCompare(t, block, func, x, y, isUnsigned);
}
