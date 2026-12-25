// build: ltcg
// Late SSA peepholes: a shift by a constant is folded into the scale of the addresses that use it.
//
// The layouts are read off 17.00.61030. Linked by itself: the same source comes out nearer that way (93% against 89% when that was tried).

class Tuple;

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

// Read through a reference with an assertion: the original loads these two again at the next use.
__forceinline tagSYM *RegAgain(Tuple *p) { tagSYM *&reg = p->reg; __assume(&reg != 0); return reg; }
__forceinline Tuple *NextAgain(Tuple *p) { Tuple *&next = p->next; __assume(&next != 0); return next; }
__forceinline bool IsReg(Tuple *leaf) { return leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1; }
// The local keeps the load of the kind apart from its compare.
__forceinline bool IsIntConst(Tuple *leaf) { unsigned char kind = leaf->kind; return kind == 7; }
// One pointer to the thread's state with an assertion: the original loads the table again at each use.
__forceinline PeepState *State() { PeepState *state = &tls_0.peeps; __assume(state != 0); return state; }
__forceinline unsigned CountAgain(unsigned def) { return State()->uses[def].count; }
__forceinline SsaUse *ListAgain(unsigned def) { return State()->uses[def].list; }
__forceinline tagSYM *Flags() { return (tagSYM *)(State()->regs + 0x89e4); }

// The kind tests hand out their mask: the compiler then leaves the `shl`/`and` pair alone instead of turning it into a
// `test` (docs/codegen.md). `return mask;` alone does not do it.
__forceinline int KindMask(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    return mask ? mask : 0;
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

// @ 0x1019c6d0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,66,67,16,17,18,19,20,21,22,23,24,27,28,29,30,32,33,36,54,55,34,35,56,58,59,60,61,62,63,65,37,38,39,42,43,44,45,47,48,25,26~,40,41,52,53/31,46,49,50,51,57,64; frame align pad
int __fastcall PpSsaFoldShl(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (!IsReg(dst))
        return 0;
    Tuple *src = t->src;
    if (!IsReg(src))
        return 0;
    if (RegAgain(dst)->base != RegAgain(src)->base)
        return 0;
    if (!IsIntConst(NextAgain(src)))
        return 0;
    __int64 value = NextAgain(src)->value;
    int amount = (int)value;
    if (amount != 4 && (unsigned __int64)amount > 3)
        return 0;

    unsigned flagsDef = Tuple::FindDstRegInterf(t, Flags())->defNo;
    if (State()->uses[flagsDef].count != 0)
        return 0;

    unsigned def = dst->defNo;
    for (unsigned i = 0; i < CountAgain(def); i++) {
        void *sym = ListAgain(def)[i].sym;
        Tuple *use = ListAgain(def)[i].use;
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
            if (KindMask(n->kind, 6) && n->symTuple->prev)
                return 0;
        }
    }

    Tuple *srcDef = src->udLink;
    for (unsigned j = 0; j < CountAgain(def);) {
        void *sym = ListAgain(def)[j].sym;
        Tuple *use = ListAgain(def)[j].use;
        if (amount != 4)
            SsaRemoveAllUses(use);
        int pass = 0;                   // the destinations, then the sources
        for (Tuple *leaf = use->dst; leaf || (pass++ == 0 && (leaf = use->src)); leaf = leaf->next) {
            if (!KindMask(leaf->kind, 0x60))
                continue;
            IndexFlags flags = leaf->flags_1c;
            if (0 != flags.scale)       // the constant first: c2 then tests the whole register, not its low byte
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
                    r->reg = RegGetSubReg((tagSYM *)(State()->regs + r->reg->base->number * 0x64), type.size << 3, 0);
                }
                r->defKind = 0;
                r->set_ssa_DefNo(0);
                r->udLink = srcDef;
            }
        }
        if (amount != 4)
            SsaAddAllUses(use);
        if (ListAgain(def)[j].sym == sym)
            j++;
    }

    if (amount == 4) {                  // this arm first: the other way round `out` gets another register
        t->opcode = MapOpcode(3);
        SsaRemoveAllUses(t);
        Tuple::ReplaceSrc(t, t->src->next, t->src);
        SsaAddAllUses(t);
        *out = t;
    } else {
        Tuple *next = t->next;
        PpSsaTupRemove(t);
        *out = next->udLink;
    }
    return 1;
}
