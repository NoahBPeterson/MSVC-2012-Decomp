// build: ltcg /O2
// lower.obj: the scratch registers of a call, added to its destinations as one register set. In a file of its own: the
// link has to see that SbvTestBit changes nothing, and it places the thread's variables at offset 0xd0.

#include <string.h>
#pragma intrinsic(memset)

enum TyBaseType { TBT_INT = 2 };
enum TyFEAlign { TFA_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size in bytes, 12..16: the base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    __forceinline explicit TupleType(unsigned short size) : bits(size) {}
    unsigned short Size() const { return bits & 0xfff; }
    unsigned Base() const { return (bits >> 12) & 0x1f; }
    int GetIndex() const;
    static bool __fastcall EquivType(const TupleType &, const TupleType &);
    int IsCompatibleWith(TupleType other) const;
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagSYMBOL;
struct tagLOOP;
class Tuple;
struct tagBV;

class BottomUpInformation {
public:
    static bool __fastcall IsReadDeterministic(tagSYMBOL *sym);
    tagBV *get_ipKilledRegsBv();
};

struct CallInfo {                                   // of a call graph node
    char field_0[4];
    tagSYMBOL *symbol;                              // +4
    char field_8[0x48];
    BottomUpInformation bottomUp;                   // +0x50
    char field_51[0xf];
    int field_60;
};

#pragma pack(push, 1)
struct tagSYMBOL {                                  // a function's symbol
    char field_0[0x34];
    unsigned char kind;                             // +0x34
    char field_35[6];
    unsigned field_3b;
    char field_3f[0x19];
    CallInfo *info;                                 // +0x58
};
#pragma pack(pop)

struct tagSYM {                                     // a register or a memory location
    char field_0[4];
    tagSYMBOL *symbol;                              // +4
    unsigned char storage;                          // +8
    unsigned char flags_9;
    unsigned char flags_a;
    char field_b;
    tagSYM *base;                                   // +0xc
    char field_10[8];
    Tuple *def;                                     // +0x18
    char field_1c[4];
    unsigned number;                                // +0x20
    int size;                                       // +0x24
    int offset;                                     // +0x28
    char field_2c[0x38];
};

#pragma pack(push, 4)
class Tuple {
public:
    Tuple *next;                                    // +4, after the vtable
    unsigned long opcode;                           // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    unsigned field_14;                              // +0x14, SSA flags
    Tuple *def;                                     // +0x18
    int field_1c;                                   // +0x1c
    unsigned line;                                  // +0x20
    union { tagSYM *sym; tagBV *regs; };            // +0x24
    union { tagSYM *reg; __int64 value; struct { int low, extra; }; };  // +0x28
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34

    __forceinline Tuple() {}
    __forceinline Tuple(unsigned char k) { kind = k; }
    virtual void unknown_0();
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *src, Tuple *with);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall FindDstRegInterf(Tuple *t, tagSYM *reg);
    static Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *__fastcall AppendDst(Tuple *t, Tuple *dst);
    void set_ssa_DefNo(unsigned value);
};
#pragma pack(pop)

static __forceinline int Flag15(tagSYMBOL *s) { int r = (s->field_3b >> 15) & 1; __assume(s != 0); return r; }
static __forceinline int Flag10(tagSYMBOL *s) { int r = (s->field_3b >> 10) & 1; __assume(s != 0); return r; }
static __forceinline int IsCallKind(Tuple *t) { int r = (1 << t->kind) & 0x1e; __assume(t != 0); return r; }


