// build: ltcg /O2 /Oy-
// Rehashing the expression of one instruction into the value hash table (globopt.obj).
#include "accessors.h"

// Where the original loads a field again that one plain access would load once, it is read through a checked pointer.
CHECKED_READ(kind)
CHECKED_READ(next)

struct tagSYM;
struct tagBV;
struct tagHASHENTRY;
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;                                  // 0..11: the size, 12..16: the base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

// The members of a tuple that this function uses; src/include/tuple.h has the whole class.
#pragma pack(push, 4)
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    int field_14;
    Tuple *prev;                                    // +0x18
    unsigned operandFlags;                          // +0x1c
    unsigned short line;                            // +0x20
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };           // +0x24
    union {
        struct { int field_28, field_2c; };         // +0x28, +0x2c: of an instruction, the hash symbol of its value
        __int64 value;                              // +0x28: of a constant
    };
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34
    int field_38;
    int field_3c;                                   // +0x3c
    int field_40;
    int field_44;
    unsigned short intrinNum;                       // +0x48

    static void Free(Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *FindUse(Tuple *t, Tuple **use);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **use);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
    static unsigned char QuerySideEffectDst(Tuple *t);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char flags);
    static void ChangeSDSUtoSDMU(Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeHshSym(unsigned long opcode, TupleType type, Tuple *a, Tuple *b);
};
#pragma pack(pop)

// What this function reads of a symbol. Offsets are the ones the disassembly uses.
struct tagSYM {
    char pad_0[8];
    unsigned char field_8;                          // +8: kind
    char pad_9[1];
    unsigned char field_a;                          // +0xa: flags
    char pad_b[1];
    void *field_c;                                  // +0xc: the symbol's info
    tagSYM *field_10;                               // +0x10: the next part of the same variable
    char pad_14[4];
    void *field_18;                                 // +0x18
    tagHASHENTRY *field_1c;                         // +0x1c: the entry of the expression
    unsigned field_20;                              // +0x20: a type-like key
    int field_24;                                   // +0x24
    int field_28;                                   // +0x28
    int field_2c;                                   // +0x2c
    char pad_30[0xa];                               // +0x30..0x39
    unsigned short field_3a;                        // +0x3a: flags
    void *field_3c;                                 // +0x3c
    char pad_40[8];
    tagBV *field_48;                                // +0x48
    char pad_4c[4];
    unsigned field_50;                              // +0x50
};

class IndirMap {
public:
    void AddIndir(Tuple *t);
};

// The compiler's state in the thread's block.
struct ThreadState {
    char pad_8[0xde08 - 8];
    tagBV *field_de08;                              // 0xde08: the available expressions
    tagBV *field_de0c;                              // 0xde0c
    char pad_de10[0xde4c - 0xde10];
    unsigned field_de4c;                            // 0xde4c: the number of the walk
    char pad_de50[0xe2b4 - 0xde50];
    Tuple *sources[0x200];                          // 0xe2b4: the source operands of the key being made
    char pad_eab4[0x10];
    IndirMap *indirMap;                             // 0xeac4
};
__declspec(thread) struct {
    char field_0[8];
    ThreadState state;
} tls_0;

void __fastcall HshAddToKillList(tagSYM *sym, tagSYM *kill);
tagSYM *__fastcall HshEnterAssign(Tuple *t, unsigned char flag);
void __fastcall SymFree(tagSYM *sym);
void __fastcall GoptRehashDst(tagSYM *sym, Tuple *t, TupleType type, unsigned char flag);   // rehashdst.cpp

// Whether the kind of t is in the set, as the mask that is left of it.
static __forceinline unsigned KindIn(Tuple *t, unsigned kinds)
{
    unsigned mask = (1 << Read_kind(t)) & kinds;
    __assume(mask <= kinds);
    return mask;
}

struct tagHASHENTRY {
    char pad_0[0x10];
    tagSYM *sym;                                    // +0x10
};

struct tagINTR_INFO {
    unsigned __int64 flags;                         // 0x40: the result can be shared
    char pad_8[0x10];
};

extern TupleType g_103e7930;                        // the type of the integer constants made here
extern const tagINTR_INFO Intrin_attrs[];           // ?Intrin_attrs@@3QBUtagINTR_INFO@@B

