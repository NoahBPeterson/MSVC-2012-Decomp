// Late SSA peepholes: the fold of a shift, and the two pattern tests they share.
//
// The layouts are read off 17.00.61030. A thread-local name states its offset
// in the thread's block (AGENTS.md, "How names are checked").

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
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short type, TyFEAlign align) { Init(base, type, align); }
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
    static void __fastcall MoveBefore(Tuple *, Tuple *);
    void set_ssa_DefNo(unsigned);
};

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) SsaDefUses *tls_114cc;
extern __declspec(thread) char *tls_850;

extern const unsigned long RegAttrib[];

unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);
Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);
int __fastcall PpSsaNotUseCarryOverflow(Tuple *, Tuple *, int);
unsigned char __fastcall CCPTupCondcode(Tuple *);
Tuple *__fastcall ItfUseInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSpecificDst(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall PpSsaDefInRange(Tuple *, Tuple *, Tuple *);

// Fields are read through accessors that assert the pointer: the originals load them again at each use.
#define READER(type, name, owner, field) \
    __forceinline type name(owner *p) { __assume(p != 0); return p->field; }
READER(tagSYM *, RegOf, Tuple, reg)
READER(Tuple *, NextOf, Tuple, next)
READER(Tuple *, SrcOf, Tuple, src)
READER(Tuple *, DstOf, Tuple, dst)
READER(unsigned, OpcodeOf, Tuple, opcode)
__forceinline unsigned char KindOf(Tuple *p) { unsigned char kind = p->kind; __assume(p != 0); return kind; }
__forceinline __int64 ValueOf(Tuple *p) { __assume(p != 0); return p->value; }
__forceinline bool IsReg(Tuple *leaf)
{
    return leaf->kind == 1 && RegOf(leaf) && RegOf(leaf)->kind == 1;
}
__forceinline bool IsIntConst(Tuple *leaf) { unsigned char kind = *(volatile unsigned char *)&leaf->kind; __assume(leaf != 0); return kind == 7; }
__forceinline SsaDefUses *UsesOf(unsigned def)
{
    SsaDefUses *table = tls_114cc;
    __assume(table != 0);
    return &table[def];
}
__forceinline SsaDefUses *UsesAgain(unsigned def) { return &(*(SsaDefUses *volatile *)&tls_114cc)[def]; }
__forceinline unsigned CountAgain(unsigned def)
{
    SsaDefUses *table = *(SsaDefUses *volatile *)&tls_114cc;
    __assume(table != 0);
    return table[def].count;
}
// Fields the original loads once more although it has them already.
template<class T> __forceinline T Again(const T &field) { return *(const volatile T *)&field; }
// The word at +0x35c of the options block is 1.
__forceinline bool SettingIsOne() { unsigned short v = *(unsigned short *)(tls_850 + 0x35c); return v == 1; }
__forceinline tagSYM *Flags() { return (tagSYM *)(tls_113f4 + 0x89e4); }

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

// @ 0x1019c6d0 open 89% regalloc: with registers forced only the end of the leaf loop differs: the original reloads the use and the pass there, after each leaf it changed, this build once after the loop; also one copy of the leaf before set_ssa_DefNo
int __fastcall PpSsaFoldShl(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (!IsReg(dst))
        return 0;
    Tuple *src = t->src;
    if (!IsReg(src))
        return 0;
    if (Again(dst->reg)->base != Again(src->reg)->base)
        return 0;
    if (!IsIntConst(Again(src->next)))
        return 0;
    __int64 value = ValueOf(Again(src->next));
    int amount = (int)value;
    if (amount != 4 && (unsigned __int64)amount > 3)
        return 0;

    if (UsesOf(Tuple::FindDstRegInterf(t, Flags())->defNo)->count != 0)
        return 0;

    unsigned def = dst->defNo;
    unsigned i = 0;
    if (UsesOf(def)->count > 0) {
        unsigned short size;            // stored as volatile: the original keeps it in a word of the frame
        *(volatile unsigned short *)&size = t->type.size;
        do {
            void *sym = UsesAgain(def)->list[i].sym;
            Tuple *use = UsesAgain(def)->list[i].use;
            Tuple *name = *(Tuple **)sym;
            if (name->type.size > size)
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
                Tuple *n = Again(result->next);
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
                if ((flags.bits & 0xf) != 0 && leaf)       // the second half is always true; it keeps the test on the whole word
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
                        r->reg = RegGetSubReg((tagSYM *)(tls_113f4 + r->reg->base->number * 0x64), type.size << 3, 0);
                        r->defKind = 0;
                        r->set_ssa_DefNo(0);
                        r->udLink = srcDef;
                    }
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