#pragma pack(push, 4)
struct SetNode {
    unsigned index;
    unsigned __int64 bits;                          // +4
    SetNode *next;                                  // +0xc
};
struct tagBV {
    SetNode *first;
    signed char pool;                               // +4
};
struct FreeTuple { void *vtable; FreeTuple *next; };
struct GlobalState { char field_0[0xe8]; unsigned char flags_e8; };
struct ThreadState {                                // the block's variables from offset 8 on
    char field_8[0x448];
    SetNode *freeNodes[0x2f];                       // +0x450, by memory pool
    SetNode *lastNodes[0x30];                       // +0x50c
    tagBV *freeSets;                                // +0x5cc
    char field_5d0[0x1cc];
    FreeTuple *freeTuples;                          // +0x79c, of 0x28 bytes
    char field_7a0[0xd52c];
    GlobalState *field_dccc;
    char field_dcd0[0x30];
    int field_dd00;
    char field_dd04[0x36f0];
    tagSYM *registers;                              // +0x113f4
    char field_113f8[0xe4];
    unsigned ssaNumber;                             // +0x114dc
};
#pragma pack(pop)
struct ThreadBlock {                                // the block from offset 0xd0 on: where this file's own link puts it
    char field_d0[0x5cc - 0xd0];
    tagBV *freeSets;                                // +0x5cc
    char field_5d0[0x114e4 - 0x5d0];
};
extern __declspec(thread) ThreadBlock tls_d0;
static __forceinline ThreadState *State()
{
    ThreadState *state = (ThreadState *)((char *)&tls_d0 - (0xd0 - 8));
    __assume(state != 0);
    return state;
}
extern const unsigned long RegAttrib[];


char *getmem(unsigned pool, unsigned size);
void SbvFree(tagBV *set);
extern const unsigned __int64 BIT_masks[];
extern TupleType g_103fa7e4;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template <class T, class P> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;


// Seen by the link, which then knows that the call changes nothing.
static __forceinline SetNode *FindNode(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (SetNode *node = set->first; node; node = node->next)
        if (node->index >= first) {
            if (node->index != first)
                return 0;
            return node;
        }
    return 0;
}

