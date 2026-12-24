// build: ltcg /O2 /Oy-
// The destination of an instruction whose value has got a hash symbol (globopt.obj).
#include "accessors.h"

// Where the original loads a field again that one plain access would load once, it is read through a checked pointer.
CHECKED_READ(kind)
CHECKED_READ(line)
CHECKED_READ(field_dd8c)

struct tagSYM;
struct tagBV;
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

    __forceinline Tuple(unsigned char k) : kind(k) {}
    void set_isGcPtrRef(unsigned char value);
    static Tuple *UseLeaf(Tuple *t);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Free(Tuple *t);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void AppendSrcMemRefRegs(Tuple *t, Tuple *src);
    static void AppendSrcInstrMemRefRegs(Tuple *t);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **use);
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
    static unsigned char QuerySideEffectDst(Tuple *t);
};
#pragma pack(pop)

// The operand list of an expression: a chain of tuples.
struct SymDefList {
    char pad_0[0xc];
    Tuple *first;                                   // +0xc
};

// A node of a symbol's kill list.
struct SymKillNode {
    SymKillNode *next;                              // +0
    char pad_4[4];
    tagSYM *sym;                                    // +8
};

// One 64-bit chunk of a sparse bit vector.
#pragma pack(push, 4)
struct BvNode {
    unsigned base;                                  // +0
    unsigned __int64 bits;                          // +4
    BvNode *next;                                   // +0xc
};
#pragma pack(pop)

struct BvList {
    BvNode *head;                                   // +0
};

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
    SymDefList *field_1c;                           // +0x1c: the operands of the expression
    unsigned field_20;                              // +0x20: a type-like key
    int field_24;                                   // +0x24: size
    int field_28;                                   // +0x28: offset
    int field_2c;                                   // +0x2c
    char pad_30[0xa];                               // +0x30..0x39
    unsigned short field_3a;                        // +0x3a: flags
    SymKillNode *field_3c;                          // +0x3c
    char pad_40[8];
    BvList *field_48;                               // +0x48
    char pad_4c[4];
    unsigned field_50;                              // +0x50
};

// A set of memory locations is a tree: each node holds a list of leaves, and a leaf
// tagged 0xc holds the list of child nodes.
struct tagPAS;
struct PasLeaf {
    char pad_0[8];
    unsigned char field_8;                          // +8: tag, 0xc for a child list
    char pad_9[7];
    PasLeaf *field_10;                              // +0x10: next leaf of the list
    char pad_14[0x24];
    tagPAS *children;                               // +0x38
};

struct tagPAS {
    tagPAS *next;                                   // +0
    PasLeaf *leaves;                                // +4
};

// The two kinds of tuple that this function makes.
class SymTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    __forceinline SymTuple() : Tuple(2) {}
};
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    __forceinline OpTuple() : Tuple(0xc) {}
};
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }

// The compiler's state in the thread's block.
struct ThreadState {
    char pad_8[0x7ac - 8];
    Tuple *freeSymTuples;                           // 0x7ac
    char pad_7b0[0x7fc - 0x7b0];
    Tuple *freeOpTuples;                            // 0x7fc
    char pad_800[0xdcbc - 0x800];
    unsigned short line;                            // 0xdcbc: the line of the instructions being made
    char pad_dcbe[0xdd8c - 0xdcbe];
    tagBV *field_dd8c;                              // 0xdd8c
    char pad_dd90[4];
    tagBV *field_dd94;                              // 0xdd94
    char pad_dd98[0xdde0 - 0xdd98];
    unsigned char field_dde0;                       // 0xdde0
    char pad_dde1[0xde40 - 0xdde1];
    Tuple *field_de40;                              // 0xde40: the most recently created expression tuple
};
__declspec(thread) struct {
    char field_0[8];
    ThreadState state;
} tls_0;

extern const unsigned __int64 BIT_masks[];          // ?BIT_masks@@3QB_KB

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