void __cdecl HshMakeSrcList(unsigned count, ...);
tagSYM *__cdecl HshEnterSrcList(unsigned long opcode, TupleType type, unsigned count, ...);
tagHASHENTRY *__fastcall HshFindEntry(unsigned hash, unsigned long opcode, TupleType type);
tagHASHENTRY *__fastcall HshInsertEntry(unsigned hash, unsigned long opcode, TupleType type);
tagSYM *__fastcall HshEnterAssertion(unsigned long opcode, TupleType type, Tuple *a, Tuple *b);
tagSYM *__fastcall HshEnterLocal(unsigned long opcode, TupleType type);
tagSYM *__fastcall HshEnter(unsigned long opcode, TupleType type, Tuple *a, Tuple *b);
tagSYM *__fastcall HshEnterArgList(Tuple *t);
Tuple *__fastcall GoptConvertConstant(TupleType type, Tuple *t);
void __fastcall HshUpdateKillLists(tagSYM *sym);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall GoptKillExpr(tagSYM *sym, tagSYM *first);
int __fastcall MscWantToCSEIntrin(Tuple *t);
unsigned long __fastcall HshGetAssertionOpcode(unsigned char condition);

// The bodies of a few callees (from hash.cpp, buildtable.cpp and subq_100621d0.cpp), as the whole program's build sees them: the caller then knows which registers they leave
// alone, and that FindUse and FindUseSym do not keep the address of their last argument.
__declspec(noinline) Tuple *__fastcall HshOperand(Tuple *t)
{
    if (!t)
        return 0;
    if (t->kind <= 2) {
        if (t->operandFlags & 0x80)
            return 0;
    } else if (t->kind > 8)
        return 0;
    return t;
}
__declspec(noinline) unsigned __fastcall HshGetLeafVal(Tuple *t)
{
    if (!t)
        return 0;
    unsigned char kind = t->kind;
    if (kind <= 3)
        return t->sym->field_20;
    if (kind == 4)
        return t->sym->field_28;
    if (kind <= 6)
        return t->sym->field_20;
    if (kind == 7)
        return *(unsigned char *)&t->field_28;
    if (kind == 8)
        return (unsigned)t->sym;
    return (unsigned)t->sym;
}
struct FiberOption {
    int value;
};
extern FiberOption GenFiber;
__declspec(noinline) int __fastcall MscCanCSEIntrin(unsigned short intrinsic, Tuple *)
{
    switch (intrinsic) {
    case 0x140:
        return !GenFiber.value;
    case 0x17b:
        return 0;
    default:
        return 0;
    }
}
struct Options {
    char field_0[0x3c0];
    int vex;
};
extern const unsigned long Vex_Opcodes[];
extern Options *g_module;
__declspec(noinline) unsigned long __fastcall MapOpcode(unsigned long opcode)
{
    if (g_module->vex && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}
// A caller with any opcode, as the program has: with the one call below alone, the link would take the argument for a
// constant and drop it from the call.
void MapTupleOpcode(Tuple *t)
{
    t->opcode = MapOpcode(t->opcode);
}

static __forceinline int SharesStorage(tagSYM *s, tagSYM *sym)
{
    return s == sym || (s->field_c == sym->field_c && s->field_28 < sym->field_24 + sym->field_28 &&
                        sym->field_28 < s->field_24 + s->field_28);
}
__declspec(noinline) Tuple *Tuple::FindUse(Tuple *t, Tuple **use)
{
    tagSYM *sym = t->dst->sym;
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1) {
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
                if (((1 << leaf->kind) & 6) && SharesStorage(leaf->sym, sym)) {
                    if (use)
                        *use = leaf;
                    return t;
                }
        } else if (((1 << t->kind) & 6) && SharesStorage(t->sym, sym)) {
            if (use)
                *use = t;
            return 0;
        }
    }
    return 0;
}
__declspec(noinline) Tuple *Tuple::FindUseSym(Tuple *t, tagSYM *sym, Tuple **use)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1) {
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
                if (((1 << leaf->kind) & 6) && SharesStorage(leaf->sym, sym)) {
                    if (use)
                        *use = leaf;
                    return t;
                }
        } else if (((1 << t->kind) & 6) && SharesStorage(t->sym, sym)) {
            if (use)
                *use = t;
            return 0;
        }
    }
    return 0;
}

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// The opcodes of the assertions that a comparison is true.
template<int Place>
static __forceinline bool IsAssertion(unsigned long opcode)
{
    switch (opcode) {
    case 0x53f: case 0x540: case 0x541: case 0x542: case 0x543: case 0x544:
        return true;
    default:
        return false;
    }
}