__declspec(noinline) unsigned char SbvTestBit(tagBV *set, unsigned long bit)
{
    SetNode *node = FindNode(set, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

// Macros and not functions: each copy has rare parts of its own.
#define NEW_NODE(node, pool)                                                                                    \
    node = state->freeNodes[pool];                                                                              \
    if (node) {                                                                                                \
        state->freeNodes[pool] = node->next;                                                                    \
    } else {                                                                                                   \
        node = (SetNode *)getmem(pool, 0xa0);                                                                  \
        SetNode *last = node + 9;                                                                              \
        SetNode *n = node + 1;                                                                                 \
        state->freeNodes[pool] = n;                                                                             \
        for (; n < last; n = n->next)                                                                          \
            n->next = n + 1;                                                                                   \
        state->lastNodes[pool] = last;                                                                          \
        last->next = 0;                                                                                        \
    }                                                                                                          \
    node->next = 0;                                                                                            \
    node->bits = 0;

#define SET_BIT(set, bit)                                                                                       \
    {                                                                                                          \
        unsigned index = (bit) & ~0x3f;                                                                        \
        SetNode **link = &(set)->first;                                                                        \
        SetNode *node;                                                                                         \
        for (node = *link; node; node = *link) {                                                               \
            if (node->index >= index)                                                                          \
                break;                                                                                         \
            link = &node->next;                                                                                \
        }                                                                                                      \
        if (!node || node->index != index) {                                                                   \
            int pool = (set)->pool;                                                                            \
            NEW_NODE(node, pool)                                                                               \
            node->index = index;                                                                               \
            node->next = *link;                                                                                \
            *link = node;                                                                                      \
        }                                                                                                      \
        node->bits |= BIT_masks[(bit) & 0x3f];                                                                 \
    }

static __forceinline bool TestBit(tagBV *set, unsigned long bit)
{
    unsigned index = bit & ~0x3f;
    for (SetNode *node = set->first; node; node = node->next)
        if (node->index >= index)
            return node->index == index && (node->bits & BIT_masks[bit & 0x3f]) != 0;
    return false;
}

static __forceinline bool HasEbp(tagBV *set)               // TestBit(set, 0x70)
{
    for (SetNode *node = set->first; node; node = node->next)
        if (node->index >= 0x40)
            return node->index == 0x40 && (node->bits & (1i64 << 0x30)) != 0;
    return false;
}

static __forceinline int OffsetOf(tagSYM *s) { int offset = s->offset; __assume(s != 0); return offset; }

// Whether the instruction writes a part of the register. `Loop` tells the two inlined copies apart: each has its own
// branch counts in docs/forced/100be5f0.txt.
template<int Loop> static __forceinline bool Defines(Tuple *t, tagSYM *reg)
{
    tagSYM *base = reg->base;
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        if (dst->kind == 1) {
            tagSYM *r = dst->reg;
            if (r && r->base == base
                    && (r == reg || (OffsetOf(r) < reg->size + reg->offset && reg->offset < r->size + OffsetOf(r))))
                return true;
        } else if (dst->kind == 0xa) {
            if (SbvTestBit(dst->regs, base->number))
                return true;
        }
    }
    return false;
}

class RegSetTuple : public Tuple {
public:
    __forceinline RegSetTuple() : Tuple(0xa) { field_e |= 1; }
    virtual void unknown_0();
    static __forceinline void *operator new(unsigned size)
    {
        FreeTuple *p = State()->freeTuples;
        if (p) {
            State()->freeTuples = p->next;
            memset(p, 0, 0x28);
        } else {
            p = (FreeTuple *)getmem(0, 0x28);
            __assume(p != 0);
        }
        return p;
    }
};

// The registers that the called function is known to change, if it is known.
static __forceinline tagBV *KilledRegs(ThreadState *state, Tuple *callee)
{
    tagSYMBOL *symbol;
    // The function that is called: named directly, or through a variable that is known to hold it.
    if (callee->kind == 4) {
        symbol = (tagSYMBOL *)callee->sym;
    } else {
        if (!IsCallKind(callee))
            return 0;
        symbol = callee->sym->base->symbol;
        if (!symbol || !Flag10(symbol))
            return 0;
    }
    if (!symbol || symbol->kind != 4 || !Flag15(symbol))
        return 0;
    CallInfo *info = symbol->info;
    if (!CGnodes)
        return 0;
    if (state->field_dd00 || !BottomUpInformation::IsReadDeterministic(info->symbol) || !info->field_60
            || (state->field_dccc->flags_e8 & 0x20))
        return 0;
    CallInfo *node = symbol->info;
    __assume(node != 0);
    return node->bottomUp.get_ipKilledRegsBv();
}

// @ 0x100be5f0 forced 0,1,2,3,4,5,6,81,106,7,8,9,10,11,12,29,30,31,45,49,50,47,48,32,33,34,35,36,37,13,14,15,23,24,17,18,19,20,21,22,16~,38,39,40,41,42,43,44,59,60,88,90,91,46~,61,62,63,64,68,66,67,26,27,28,52,53,54,55,56,57,58,25,71,72,96,97,98,107,73,74,75,76,69,70,65,82,83,84,85,86,77,78,79,80,99,51,92,93,94,95,89,100,101,102,103,104,87,105/108,109,110,111,112,113; lines docs/forced/100be5f0.txt
void LoAddCallScratchRegs(Tuple *t)
{
    ThreadState *state = State();
    tagBV *scratch = tls_d0.freeSets;                       // state->freeSets
    if (scratch) {
        state->freeSets = (tagBV *)scratch->first;
        scratch->first = 0;
    } else {
        scratch = (tagBV *)getmem(1, 8);
    }
    scratch->pool = 1;
    tagBV *killed = KilledRegs(state, t->src);

    for (unsigned i = 1; i <= 0x10; i++)
        if (!(RegAttrib[i] & 0xb) && (!killed || SbvTestBit(killed, i))
                && !Defines<1>(t, &state->registers[i]))
            SET_BIT(scratch, i)
    for (unsigned i = 0x70; i <= 0x7f; i++)
        if ((!killed || TestBit(killed, i)) && !Defines<2>(t, &state->registers[i]))
            SET_BIT(scratch, i)

    if (!HasEbp(scratch) && (!killed || SbvTestBit(killed, 0x70))
            && !Tuple::FindDstRegInterf(t, &state->registers[0x80]))
        Tuple::AppendDst(t, Tuple::MakePhysReg(0x80, g_103fa7e4));

    if (scratch->first) {
        Tuple *set = new RegSetTuple;
        set->opcode = 0x50b;
        set->regs = scratch;
        Tuple::AppendDst(t, set);
    } else {
        SbvFree(scratch);
    }
}
