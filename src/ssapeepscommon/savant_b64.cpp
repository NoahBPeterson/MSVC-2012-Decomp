// build: ltcg
// Late SSA peepholes: a shift by a constant is folded into the scale of the addresses that use it.
//
// The layouts are read off 17.00.61030. Linked by itself: the same source comes out nearer that way (93% against 89% when that was tried).

class Tuple;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

enum TyBaseType { TY_BASE_DEFAULT = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

struct SizeAndBase { unsigned short size : 12; unsigned short base : 4; };

class TupleType {
public:
    union {
        unsigned bits;              // 0x00
        struct { unsigned short size : 12; unsigned short base : 4; unsigned short align; };
        SizeAndBase half;
    };
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short type, TyFEAlign align) { Init(base, type, align); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct tagSYM {
    char field_0[8];                // 0x00
    unsigned char kind;             // 0x08
    char field_9[3];                // 0x09
    tagSYM *base;                   // 0x0c
    char field_10[0x10];            // 0x10
    unsigned number;                // 0x20
};

struct SsaUse {
    void *sym;                      // 0x00
    Tuple *use;                     // 0x04
};

struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    SsaUse *list;                   // 0x08
};

union IndexFlags {
    struct { unsigned scale : 4; unsigned field_0_4 : 3; unsigned singleUse : 1; };
    unsigned bits;
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    struct { unsigned defKind : 2; unsigned defNo : 30; }; // 0x14
    union { Tuple *prev; Tuple *udLink; };          // 0x18
    union {                                         // 0x1c
        struct { unsigned scale : 4; unsigned field_1c_4 : 3; unsigned singleUse : 1; };
        IndexFlags flags_1c;
    };
    unsigned field_20;              // 0x20
    union { void *field_24; Tuple *symTuple; };     // 0x24
    union {
        struct { union { tagSYM *reg; int field_28; }; int field_2c; }; // 0x28
        __int64 value;
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *__fastcall FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *__fastcall FindMemRef(Tuple *, Tuple *, Tuple **);
    static Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ChangeLeafType(Tuple *, TupleType);
    void set_ssa_DefNo(unsigned);
};

// The compiler's per-thread state. Defined here so that the file's own link gives it offset 0.
struct PeepState {
    char field_8[0x850 - 8];
    char *options;                  // 0x850
    char field_854[0x1073c - 0x854];
    int field_1073c;                // 0x1073c
    char field_10740[0x113f4 - 0x10740];
    char *regs;                     // 0x113f4
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *uses;               // 0x114cc
};
struct ThreadBlock {
    char field_0[8];
    PeepState peeps;                // 0x08
};
__declspec(thread) ThreadBlock tls_0;

unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);
tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);

// Fields are read through accessors that assert the pointer: the originals load them again at each use.
#define READER(type, name, owner, field) \
    __forceinline type name(owner *p) { __assume(p != 0); return p->field; }
READER(tagSYM *, RegOf, Tuple, reg)
__forceinline __int64 ValueOf(Tuple *p) { __assume(p != 0); return p->value; }
__forceinline bool IsReg(Tuple *leaf)
{
    return leaf->kind == 1 && RegOf(leaf) && RegOf(leaf)->kind == 1;
}
READER(Tuple *, NextOf, Tuple, next)
// The barrier keeps the load of the kind apart from its compare, and has the list's next node read again behind it.
__forceinline bool IsIntConst(Tuple *leaf) { unsigned char kind = leaf->kind; _ReadWriteBarrier(); return kind == 7; }
__forceinline SsaDefUses *UseTable(PeepState *state) { __assume(state != 0); return state->uses; }
__forceinline SsaDefUses *UsesAgain(unsigned def) { return &UseTable(&tls_0.peeps)[def]; }
__forceinline unsigned CountAgain(unsigned def)
{
    SsaDefUses *table = UseTable(&tls_0.peeps);
    __assume(table != 0);
    return table[def].count;
}
__forceinline tagSYM *Flags() { return (tagSYM *)(tls_0.peeps.regs + 0x89e4); }

// The kind tests keep their mask in a value: the compiler then leaves the
// `shl`/`and` pair alone instead of turning it into a `test` (docs/codegen.md).
__forceinline int Reg12Mask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

