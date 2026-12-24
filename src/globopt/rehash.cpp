// build: ltcg /O1 /Ob1
// Value numbering after copy propagation (globopt.obj): an expression whose operand turns out to be a copy of another
// value is entered in the value table once more with that value in its place.  Where the new expression has a symbol
// of its own, a copy from the old symbol to the new one is put behind the instruction, so that later instructions
// that compute the same value under the new name are found.
#include "accessors.h"

class Tuple;
struct tagSYM;
struct tagHASHENTRY;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // +4
    unsigned long opcode;                           // +8
    unsigned char kind;                             // +0xc: 1 a register, 2 a symbol
    unsigned char flags;                            // +0xd: bit 5: its value has been entered again
    unsigned char field_e[2];
    TupleType type;                                 // +0x10
    char field_14[0x10];
    union {
        tagSYM *sym;                                // +0x24: of an operand
        unsigned char sideEffects[4];               // of an instruction: [1] what it does to its operands
    };
    char field_28[8];
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34

    static int CmpLeafs(Tuple *a, Tuple *b);        // 0 when they are equal
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertAfter(Tuple *where, Tuple *t);
    static unsigned char IsOpcodeAssertion(unsigned long opcode);
};

// One value that reads a symbol: writing the symbol makes it stale.
struct KillNode {
    KillNode *next;
    KillNode *nextKiller;                           // +4
    tagSYM *sym;                                    // +8: the value's symbol
};

struct tagSYM {
    TupleType type;
    char field_4[0x14];
    Tuple *definition;                              // +0x18: of a temporary with one use
    tagHASHENTRY *entry;                            // +0x1c: of a value: the expression it stands for
    unsigned id;                                    // +0x20
    char field_24[0x17];
    unsigned char flags;                            // +0x3b: bit 0: not to be used
    KillNode *kills;                                // +0x3c: the values that read this symbol
};