// HshGetAssertionOpcode (0x10164f90), inlined.
static __forceinline unsigned long AssertionOpcode(unsigned char condition)
{
    switch (condition) {
    case 5: return 0x543;
    case 4: return 0x542;
    case 3: return 0x541;
    case 2: return 0x540;
    case 1: return 0x53f;
    case 6: return 0x544;
    default: __assume(0);
    }
}

// HshEnterLocal (0x100a4ae0), inlined.
static __forceinline tagSYM *EnterLocal(unsigned long opcode, TupleType type)
{
    unsigned sum = opcode + (type.bits & 0xfff);
    for (int i = 0; State()->sources[i]; ++i)
        sum += HshGetLeafVal(State()->sources[i]);
    unsigned slot = sum % 101;
    tagHASHENTRY *entry = HshFindEntry(slot, opcode, type);
    if (!entry)
        entry = HshInsertEntry(slot, opcode, type);
    entry->sym->field_1c = entry;
    return entry->sym;
}

// Whether t is a variable with one definition: a temporary of the compiler.
// `Place` only tells the copies of a small function apart: each has its own branch counts.
template<int Place>
static __forceinline bool IsTemporary(Tuple *t)
{
    return KindIn(t, 6) && t->sym->field_18;
}
// The type, read into a variable of its own.
static __forceinline TupleType TypeOf(Tuple *t)
{
    TupleType type = t->type;
    __assume(t != 0);
    return type;
}

// The condition of a branch or a conditional move.
static __forceinline unsigned char ConditionOf(Tuple *t)
{
    unsigned char condition = (unsigned char)t->field_3c;
    __assume(t != 0);
    return condition;
}

// HshOperand (0x100a5780), in line: the operand if it can be part of an expression in the table, else none.
template<int Place>
static __forceinline Tuple *HashOperand(Tuple *leaf)
{
    if (!leaf)
        return 0;
    switch (Read_kind(leaf)) {
    case 1:
    case 2:
        if (leaf->operandFlags & 0x80)
            break;
        return leaf;
    case 3: case 4: case 5: case 6: case 7: case 8:
        return leaf;
    case 9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10:
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
    case 0x19: case 0x1a:
        break;
    default:
        __assume(0);                                // the kinds are 1..0x1a
    }
    return 0;
}