extern "C" void *__cdecl memset(void *, int, unsigned);
char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall HshInsertKill(tagSYM *sym, tagSYM *kill);
void __fastcall HshAddToKillList(tagSYM *sym, tagSYM *kill);
tagPAS *__fastcall ItfGetPas(unsigned index);
tagSYM *__fastcall HshEnterAssign(Tuple *t, unsigned char flag);
void __fastcall GCSetPtrRefTuple(Tuple *t);
void __fastcall SymFree(tagSYM *sym);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall MapOpcode(unsigned long op);

// The bodies of two callees (FindUseSym: tuple/subq_100621d0.cpp), as the whole program's build sees them: the caller then knows which registers SbvTestBit
// leaves alone, and that FindUseSym does not keep the address of its last argument.
__declspec(noinline) unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit)
{
    BvNode *node = *(BvNode **)bv;
    while (node && node->base < (bit & ~63))
        node = node->next;
    if (!node || node->base != (bit & ~63))
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline int SharesStorage(tagSYM *s, tagSYM *sym)
{
    return s == sym || (s->field_c == sym->field_c && s->field_28 < sym->field_24 + sym->field_28 &&
                        sym->field_28 < s->field_24 + s->field_28);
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

// Tuple::line and field_22 share the 32-bit word at +0x20, which the code reads whole.
static __forceinline int &word20(Tuple *t)
{
    return *(int *)&t->line;
}

// `Place` only tells the copies of a small function apart: each has its own branch counts.
template<int Place>
static __forceinline void AddKill(tagSYM *operand, tagSYM *sym)
{
    SymKillNode *kill = operand->field_3c;
    while (kill) {
        if (kill->sym == sym)
            return;
        kill = kill->next;
    }
    HshInsertKill(operand, sym);
}

// Whether the kind of t is in the set, as the mask that is left of it.
static __forceinline unsigned KindIn(Tuple *t, unsigned kinds)
{
    unsigned mask = (1 << Read_kind(t)) & kinds;
    __assume(mask <= kinds);
    return mask;
}

// The leaf as an operand: a copy when it is one already.
template<int Place>
static __forceinline void MakeOperand(Tuple *&leaf)
{
    if (KindIn(leaf, 0xffe)) {
        Tuple *operand = leaf->operandFlags & 0x40 ? Tuple::Copy(leaf, MP_HEAP) : leaf;
        operand->operandFlags |= 0x40;
        leaf = operand;
    }
}

template<class T, unsigned Size> static __forceinline Tuple *Allocate(Tuple *&freeList)
{
    Tuple *fresh = freeList;
    if (fresh) {
        freeList = fresh->next;
        memset(fresh, 0, Size);
    } else {
        fresh = (Tuple *)getmem(0, Size);
    }
    __assume(fresh != 0);
    fresh->field_e |= 1;
    return ::new(fresh) T;
}

// Tuple::MakeSym with the opcode of a symbol leaf.
static __forceinline Tuple *MakeSymLeaf(TupleType type, tagSYM *sym)
{
    Tuple *symLeaf = Allocate<SymTuple, 0x2c>(tls_0.state.freeSymTuples);
    symLeaf->opcode = 0x4fc;
    symLeaf->type = type;
    symLeaf->sym = sym;
    return symLeaf;
}

static __forceinline unsigned short CurrentLine()
{
    return tls_0.state.line;
}

// Tuple::MakeUnary (0x100da230) for an assignment.
static __forceinline Tuple *MakeAssign(TupleType type, Tuple *dst, Tuple *src,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where)
{
    Tuple *assign = Allocate<OpTuple, 0x40>(tls_0.state.freeOpTuples);
    assign->flags |= 1;
    assign->opcode = MapOpcode(0x510);
    assign->type = type;
    MakeOperand<1>(dst);
    assign->dst = dst;
    MakeOperand<2>(src);
    assign->src = src;
    if (!(((unsigned short)dst->type.bits ^ (unsigned short)src->type.bits) & 0xfff) && !word20(dst))
        word20(dst) = word20(src);
    Tuple::AppendSrcInstrMemRefRegs(assign);
    if (insert)
        insert(where, assign);
    assign->line = Read_line(State());
    GCSetPtrRefTuple(assign);
    return assign;
}

// Tuple::ReplaceDst, inlined, for a leaf that stands in the list itself.
template<int Place>
static __forceinline void ReplaceDstLeaf(Tuple *t, Tuple *old, Tuple *leaf)
{
    Tuple *operand = Tuple::UseLeaf(leaf);
    operand->next = old->next;
    old->next = operand;
    Tuple::UnlinkDst(t, old);
    if (KindIn(operand, 0x60) && !(operand->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, operand);
    GCSetPtrRefTuple(t);
    Tuple::Free(old);
}

// The new symbol stands for a region constant too, unless it is known not to.
static __forceinline void MarkRegionConstant(tagSYM *sym)
{
    if (tls_0.state.field_dde0)
        sym->field_3a |= 2;
    SbvSetBit(tls_0.state.field_dd94, sym->field_20);
}

static __forceinline unsigned char TestBit(BvList *bv, unsigned bit)
{
    unsigned base = bit & ~63u;
    for (BvNode *node = bv->head; node; node = node->next)
        if (node->base >= base) {
            if (node->base != base)
                return 0;
            return (node->bits & BIT_masks[bit & 63]) != 0;
        }
    return 0;
}

// The opcodes of the assertions that a comparison is true.
static __forceinline bool IsAssertion(unsigned long opcode)
{
    switch (opcode) {
    case 0x53f: case 0x540: case 0x541: case 0x542: case 0x543: case 0x544:
        return true;
    default:
        return false;
    }
}

template<int Place>
static __forceinline bool IsPlainVariable(Tuple *t)
{
    return ((1u << t->kind) & 6) && t->sym->field_8 == 3 && !t->sym->field_18;
}

// HshUpdateKillLists (0x100cec40), in line: sym goes into the kill list of each operand of its expression.
static __forceinline void UpdateKillLists(tagSYM *sym)
{
    for (Tuple *leaf = sym->field_1c->first; leaf; leaf = leaf->next) {
        if (KindIn(leaf, 6)) {
            AddKill<1>(leaf->sym, sym);
        } else if (KindIn(leaf, 0x60)) {
            AddKill<2>(leaf->sym, sym);
        } else if (leaf->kind == 0xb) {
            tagPAS *pas = ItfGetPas(leaf->field_24);
            tagPAS *parent = 0;
            while (pas) {
                PasLeaf *member = pas->leaves;
                if (member->field_8 == 0xc) {
                    parent = pas;
                    pas = member->children;
                    if (!pas) {
                        pas = parent->next;
                        continue;
                    }
                    member = pas->leaves;
                }
                do {
                    HshAddToKillList((tagSYM *)member, sym);
                    member = member->field_10;
                } while (member);
                pas = pas->next;
                if (!pas && parent) {
                    pas = parent->next;
                    parent = 0;
                }
            }
        }
    }
}

// The value that t computes is known as the hash symbol sym: t defines the symbol, and an assignment after it copies
// the symbol to the old destination.
// @ 0x100a6410 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,61,62,58,59,60,92,93,23,24,25,73,74,72,66,65,63,64,70,71,67,68,69,75,76,77,78,79,80,81,82,83,84,85,88,91,89,90,86,87~,102,103,104,105,94,95,96,99,100,109,101,106,107,110,108,97,98/111,112,113,114,115; frame align on; prio _temp$1#1 58; counts entry=37737000 fill L5#1=35686000/2051000 L9#1=35686000/0 L14#1=714/35685286 L14#2=8599828/27085458 L25#1=542/27084916 L25#2=542/27084374 L33#1=8600369/173 L37#1=6911419/1689101 L45#1=612039/7988503 L48#1=5458343/2530160 L71#1=172/8600370 L74#1=104004/8496366 L74#2=170/8496196 L74#4=81/81 L64#1=8074701/8000 L48#2=944059/1586101 L48#3=945060/641041 L48#4=13/641028 L37#2=1689068/33 L38#1=17/16 L33#2=86/87 L33#3=43/44 L33#4=22/22 L34#1=11/11 L63#1=1000/8599000 L63#2=517000/8082000 L68#1=4693000/3907000 L74#3=8495000/1000; reg _def$1#1 eax; lines docs/forced/100a6410.txt
void __fastcall GoptRehashDst(tagSYM *sym, Tuple *t, TupleType type, unsigned char flag)
{
    Tuple *dst = t->dst;

    UpdateKillLists(sym);
    if (dst->sym == sym)
        return;

    Tuple *value = MakeSymLeaf(type, sym);
    if (dst->sym->field_a & 0x40) {
        value->set_isGcPtrRef(1);
        sym->field_a |= 0x40;
    }

    if (KindIn(dst, 6) && dst->sym->field_18) {
        // A temporary with one use: the use reads the hash symbol instead.
        tagSYM *temp = (tagSYM *)dst->sym->field_c;
        Tuple *def = t->dst;
        Tuple *use;
        Tuple *user = Tuple::FindUseSym(t, def->sym, &use);
        ReplaceDstLeaf<1>(t, dst, value);
        type = use->type;
        Tuple *leaf = Tuple::ReplaceAndUnlinkSrc(user, use, value);
        Tuple::Free(use);
        Tuple::ChangeLeafType(leaf, type);
        if (!temp->field_3c && !temp->field_48)
            SymFree(temp);
        return;
    }

    tagSYM *valueSym = value->sym;
    unsigned flags;
    if ((dst->sym->field_3a & 2) && !((flags = valueSym->field_3a) & 2) && Read_field_dd8c(State()) &&
        !SbvTestBit(State()->field_dd8c, valueSym->field_20)) {
        if (tls_0.state.field_dde0)
            valueSym->field_3a = (unsigned short)(flags | 2);
        SbvSetBit(tls_0.state.field_dd94, valueSym->field_20);
    } else if (tls_0.state.field_dd94 && LoptIsRegionConstant(dst)) {
        if (!SbvTestBit(tls_0.state.field_dd8c, valueSym->field_20))
            MarkRegionConstant(valueSym);
    }

    // An assignment that follows takes the value too, and the copy goes behind it.
    Tuple *from = value;
    Tuple *where = t;
    if (flag) {
        Tuple *next = t->next;
        if (next->opcode == 0x510 && KindIn(next->dst, 6) && !Tuple::CmpLeafs(dst, next->src) &&
            !Tuple::QuerySideEffectDst(next->dst)) {
            Tuple::ReplaceSrc(next, next->src, value);
            HshEnterAssign(next, 1);
            from = next->dst;
            where = next;
        }
    }

    Tuple *copy = MakeAssign(type, dst, from, Tuple::InsertAfter, where);
    ReplaceDstLeaf<2>(t, dst, value);
    HshEnterAssign(copy, 1);
    tls_0.state.field_de40 = t->next;

    Tuple *to = copy->dst;
    Tuple *read = copy->src;
    if (IsPlainVariable<1>(to) && IsPlainVariable<2>(read)) {
        if (((unsigned char *)to->sym->field_c)[0xb] & 4)
            ((unsigned char *)read->sym->field_c)[0xb] |= 4;
    }

    if (IsAssertion(t->opcode))
        ((unsigned char *)copy)[0x25] = 1;

    if ((1u << to->kind) & 6) {
        tagSYM *toSym = to->sym;
        if (toSym->field_1c && toSym->field_48 && TestBit(toSym->field_48, sym->field_20) &&
            Tuple::FindSrcSym(t, toSym))
            ((unsigned char *)copy)[0x25] = 0xe;
    }
}