__forceinline int Reg56Mask(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// The body that tuple/register_search.cpp has matched, kept a call. The whole-program link sees in it that the call
// writes nothing but `head`, and reads the type of the shift once, before the first loop, as the original does.
__declspec(noinline) Tuple *Tuple::FindMemRef(Tuple *instr, Tuple *leaf, Tuple **head)
{
    Tuple *first = instr->src;
    for (Tuple *p = first; p; p = p->next) {
        if (((1 << p->kind) & 0x60) && (p->src == leaf || p->dst == leaf)) {
            *head = instr->src;
            return p;
        }
    }
    first = instr->dst;
    for (Tuple *p = first; ; p = p->next) {
        if (((1 << p->kind) & 0x60) && (p->src == leaf || p->dst == leaf)) {
            *head = instr->dst;
            return p;
        }
    }
}

// @ 0x1019c6d0 open 95% other: the test of the flags. With frame align pad; speed off; counts entry=1000000 total=1000 fill; recalcload k0xfff off every other instruction of the original is there (registers, slots and branch targets left out: those are not forced yet). The original tests the whole register, `test esi, 0xf`; ours is `mov eax, esi / and eax, 0xf`, or `test al, 0xf` without the __assume(1). Traced: the byte test is a byte test already at NColor, which then refuses esi. A whole-register test needs an `and` that SizeOpt did not narrow and whose result has one recorded definition when PpExtraCompare runs; with the __assume(1) a copy into `scale` keeps the result alive, and a result used in two blocks has no recorded definition. 396 spellings, judged by the IL at NColor, gave no whole-register test. Settled: no volatile access (they cost a stack slot), and the size of the shift's type is read in the loop, moved out by the compiler
int __fastcall PpSsaFoldShl(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (!IsReg(dst))
        return 0;
    Tuple *src = t->src;
    if (!IsReg(src))
        return 0;
    _ReadWriteBarrier();                // no code: the original loads both registers a second time
    if (RegOf(dst)->base != RegOf(src)->base)
        return 0;
    if (!IsIntConst(NextOf(src)))
        return 0;
    __int64 value = ValueOf(NextOf(src));
    int amount = (int)value;
    if (amount != 4 && (unsigned __int64)amount > 3)
        return 0;

    unsigned flagsDef = Tuple::FindDstRegInterf(t, Flags())->defNo;
    if (tls_0.peeps.uses[flagsDef].count != 0)
        return 0;

    unsigned def = dst->defNo;
    unsigned i = 0;
    if (tls_0.peeps.uses[def].count > 0) {
        do {
            void *sym = UsesAgain(def)->list[i].sym;
            Tuple *use = UsesAgain(def)->list[i].use;
            Tuple *name = *(Tuple **)sym;
            if (name->type.size > t->type.size)
                return 0;
            if (!name->singleUse)
                return 0;
            Tuple *head;
            Tuple *mem = Tuple::FindMemRef(use, name, &head);
            Tuple *index = mem->dst;
            if (index && mem->scale > 0)
                return 0;
            if (amount == 4 && !index)
                return 0;
            if (mem->src && index && mem->src->udLink == index->udLink)
                return 0;
            Tuple *result = use->dst;
            if (result && result->next) {
                Tuple *n = use->dst->next;     // from `use` again: the original loads the next node a second time
                if (Reg12Mask(n->kind) && n->symTuple->prev)
                    return 0;
            }
            i++;
        } while (i < CountAgain(def));
    }

    Tuple *srcDef = src->udLink;
    for (unsigned j = 0; j < CountAgain(def);) {
        void *sym = UsesAgain(def)->list[j].sym;
        Tuple *use = UsesAgain(def)->list[j].use;
        if (amount != 4)
            SsaRemoveAllUses(use);
        Tuple *leaf = use->dst;
        int pass = 0;
        for (;;) {
            for (; leaf; leaf = leaf->next) {
                if (!Reg56Mask(leaf->kind))
                    continue;
                IndexFlags flags = leaf->flags_1c;
                unsigned scale = flags.scale;
                __assume(1);                // says nothing, but keeps the mask a value of its own: the flags may then be in esi
                if (scale)
                    continue;
                Tuple *base = leaf->src;
                if (!(base && base->udLink == dst) && !(leaf->dst && leaf->dst->udLink == dst))
                    continue;
                switch (leaf->opcode) {
                case 0x4fe:
                    leaf->src = 0;
                    leaf->dst = base;
                    leaf->opcode = MapOpcode(0x501);
                    break;
                case 0x4ff:
                    if (base->udLink == dst) {
                        leaf->src = leaf->dst;
                        leaf->dst = base;
                    }
                    break;
                }
                if (amount == 4) {
                    flags.scale = 3;
                    leaf->flags_1c = flags;
                } else {
                    flags.scale = amount;
                    leaf->flags_1c = flags;
                    TupleType type = leaf->dst->type;
                    Tuple *r = Tuple::ReplaceSrc(use, leaf->dst, srcDef);
                    if (r->type.size != type.size) {
                        Tuple::ChangeLeafType(r, type);
                        r->reg = RegGetSubReg((tagSYM *)(tls_0.peeps.regs + r->reg->base->number * 0x64), type.size << 3, 0);
                    }
                    r->defKind = 0;
                    r->set_ssa_DefNo(0);
                    r->udLink = srcDef;
                }
            }
            if (pass++)
                break;
            leaf = use->src;
        }
        if (amount != 4)
            SsaAddAllUses(use);
        if (UsesAgain(def)->list[j].sym == sym)
            j++;
    }

    if (amount != 4) {
        Tuple *next = t->next;
        PpSsaTupRemove(t);
        *out = next->udLink;
    } else {
        t->opcode = MapOpcode(3);
        SsaRemoveAllUses(t);
        Tuple::ReplaceSrc(t, t->src->next, t->src);
        SsaAddAllUses(t);
        *out = t;
    }
    return 1;
}