// Looks the value of t up in the table of expressions (or enters it) and lets t define the symbol of that value.
// a: also when the result is a temporary; b: for GoptRehashDst; c: an assignment to a temporary is taken out;
// d: what the old destination made available is killed.
// @ 0x100a5840 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,20,21,22,23,24,37,38,39,25,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,26,27,28,29,77,31,32,33,34,35,36,60,63,18~,58,59,88,89,90,114,64,65,66,67,68,69,82,83,84,85,86,87,81,61,62,109,110,111,112,113,76,79,80,78,70,71,72,73,75,74,93,94,95,108,30,103,104,105,91,92,102,96,106,107,97,98,99,100,101,117,118,119,116,115/120,121,122,123; frame align on; prio _opcode$1#1 100; reg _first$1#1 edx; reg _compared$1#1 eax; counts entry=98979000 fill @3=470000 @4=98509000 L6#1=167460000/14352000 @1=98509000 @2=83303000 @63=9450000 @64=89529000 L21#1=85017000/5328000 @61=89529000 @62=816000 L61#1=83239999/4140000 L64#1=68246998/14993001 L90#1=68246998/0 L96#1=68156998/90000 L99#1=36575998/31581000 L143#2=26681464/2000 L147#1=35954998/619000 L172#1=28282997/8291001 L172#2=166/8290835 L172#3=8290669/166 L174#1=8290503/166 L179#1=166/8290337 L183#1=8290337/166 L187#1=8290338/165 L187#2=83/82 L187#3=41/41 L185#1=8290337/166 L100#1=759000/30822000 L106#1=30821384/616 L65#1=6110000/8883001 L11#1=72000/14280000 L13#1=14085000/267000 L25#1=33000/5295000 L27#1=4926000/402000 L49#1=43/2126915 L51#1=1019959/0 L123#1=758985/15 L147#2=302000/317000 L148#1=291000/26000 L41#1=429992/69998 L41#3=26000/403993 L41#4=8/403985 L41#5=8/403977 L41#2=69997/1 L77#1=14000/1 L80#1=1/14000 L80#2=1/13999 L91#1=0/0 vflags@1=2 v@1=2:87380000,4:700000,6:700000,8:500000,10:227000,11:9472000; reg s2036 esi; reg t1690 ecx; reg t1689 edx; reg s2029 eax; reg t1678 edx; reg t1648 eax; reg t1653 eax; lines docs/forced/100a5840.txt
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b,
                                        unsigned char c, unsigned char d)
{
    Tuple *use = 0;

    // The addresses of the memory operands are rehashed first.
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
        if (KindIn(leaf, 0x60)) {
            TupleType type = leaf->type;
            Tuple *offset = Tuple::MakeIntConst(g_103e7930, (unsigned)leaf->field_28);
            HshMakeSrcList(2, leaf->src, offset);
            tagSYM *sym = HshEnterLocal(0x4fe, type);
            if (!(offset->operandFlags & 0x40))
                Tuple::Free(offset);
            if (leaf->sym != sym) {
                leaf->sym = sym;
                HshAddToKillList(leaf->src->sym, sym);
                State()->indirMap->AddIndir(leaf);
            }
        }
    }
    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
        if (KindIn(leaf, 0x60)) {
            TupleType type = leaf->type;
            Tuple *offset = Tuple::MakeIntConst(g_103e7930, (unsigned)leaf->field_28);
            tagSYM *sym = HshEnter(0x4fe, type, leaf->src, offset);
            if (!(offset->operandFlags & 0x40))
                Tuple::Free(offset);
            if (leaf->sym != sym) {
                leaf->sym = sym;
                HshAddToKillList(leaf->src->sym, sym);
                State()->indirMap->AddIndir(leaf);
            }
        }
    }

    switch (t->kind) {
    case 0xc:
        break;

    case 0x12:
        if (((Intrin_attrs[t->intrinNum].flags & 0x40) || MscCanCSEIntrin(t->intrinNum, t)) &&
            MscWantToCSEIntrin(t) && t->dst && !Tuple::QuerySideEffectDst(t->dst)) {
            tagSYM *sym = HshEnterArgList(t);
            GoptRehashDst(sym, t, t->type, b);
        }
        // fall through
    case 0xd:
    case 0xe:
    case 0x15:
        if (t->dst && IsTemporary<1>(t->dst)) {
            Tuple::FindUse(t, &use);
            if (use->operandFlags & 0x80)
                Tuple::ChangeSDSUtoSDMU(t);
        }
        return;

    default:
        return;
    }

    unsigned long opcode = t->opcode;
    if (opcode == 0x50d)
        return;

    if (opcode == 0x510) {
        if (c && IsTemporary<2>(t->dst)) {
            // An assignment to a temporary with one use: the use reads the hash symbol of the value.
            tagSYM *temp = t->dst->sym;
            Tuple *user = Tuple::FindUse(t, &use);
            TupleType valueType = TypeOf(t);
            Tuple *operand = HshOperand(t->src);
            Tuple *value = Tuple::MakeHshSym(0x51a, valueType, operand, 0);
            tagSYM *valueSym = value->sym;
            Tuple::ReplaceDst(t, t->dst, value);
            TupleType useType = use->type;
            Tuple *leaf = Tuple::ReplaceSrc(user, use, value);
            Tuple::ChangeLeafType(leaf, useType);
            if (valueSym != leaf->sym)
                leaf->sym->field_1c = valueSym->field_1c;
            tagSYM *owner = (tagSYM *)temp->field_c;
            if (!owner->field_3c && !owner->field_48)
                SymFree(owner);
            HshEnterAssign(t, 1);
            HshUpdateKillLists(leaf->sym);
            return;
        }
        HshEnterAssign(t, 1);
        return;
    }

    if (opcode == 0x53e) {
        if (!t->field_2c)
            t->field_2c = (int)HshEnter(0x53e, t->type, t->src, t->src->next);
        return;
    }

    if (Tuple::QuerySideEffectHelper(t, 1))
        return;

    if (opcode == 0x53d) {
        if (t->field_2c) {
            // The comparison is shared already: the assertion of the branch or conditional move that reads it.
            Tuple *compared = t->dst;
            Tuple *leaf;
            Tuple *user = Tuple::FindUseSym(t, compared->sym, &leaf);
            unsigned char condition =
                Read_kind(user) == 0x10 ? (unsigned char)user->field_3c : (unsigned char)(user->condition & 0x1f);
            unsigned long assertion = AssertionOpcode(condition);
            TupleType type = t->type;
            Tuple *left = t->src;
            Tuple *right = left->next;
            tagSYM *sym;
            if (IsAssertion<1>(assertion)) {
                sym = HshEnterAssertion(assertion, type, left, right);
            } else {
                HshMakeSrcList(2, left, right);
                sym = HshEnterLocal(assertion, type);
            }
            t->field_2c = (int)sym;
            return;
        }

        use = Tuple::FindUse(t, &use);
        if (Tuple::QuerySideEffectHelper(use, 1))
            return;
        unsigned long branchOpcode = HshGetAssertionOpcode((unsigned char)use->field_3c);
        TupleType type = t->type;
        tagSYM *sym = HshEnter(branchOpcode, type, t->src, t->src->next);
        type = use->type;
        use->field_2c = (int)sym;
        unsigned long useOpcode = use->opcode;
        Tuple *left = HshOperand(t->src);
        Tuple *right = HshOperand(t->src->next);
        Tuple *whenTrue = HshOperand(use->src->next);
        Tuple *whenFalse = HshOperand(use->src->next->next);
        sym = HshEnterSrcList(useOpcode, type, 6, left, right, whenTrue, whenFalse,
                              Tuple::MakeIntConst(g_103e7930, ConditionOf(use)),
                              Tuple::MakeIntConst(g_103e7930, t->type.bits));
        GoptRehashDst(sym, use, type, b);
        return;
    }

    Tuple *dst = t->dst;
    if (IsTemporary<3>(dst) && !a)
        return;

    // x - constant is x + -constant.
    if (t->opcode == 0x52d && (dst->type.bits & 0x1f000) == 0x1000) {
        if (Read_kind(t->src->next) == 7) {
            Tuple *constant = Read_next(t->src);
            constant->value = -constant->value;
            GoptConvertConstant(t->type, t->src->next);
            unsigned long addOpcode = 0x52c;
            t->opcode = MapOpcode(addOpcode);
            opcode = addOpcode;
        }
    }

    TupleType type = dst->type;
    Tuple *first = HashOperand<1>(t->src);
    Tuple *second = first ? HashOperand<2>(first->next) : 0;

    tagSYM *sym;
    if (IsAssertion<2>(opcode)) {
        sym = HshEnterAssertion(opcode, type, first, second);
    } else {
        HshMakeSrcList(2, first, second);
        sym = EnterLocal(opcode, type);
    }

    tagSYM *oldDst = t->dst->sym;
    GoptRehashDst(sym, t, type, b);
    if (!d || t->dst->sym == oldDst || !oldDst->field_48)
        return;
    if (oldDst->field_50 == tls_0.state.field_de4c)
        return;

    // The symbol that t no longer defines, and what overlaps it, stop being available.
    SbvMinus(tls_0.state.field_de08, oldDst->field_48);
    if (tls_0.state.field_de0c)
        SbvOr(tls_0.state.field_de0c, oldDst->field_48);
    tagSYM *whole = (tagSYM *)oldDst->field_c;
    oldDst->field_50 = tls_0.state.field_de4c;
    if (!whole)
        return;
    for (tagSYM *part = whole; part; part = part->field_10) {
        if (part != oldDst && part->field_28 < oldDst->field_24 + oldDst->field_28 &&
            oldDst->field_28 < part->field_24 + part->field_28)
            GoptKillExpr(part, whole);
    }
}