struct tagHASHENTRY {
    tagHASHENTRY *next;
    unsigned long opcode;                           // +4
    TupleType type;                                 // +8
    Tuple *src;                                     // +0xc
    tagSYM *sym;                                    // +0x10
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;                          // +4
    tagSBV *next;                                   // +0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};

// The global optimiser's thread state, as far as it is read here.
struct GoptThreadState {
    char field_0[0xde08];
    tagBV *available;                               // +0xde08: the values that are available here
    char field_de0c[0xde40 - 0xde0c];
    Tuple *lastRehash;                              // +0xde40: the last copy that was put in
};
__declspec(thread) GoptThreadState tls_0;
extern const unsigned __int64 BIT_masks[];
static __forceinline GoptThreadState *State()
{
    GoptThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}

tagSYM *HshEnter(unsigned long opcode, TupleType type, Tuple *a, Tuple *b);
void HshUpdateKillLists(tagSYM *sym);
tagSYM *HshEnterAssign(Tuple *t, unsigned char recordCopy);
unsigned char GoptIsSymAvail(tagSYM *sym);

// Some values are read twice in the original where one plain access would be read once: those reads go through a checked
// pointer.  Which read uses it was found by comparing the code.
CHECKED_READ(kind)
CHECKED_READ(next)
CHECKED_READ(entry)

// 1 << kind for a register or a symbol, 0 for any other operand.
static __forceinline int IsRegOrSym(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The same with the kind read through the checked pointer: the original works the mask out a second time for one operand.
static __forceinline int IsRegOrSymAgain(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}
// The same as a plain test, which becomes `test` where the two above become `and`.
#define IS_REG_OR_SYM(t) (1 << (t)->kind & 6)

// SbvTestBit in line.
static __forceinline tagSBV *FindNode(tagBV *bv, unsigned bit)
{
    unsigned firstBit = bit & ~0x3f;
    for (tagSBV *node = bv->head; node; node = node->next) {
        if (node->firstBit >= firstBit) {
            if (node->firstBit != firstBit)
                return 0;
            return node;
        }
    }
    return 0;
}
static __forceinline bool TestBit(tagBV *bv, unsigned bit)
{
    tagSBV *node = FindNode(bv, bit);
    if (!node)
        return false;
    unsigned index = bit & 0x3f;
    return (node->bits & BIT_masks[index]) != 0;
}

// GoptIsSymAvail (globopt/symavail.cpp) in line.
static __forceinline unsigned char IsSymAvail(tagSYM *sym)
{
    unsigned bit = sym->id;
    if (sym->definition)
        return 0;
    return TestBit(State()->available, bit);
}

// Every available copy `x = operand`: the expression `entry` that t computes is entered again with x for the operand.
// @ 0x10156b40 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,17,18,19,20,21,22,23,24,25,27,26,16,28,29,30; speed off; frame align pad; counts entry=47218 fill L2#1=47218/276558 L4#1=276440/118 L7#1=0/276440 L7#2=77461/198979 L11#1=6443/1385 L11#2=1383/2 L13#1=1381/2 L17#1=1156/227 L19#1=227/1156 L26#1=0/1383 L26#2=1383/0 L32#1=917/466 L13#2=2/0 L40#1=77461/0 L53#1=4742/99753 L54#1=104495/70656 L55#1=59562/11094 L46#1=59562/6805 L49#1=51734/7828
void GoptRehashExpr(Tuple *t, tagHASHENTRY *entry, Tuple *operand, Tuple *left, Tuple *right)
{
    for (KillNode *node = operand->sym->kills; node; node = node->next) {
        tagSYM *copy = node->sym;
        if (copy->flags & 1)
            continue;
        tagHASHENTRY *def = copy->entry;
        if (!def || def->opcode != 0x510)
            continue;
        if (!IsSymAvail(copy))
            continue;
        if (Tuple::CmpLeafs(operand, Read_next(def->src)) || !Tuple::CmpLeafs(def->src, def->src->next))
            continue;
        if (t->opcode == 0x514 && !TupleType::EquivType(Read_next(def->src)->type, operand->type))
            continue;
        Tuple *b = def->src;
        Tuple *a = b;
        if (operand != left)
            a = left;
        if (operand != right)
            b = right;
        TupleType type = entry->type;
        unsigned long opcode = entry->opcode;
        tagSYM *value = HshEnter(opcode, type, a, b);
        HshUpdateKillLists(value);
        tagSYM *old = entry->sym;
        if (GoptIsSymAvail(value) || old == value)
            continue;
        Tuple *src = Tuple::MakeSym(0x4fc, type, old);
        Tuple *dst = Tuple::MakeSym(0x4fc, type, value);
        Tuple *instr = Tuple::MakeUnary(0x510, type, dst, src, Tuple::InsertAfter, t);
        tls_0.lastRehash = instr;
        if (Tuple::IsOpcodeAssertion(opcode))
            instr->sideEffects[1] = 1;
        instr->flags |= 0x20;
        HshEnterAssign(instr, 0);
    }
}

// Behind an instruction that was just entered in the value table.  A copy: the available values that read its source are
// entered again with its destination.  Any other: each operand in turn is replaced by the copies of it.
// @ 0x101568c0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,47,48,27,28,29,30,31,34,35,36,37,38,39,40,41,42,43,46,44,45,32,33,49,50,51; speed off; frame align pad; counts entry=136717 fill L2#1=135334/1383 L4#1=650/134684 L4#2=134684/0 L7#1=112652/22032 L53#1=20313/92339 L53#3=32864/56914 L53#4=209/56705 L55#1=38977/17728 L58#1=228/38749 L59#1=38711/38 L63#1=2359/36352 L65#1=29081/9630 L10#2=14369/2 L15#1=10020/37401 L17#1=37317/84 L20#1=0/37317 L20#2=12093/25224 L56#1=16530/1198 L22#1=1981/10112 L22#3=10102/10 L22#2=19/10083 L24#1=4214/5869 L29#1=123/4091 L33#1=3/4211 L33#2=4088/123 L37#1=4214/0 L43#1=114/4100 L43#2=4100/0 L48#1=2480/1620 L60#1=0/38 L73#1=114169/14571 L73#1=14371/0
void GoptRehashValue(Tuple *t)
{
    if (t->flags & 0x20)
        return;
    if (t->type.BaseType() == 6 || t->type.BaseType() == 7)
        return;
    Tuple *dst = t->dst;
    if (t->opcode == 0x510) {
        if (!IsRegOrSym(dst))
            return;
        if (IsRegOrSymAgain(dst) && dst->sym->definition)
            return;
        Tuple *src = t->src;
        if (!IsRegOrSym(src))
            return;
        for (KillNode *node = src->sym->kills; node; node = node->next) {
            tagSYM *old = node->sym;
            if (old->flags & 1)
                continue;
            tagHASHENTRY *entry = old->entry;
            if (!entry || entry->opcode == 0x510)
                continue;
            if (entry->opcode == 0x4fe || entry->opcode == 0x51a || entry->opcode == 0x552)
                continue;
            if (!GoptIsSymAvail(old))
                continue;
            unsigned char found = 0;
            Tuple *a = entry->src;
            Tuple *b = a->next;
            if (!Tuple::CmpLeafs(a, src)) {
                a = dst;
                found = 1;
            }
            if (b && !Tuple::CmpLeafs(b, src)) {
                b = dst;
                found = 1;
            }
            if (!found)
                continue;
            TupleType type = entry->type;
            unsigned long opcode = entry->opcode;
            tagSYM *value = HshEnter(opcode, type, a, b);
            HshUpdateKillLists(value);
            if (GoptIsSymAvail(value) || old == value)
                continue;
            Tuple *from = Tuple::MakeSym(0x4fc, type, old);
            Tuple *to = Tuple::MakeSym(0x4fc, type, value);
            Tuple *instr = Tuple::MakeUnary(0x510, type, to, from, Tuple::InsertAfter, t);
            if (Tuple::IsOpcodeAssertion(opcode))
                instr->sideEffects[1] = 1;
            instr->flags |= 0x20;
            HshEnterAssign(instr, 0);
        }
    } else if (dst && IsRegOrSym(dst) && dst->sym->entry && t->opcode != 0x553) {
        tagHASHENTRY *entry = Read_entry(dst->sym);
        if (!entry->src->next) {
            if (IS_REG_OR_SYM(t->src))
                GoptRehashExpr(t, entry, t->src, t->src, t->src->next);
        } else if (!Read_next(entry->src)->next) {
            if (!Tuple::CmpLeafs(t->src, t->src->next)) {
                if (IS_REG_OR_SYM(t->src))
                    GoptRehashExpr(t, entry, t->src, t->src, t->src);
            } else {
                if (IS_REG_OR_SYM(t->src))
                    GoptRehashExpr(t, entry, t->src, t->src, t->src->next);
                if (IS_REG_OR_SYM(t->src->next))
                    GoptRehashExpr(t, entry, t->src->next, t->src, t->src->next);
            }
        }
    }
}
