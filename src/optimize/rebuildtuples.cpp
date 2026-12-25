// build: ltcg /O2 /Oy-
// Reconstructs flat instruction tuples from an optimized expression tree (optimize.obj).
// Helpers that are templates over Site do nothing with the number: it gives each place its own copy, whose branches can
// be told apart when the profile's counts are given to the compiler.
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
__forceinline void __cdecl operator delete(void *, void *) {}

enum tagMEMPOOL { MP_HEAP = 0 };

struct tagSYM;
struct tagSYMBOL;
struct tagBV;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // +0x00
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d: 1 = TUPLE_IS_INSTR, 0x80 = GC ptr ref
    unsigned char allocationFlags;  // +0x0e: 1 = allocated node
    unsigned char condition;        // +0x0f
    TupleType type;                 // +0x10
    int field_14;                   // +0x14
    union {
        Tuple *prev;                // +0x18
        unsigned weight;            // +0x18: left-weight in tree form
    };
    unsigned operandFlags;          // +0x1c: 0x40 = in use, 0x80 = aux/addr, 0x100 = volatile PAS, 0x8000 = detached memref
    unsigned short line;            // +0x20
    unsigned short field_22;        // +0x22
    union {
        tagSYM *sym;                // +0x24: leaf symbol
        struct {
            unsigned char mode;     // +0x24: 1 = keep as instr, 2 = pure tree
            unsigned char field_25; // +0x25: CSE/flags byte copied across RdrAddCvts
        };
    };
    tagSYM *reg;                    // +0x28: leaf register
    int field_2c;                   // +0x2c
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    int field_38;                   // +0x38
    int field_3c;                   // +0x3c
    unsigned field_40;              // +0x40: call flags (0xc)
    int field_44;                   // +0x44
    unsigned short intrinNum;       // +0x48
    unsigned short field_4a;        // +0x4a

    Tuple() {}
    Tuple(unsigned char k) { kind = k; }

    // Out of line in tupleGetSet.obj; the caller keeps a value in edx over get_kind.
    __declspec(noinline) unsigned char get_kind();
    __declspec(noinline) tagSYM *get_sym();
    __forceinline unsigned char get_kind_inline() { return kind; }
    void set_isGcPtrRef(unsigned char v);

    static Tuple *__fastcall UseLeaf(Tuple *t);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall Free(Tuple *t);
    static void __fastcall Unlink(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall AppendDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *oldDst, Tuple *newDst);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeExcept(unsigned long code, TupleType type);
    static void __fastcall CopyDebugTags(Tuple *dst, Tuple *src);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char);
    static void __fastcall AttachInstrMemRefRegs(Tuple *t);
    static void __fastcall DetachInstrMemRefRegs(Tuple *t);
    static void __fastcall AppendSrcInstrMemRefRegs(Tuple *t);
    static void __fastcall AppendSrcMemRefRegs(Tuple *t, Tuple *memref);
    static Tuple *__fastcall AppendMemRefReg(Tuple *t, Tuple *reg);
    static void __fastcall UnlinkMemRefRegs(Tuple *t, Tuple *memref);
    static Tuple *__fastcall GetListTail(Tuple *list);
    static Tuple *__fastcall GetListTailBeforeVolatilePas(Tuple *list);
};

// A register leaf as it is allocated: 0x2c bytes, the head that every tuple has and the two symbols.
class TupleHead {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d
    unsigned char allocationFlags;  // +0x0e
    unsigned char condition;        // +0x0f
    TupleType type;                 // +0x10
    int field_14;                   // +0x14
    Tuple *prev;                    // +0x18
    unsigned operandFlags;          // +0x1c
    unsigned short line;            // +0x20
    unsigned short field_22;        // +0x22
    __forceinline TupleHead(unsigned char k) : kind(k) {}
};
class RegTuple : public TupleHead {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym;                    // +0x24
    tagSYM *reg;                    // +0x28
    __forceinline RegTuple() : TupleHead(1) {}
};

struct tagSYM {
    TupleType type;                 // +0x00
    tagSYMBOL *symbol;              // +0x04
    unsigned char kind;             // +0x08: 3 = tmp
    unsigned char field_9;          // +0x09
    unsigned char flags;            // +0x0a: 0x40 = GC ptr ref
    unsigned char field_b;          // +0x0b
    tagSYM *base;                   // +0x0c
    tagSYM *part;                   // +0x10: next sub-symbol / non-zero triggers SymSetSyDef
    int field_14;                   // +0x14
    Tuple *def;                     // +0x18: defining tuple
    int field_1c;                   // +0x1c
    unsigned long number;           // +0x20: key for SbvClrBit
    unsigned size;                  // +0x24
    int field_28;                   // +0x28
    tagSYM *freeNext;               // +0x2c
    unsigned char alignment;        // +0x30
};

struct tagBESYMTAB {
    char field_0[0x2c];
    tagSYM *freeTemps;              // +0x2c
    tagSYM *freeFrame;              // +0x30
    tagSYM *freeGlobals;            // +0x34
    tagSYM *freeOther;              // +0x38
    char field_3c[4];
    tagBV *frameKeys;               // +0x40
    tagBV *globalKeys;              // +0x44
    tagBV *field_48;                // +0x48
};

struct tagMOD {
    char field_0[0x388];
    unsigned char flags_388;        // +0x388: bit 2 = reverse call args on non-x86 / convention flag
};

struct tagINTR_INFO {
    __int64 attrs;
    char pad[0x10];
};

// The compiler's thread-local state: the thread's block, and in it the part that starts at 8, which some functions
// reach through a pointer of its own.
struct OptState {
    char field_8[0x848];
    tagMOD *module;                 // tls +0x850
    char field_854[0xf6e4 - 0x854];
    Tuple *insertPoint;             // tls +0xf6e4: the statement being rebuilt goes in front of this tuple
    char field_f6e8[0x11534 - 0xf6e8];
    tagBESYMTAB *symtab;            // tls +0x11534
};
struct ThreadState {
    char field_0[8];
    union {
        OptState state;             // +0x8
        struct {
            char field_8[0x7ac - 8];
            Tuple *freeRegTuples;   // +0x7ac
        };
    };
};
__declspec(thread) ThreadState tls_0;
extern const tagINTR_INFO Intrin_attrs[];
extern TupleType g_103e8204;

tagSYM *__fastcall SymAlloc(unsigned char pool);
void __fastcall SymFree(tagSYM *sym);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
void __fastcall SSSetBESym(tagSYMBOL *sym, tagSYM *beSym);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
char *__fastcall getmem(unsigned pool, unsigned bytes);
Tuple *__fastcall OptRebuildSrc(Tuple *t);
Tuple *__fastcall OptRebuildTuples(Tuple *t);
int __fastcall OptCmpHashVal(Tuple *a, Tuple *b);
void __fastcall OptChangeDstType(Tuple *dst, TupleType type);
void __fastcall OptChangeSrcType(Tuple *src, TupleType type);
Tuple *__fastcall RdrAddCvts(Tuple **leafPtr, TupleType type, Tuple **where);
int __fastcall MscIsTupCopy(Tuple *t, int flag);

enum {
    OPCOUNT = 0x4f5,
    OPARG = 0x50d,
    OPASSIGN = 0x510,
    OPLOAD = 0x512,
    OPSTORE = 0x513,
    OPCONVERT = 0x514,
    OPPAREN = 0x517,
    OPCALL = 0x545,
    OPQUESTION = 0x552,
    OPINTRINSIC = 0x553,
    OPNOP = 0x577,
    TUPLE_IS_INSTR = 1,
    KIND_REG = 1,
    KIND_MEM = 5,
    KIND_CALL = 0x0e,
    KIND_INTRIN = 0x12,
};

// Bodies that the original compiler knew: it keeps ecx over Unlink and edx over get_kind.
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }
__declspec(noinline) tagSYM *Tuple::get_sym() { return sym; }
__declspec(noinline) void __fastcall Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// The mask is kept in a local for the original's `and`, and the kind in one of its own, which lets each test shift anew
// (docs/codegen.md). The assertion on the mask keeps the `and` without a branch.
static __forceinline int KindMask(const Tuple *t, int kinds)
{
    unsigned char kind = t->kind;
    int mask = (1 << kind) & kinds;
    __assume(mask <= kinds);
    return mask;
}
// The same with the accessor that stays a call.
static __forceinline int GetKindMask(Tuple *t, int kinds)
{
    int mask = (1 << t->get_kind()) & kinds;
    __assume(mask <= kinds);
    return mask;
}
// The same for a kind already turned into its bit.
static __forceinline int InKinds(int bit, int kinds)
{
    int mask = bit & kinds;
    __assume(mask <= kinds);
    return mask;
}
#define IS_REG(t)  KindMask(t, 0x6)     // kinds 1 and 2: register or temporary
#define IS_MEM(t)  KindMask(t, 0x60)    // kinds 5 and 6: memory through a base and an index
#define IS_LEAF(t) KindMask(t, 0xffe)   // kinds 1 to 11

// A symbol's only definition. The assertion behind the read makes each use read it anew, as the original does.
static __forceinline Tuple *DefOf(Tuple *t)
{
    tagSYM *sym = t->sym;
    Tuple *def = sym->def;
    __assume(t != 0);
    return def;
}
#define HAS_DEF(t) (IS_REG(t) && DefOf(t))

#define IS_AUX(t) ((IS_LEAF(t) && ((t)->operandFlags & 0x80)) || (t)->kind == 0x0b || (t)->kind == 0x0a)

// The kind through a reference: it is read into a register before the compare.
static __forceinline unsigned char KindOf(Tuple *t)
{
    const unsigned char &kind = t->kind;
    return kind;
}
// Two reads of a tuple's successor that the compiler does not join with the ones around them, as in the original.
static __forceinline Tuple *NextOf(Tuple *t)
{
    Tuple *next = t->next;
    __assume(t != 0);
    return next;
}
static __forceinline Tuple *NextRef(Tuple *t)
{
    Tuple *&next = t->next;
    return next;
}

// The left weight of `b` goes through a register, that of `a` is compared in memory.
static __forceinline bool IsLighter(Tuple *a, Tuple *b)
{
    unsigned weight = b->weight;
    return a->weight < weight;
}

// The insertion point and the state are never null; saying so keeps each read a read of its own.
static __forceinline Tuple *InsertPoint()
{
    Tuple *where = tls_0.state.insertPoint;
    __assume(where != 0);
    return where;
}
static __forceinline OptState *State()
{
    OptState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

template <int Site> static __forceinline void SetDef(tagSYM *sym, Tuple *def)
{
    if (sym->base->part)
        SymSetSyDef(sym, def);
    else
        sym->def = def;
}

template <int Site> static __forceinline unsigned char EncodeAlignment(unsigned bytes)
{
    unsigned bits = 0;
    while (bytes >>= 1)
        ++bits;
    unsigned char result = (unsigned char)bits;
    return ++result;
}

static __forceinline unsigned char RestrictAlignment(unsigned char alignment, TupleType type)
{
    if ((type.BaseType() == 6 || type.BaseType() == 7) &&
        (1i64 << (unsigned char)(alignment - 1)) > 8)
        return EncodeAlignment<2>(8);
    return alignment;
}

static __forceinline tagSYM *MakeTmpRegSym(TupleType type)
{
    tagSYM *sym = SymAlloc(3);
    sym->type = type;
    sym->size = type.bits & 0xfff;
    sym->kind = 3;
    sym->base = sym;
    unsigned char alignment = ((unsigned short)type.bits & 0xfff)
        ? EncodeAlignment<0>((type.bits & 0xfff) * 2 - 1) : EncodeAlignment<1>(8);
    sym->alignment = RestrictAlignment(alignment, type);
    return sym;
}

static __forceinline RegTuple *AllocRegTuple()
{
    Tuple *p = tls_0.freeRegTuples;
    if (p) {
        tls_0.freeRegTuples = p->next;
        memset(p, 0, sizeof(RegTuple));
    } else {
        p = (Tuple *)getmem(MP_HEAP, sizeof(RegTuple));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) RegTuple;
}

static __forceinline Tuple *MakeTmpRegTuple(TupleType type)
{
    TupleType saved = type;
    tagSYM *sym = MakeTmpRegSym(saved);
    RegTuple *dst = AllocRegTuple();
    dst->opcode = 0x4fb;
    dst->type = saved;
    dst->sym = sym;
    dst->reg = sym;
    return reinterpret_cast<Tuple *>(dst);
}

static __forceinline Tuple *UseLeafInline(Tuple *leaf)
{
    if (IS_LEAF(leaf)) {
        if (leaf->operandFlags & 0x40)
            leaf = Tuple::Copy(leaf, MP_HEAP);
        leaf->operandFlags |= 0x40;
    }
    return leaf;
}

static __forceinline void InsertBeforeInline(Tuple *where, Tuple *t)
{
    t->prev = where->prev;
    where->prev = t;
    t->next = where;
    t->prev->next = t;
}

// The loop stands in a helper of its own: its end then sets the null result again, as in the original.
static __forceinline Tuple *LastBeforeAuxiliary(Tuple *list)
{
    while (list) {
        Tuple *following = list->next;
        if (!following || IS_AUX(following))
            return list;
        list = list->next;
    }
    return 0;
}

static __forceinline Tuple *TailBeforeAuxiliaries(Tuple *list)
{
    Tuple *tail;
    if (!list || IS_AUX(list))
        tail = 0;
    else
        tail = LastBeforeAuxiliary(list);
    return tail;
}

// Tuple::AppendSrc (src/tuple/subq_100bebc0.cpp), in line here.
static __forceinline void AppendSrcInline(Tuple *t, Tuple *src)
{
    Tuple *leaf = IS_LEAF(src) ? Tuple::UseLeaf(src) : src;
    unsigned char kind = leaf->kind;
    int mask = 1 << kind;
    Tuple *rest = t->src;
    Tuple *after;
    if ((InKinds(mask, 0xffe) && (leaf->operandFlags & 0x80)) || kind == 0x0b || kind == 0x0a) {
        if (t->kind == KIND_CALL && (leaf->kind != 0x0b || !(leaf->operandFlags & 0x100)))
            after = Tuple::GetListTailBeforeVolatilePas(rest);
        else
            after = Tuple::GetListTail(rest);
    } else if (t->kind == KIND_CALL && leaf->kind == KIND_REG && leaf->reg && leaf->reg->kind == KIND_REG) {
        after = Tuple::GetListTailBeforeVolatilePas(rest);
    } else {
        after = TailBeforeAuxiliaries(rest);
    }
    if (after) {
        rest = after->next;
        after->next = leaf;
    } else {
        t->src = leaf;
    }
    if (IS_MEM(leaf) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    if (rest) {
        Tuple *next;
        while ((next = leaf->next) != 0)
            leaf = next;
        leaf->next = rest;
    }
}

// Tuple::AttachInstrMemRefRegs, in line here.
static __forceinline void AttachInstrMemRefRegsInline(Tuple *instr)
{
    int found = 0;
    Tuple *p;
    for (p = instr->dst; p; p = p->next) {
        if (IS_MEM(p)) {
            p->operandFlags &= ~0x8000;
            found = 1;
        }
    }
    for (p = instr->src; p; p = p->next) {
        if (IS_MEM(p)) {
            p->operandFlags &= ~0x8000;
            found = 1;
        }
    }
    if (found) {
        for (p = instr->src; p; p = p->next) {
            if (IS_MEM(p) && !(p->operandFlags & 0x8000)) {
                Tuple *base = p->src;
                if (base && base->kind != 7) {
                    base->operandFlags &= ~0x40;
                    Tuple::AppendMemRefReg(instr, base);
                }
                Tuple *index = p->dst;
                if (index) {
                    index->operandFlags &= ~0x40;
                    Tuple::AppendMemRefReg(instr, index);
                }
            }
        }
        for (p = instr->dst; p; p = p->next) {
            if (IS_MEM(p) && !(p->operandFlags & 0x8000))
                Tuple::AppendSrcMemRefRegs(instr, p);
        }
    }
}

// The class of an intrinsic: the low four bits of its 64-bit attributes, read from the table again by each test.
static __forceinline __int64 IntrinClass(unsigned short intrin)
{
    __int64 attrs = Intrin_attrs[intrin].attrs & 0xf;
    __assume(intrin >= 0);          // always true; it keeps the reads apart
    return attrs;
}
#define INTRIN_CLASS(t) IntrinClass((t)->intrinNum)

template <int Site> static __forceinline bool ShouldReverseArgs(Tuple *t)
{
    if (t->kind == KIND_CALL ||
        (t->kind == KIND_INTRIN &&
         INTRIN_CLASS(t) != 1 &&
         INTRIN_CLASS(t) != 2 &&
         INTRIN_CLASS(t) != 6 &&
         INTRIN_CLASS(t) != 7 &&
         INTRIN_CLASS(t) != 4 &&
         INTRIN_CLASS(t) != 8)) {
        if (!(State()->module->flags_388 & 4) ||
            (t->kind == KIND_CALL && !(t->field_40 & 0xc)))
            return true;
    }
    return false;
}

template <int Site> static __forceinline Tuple *ReverseListInline(Tuple *list)
{
    Tuple *prev = 0;
    while (list) {
        Tuple *next = list->next;
        list->next = prev;
        prev = list;
        list = next;
    }
    return prev;
}

template <int Site> static __forceinline bool IsCommutativeForRebuild(Tuple *t, unsigned long opcode)
{
    switch (opcode) {
    case 0x52c: case 0x52d: case 0x52e:
    case 0x530: case 0x531: case 0x532: case 0x533: case 0x534:
    case 0x535: case 0x536: case 0x537: case 0x538:
    case 0x53d:
    case 0x53f: case 0x540: case 0x541: case 0x542: case 0x543: case 0x544:
        return true;
    }
    if (t->kind == KIND_INTRIN && (Intrin_attrs[t->intrinNum].attrs & 0x400000))
        return true;
    return false;
}

template <int Site> static __forceinline void RebuildSrcInPlace(Tuple *parent, Tuple *s, Tuple *&leaf)
{
    if (HAS_DEF(s)) {
        leaf = OptRebuildTuples(DefOf(s));
        if (IS_LEAF(leaf)) {
            if (!TupleType::EquivType(s->type, leaf->type))
                OptChangeSrcType(leaf, s->type);
            Tuple::ReplaceSrc(parent, s, leaf);
        }
    } else if (IS_MEM(s)) {
        if ((s->src && HAS_DEF(s->src)) ||
            (s->dst && HAS_DEF(s->dst))) {
            if (s->dst && HAS_DEF(s->dst)) {
                leaf = OptRebuildTuples(DefOf(s->dst));
                if (IS_LEAF(leaf)) {
                    Tuple::Free(s->dst);
                    s->dst = leaf;
                    Tuple::AppendSrcMemRefRegs(parent, s);
                }
            }
            if (s->src && HAS_DEF(s->src)) {
                leaf = OptRebuildTuples(DefOf(s->src));
                if (IS_LEAF(leaf)) {
                    Tuple::Free(s->src);
                    s->src = leaf;
                    Tuple::AppendSrcMemRefRegs(parent, s);
                }
            }
        }
    }
}

// OptRebuildSrc (src/optimize/rebuild_src.cpp), which the profile inlined into the loop over the operands.
static __forceinline Tuple *OptRebuildSrcInline(Tuple *s)
{
    if (IS_LEAF(s)) {
        s->operandFlags &= ~0x40;
        if (HAS_DEF(s)) {
            OptRebuildTuples(DefOf(s));
        } else if (IS_MEM(s) &&
                   ((s->src && HAS_DEF(s->src)) ||
                    (s->dst && HAS_DEF(s->dst)))) {
            if (s->dst && HAS_DEF(s->dst))
                OptRebuildTuples(DefOf(s->dst));
            if (s->src && HAS_DEF(s->src))
                OptRebuildTuples(DefOf(s->src));
        }
    } else {
        s = OptRebuildTuples(s);
        if (s->flags & TUPLE_IS_INSTR)
            s = s->dst;
    }
    return s;
}

// @ 0x100a9020 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,262,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,79,112,113,114,115,116,155,156,157,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,86,87,210,88,89,90,91,208,209,92,93,94,95,96,97,98,99,100,80,81,82,83,84,85,108,109,160,161,162,207,110,111,249,250,134,174,172,173,135,136,137,138,139,140,175,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,141,142,143,144,145,146,147,191,192,193,194,195,196,197,198,199,200,201,202,203,204,205,206,148,101,102,103,104,105,106,107,158,159,123,117,118,119,120,121,122,271,153,154,124,125,126,170,171,260,261,127,128,129,130,131,132,133,152,330,331,149,150,151,252,253,165,166,167,168,169,243,244,211,212,213,214,215,163,164,267,268,269,216,217,218,219,246,247,233,231,232,234,235,236,237,238,239,240,241,242,225,226,227,228,229,230,220,221,222,223,224,248,245,251,254,257,270,258,259,263,264,265,255,256,266,272/273,274,275,276,277,278,279,280,281,282,283,284,285,286,287,288,289,290,291,292,293,294,295,296,297,298,299,300,301,302,303,304,305,306,307,308,309,310,311,312,313,314,315,316,317,318,319,320,321,322,323,324,325,326,327,328,329,332,333,334,335,336,337,338,339,340,341,342,343,344,345,346,347,348,349,350,351,352,353,354,355,356,357,358,359,360,361,362,363,364,365,366,367,368,369,370,371,372,373; lines docs/forced/100a9020.txt
Tuple *__fastcall OptRebuildTuples(Tuple *t)
{
    Tuple *leaf;                    // the leaf in hand; RdrAddCvts changes it through its address
    if (t->mode == 1) {
        t->mode = 0;
        int foundMem = 0;
        Tuple *p;
        for (p = t->dst; p; p = p->next) {
            if (IS_MEM(p)) {
                p->operandFlags &= ~0x8000;
                foundMem = 1;
            }
        }
        for (p = t->src; p; p = p->next) {
            if (IS_MEM(p)) {
                p->operandFlags &= ~0x8000;
                foundMem = 1;
            }
        }
        if (foundMem)
            Tuple::AppendSrcInstrMemRefRegs(t);

        if (ShouldReverseArgs<0>(t))
            t->src = ReverseListInline<0>(t->src);

        // Of two commutative operands the heavier one is rebuilt first.
        Tuple *s1;
        if (IsCommutativeForRebuild<0>(t, t->opcode) &&
            OptCmpHashVal(s1 = t->src, s1->next) > 0 &&
            t->type.BaseType() != 5) {
            Tuple *s2 = s1->next;
            RebuildSrcInPlace<0>(t, s2, leaf);
            RebuildSrcInPlace<1>(t, s1, leaf);
        } else {
            Tuple *next;
            for (Tuple *s = t->src; s; s = next) {
                next = s->next;
                if (HAS_DEF(s)) {
                    leaf = OptRebuildTuples(DefOf(s));
                    if (IS_LEAF(leaf)) {
                        if (!TupleType::EquivType(s->type, leaf->type))
                            OptChangeSrcType(leaf, s->type);
                        Tuple::ReplaceSrc(t, s, leaf);
                    }
                }
            }
        }

        if (ShouldReverseArgs<1>(t))
            t->src = ReverseListInline<1>(t->src);

        InsertBeforeInline(State()->insertPoint, t);
        return t;
    }

    t->mode = 0;
    Tuple *origDst = t->dst;
    Tuple *otherDst = origDst->next;
    origDst->operandFlags &= ~0x40;
    if (otherDst) {
        otherDst->operandFlags &= ~0x40;
        origDst->next = 0;
    } else {
        otherDst = 0;
    }

    leaf = MakeTmpRegTuple(origDst->type);
    t->dst = UseLeafInline(leaf);
    SetDef<0>(t->dst->sym, t);

    unsigned long origOpcode = t->opcode;
    // How many operands the operator takes before a further one needs an instruction of its own.
    int splitAt;
    if (origOpcode == OPINTRINSIC) {
        splitAt = 0;
        for (leaf = t->src; leaf; leaf = leaf->next)
            ++splitAt;
    } else if (origOpcode == OPQUESTION) {
        if (NextOf(t->src->next->next) && KindOf(NextOf(t->src->next->next)) == 7)
            splitAt = 5;
        else
            splitAt = 3;
    } else {
        switch (origOpcode) {
        case 0x50d: case 0x50f: case 0x510: case 0x512: case 0x513:
        case 0x514: case 0x515: case 0x516: case 0x517: case 0x518:
        case 0x519: case 0x51c: case 0x51d: case 0x524: case 0x525:
        case 0x528: case 0x547: case 0x550: case 0x58e:
            splitAt = 1;
            break;
        default:
            splitAt = 2;
            break;
        }
    }

    Tuple *srcList = t->src;
    int idx = 0;
    t->src = 0;

    Tuple *cur;                     // the instruction being built: t itself, or a further one for an operand too many
    if (IsCommutativeForRebuild<1>(t, t->opcode) &&
        IsLighter(srcList, srcList->next) &&
        t->type.BaseType() != 5) {
        cur = t;
        Tuple *s2 = OptRebuildSrc(NextRef(srcList));
        Tuple *s1 = OptRebuildSrc(srcList);
        s1->next = 0;
        s2->next = 0;
        Tuple::AppendSrc(cur, s1);
        Tuple::AppendSrc(cur, s2);
    } else {
        cur = t;
        Tuple *next;
        for (Tuple *s = srcList; s; s = next) {
            next = s->next;
            s->next = 0;
            if (idx == splitAt) {
                Tuple::AttachInstrMemRefRegs(cur);
                Tuple::InsertBefore(tls_0.state.insertPoint, cur);
            }
            leaf = OptRebuildSrcInline(s);
            if (idx == splitAt) {
                cur = Tuple::MakeTmpBinary(origOpcode, t->type, cur->dst, leaf, 0, 0);
                Tuple::CopyDebugTags(cur, t);
                idx = 2;
            } else if (origOpcode == OPCONVERT) {
                unsigned short line = cur->line;
                cur = RdrAddCvts(&leaf, cur->type, &InsertPoint()->prev);
                if (cur)
                    cur->field_25 = t->field_25;
                Tuple::Free(t);
                if (cur) {
                    if (cur != DefOf(leaf)) {
                        Tuple::AttachInstrMemRefRegs(cur);
                        cur = DefOf(leaf);
                    }
                } else {
                    if (HAS_DEF(leaf) && GetKindMask(origDst, 6) && origDst->get_sym()->def) {
                        Tuple *def = DefOf(leaf);
                        if (!(leaf->operandFlags & 0x40))
                            Tuple::Free(leaf);
                        leaf = Tuple::Copy(origDst, MP_HEAP);
                        OptChangeDstType(leaf, def->type);
                        origDst->reg = leaf->reg;
                        SymFree(def->dst->sym->base);
                        Tuple::ReplaceDst(def, def->dst, leaf);
                        SetDef<2>(leaf->sym, def);
                        return origDst;
                    }
                    cur = Tuple::MakeTmpUnary(OPASSIGN, leaf->type, leaf, 0, 0);
                }
                ++idx;
                cur->line = line;
                Tuple::Unlink(cur);
                Tuple::DetachInstrMemRefRegs(cur);
            } else {
                AppendSrcInline(cur, leaf);
                ++idx;
            }
        }
    }

    // The temporary has served: SymFree and Tuple::ReplaceDst, as the profile inlined them here.
    tagSYM *s = cur->dst->sym->base;
    tagSYMBOL *symbol = s->symbol;
    unsigned char kind = s->kind;
    if (symbol)
        SSSetBESym(symbol, 0);
    do {
        unsigned long number = s->number;
        tagSYM *next = s->part;
        s->kind = 16;
        switch (kind) {
        case 3:
            s->freeNext = tls_0.state.symtab->freeTemps;
            tls_0.state.symtab->freeTemps = s;
            break;
        case 4:
        case 5:
            SbvClrBit(tls_0.state.symtab->frameKeys, number);
            s->freeNext = tls_0.state.symtab->freeFrame;
            tls_0.state.symtab->freeFrame = s;
            break;
        case 7:
        case 8:
            SbvClrBit(tls_0.state.symtab->globalKeys, number);
            SbvClrBit(tls_0.state.symtab->field_48, number);
            s->freeNext = tls_0.state.symtab->freeGlobals;
            tls_0.state.symtab->freeGlobals = s;
            break;
        case 9:
        case 10:
        case 11:
            s->freeNext = tls_0.state.symtab->freeOther;
            tls_0.state.symtab->freeOther = s;
            break;
        default:
            __assume(0);
        }
        s = next;
    } while (s);

    Tuple *oldDst = cur->dst;
    Tuple *used = Tuple::UseLeaf(origDst);
    used->next = oldDst->next;
    oldDst->next = used;
    Tuple *prev = 0;
    for (Tuple *p = cur->dst; p && p != oldDst; p = p->next)
        prev = p;
    if (prev)
        prev->next = oldDst->next;
    else
        cur->dst = oldDst->next;
    oldDst->next = 0;
    if (IS_LEAF(oldDst))
        oldDst->operandFlags &= ~0x40;
    if (IS_MEM(oldDst))
        Tuple::UnlinkMemRefRegs(cur, oldDst);
    if (IS_MEM(used) && !(used->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(cur, used);
    // GCSetPtrRefTuple: a tuple whose operands hold references to the garbage collector's heap is marked.
    switch (cur->opcode) {
    case 0x32:
    case 0x53d:
        if (IS_REG(cur->src) && (cur->src->sym->flags & 0x40))
            cur->set_isGcPtrRef(1);
        break;
    case OPASSIGN:
    case OPLOAD:
        if (IS_REG(cur->src) && (cur->src->sym->flags & 0x40))
            cur->set_isGcPtrRef(1);
        if (cur->src->flags & 0x80)
            cur->set_isGcPtrRef(1);
        // fall through
    case OPCALL:
    case OPINTRINSIC:
        if (IS_REG(cur->dst)) {
            if (cur->flags & 0x80)
                cur->dst->sym->flags |= 0x40;
            if (cur->dst->sym->flags & 0x40)
                cur->set_isGcPtrRef(1);
        }
        break;
    }
    Tuple::Free(oldDst);

    if (HAS_DEF(origDst)) {
        SetDef<1>(origDst->sym, cur);
    } else if (IS_MEM(origDst)) {
        if (origDst->src && HAS_DEF(origDst->src)) {
            OptRebuildSrc(origDst);
            origDst->operandFlags |= 0x40;
        } else if (origDst->dst && HAS_DEF(origDst->dst)) {
            OptRebuildSrc(origDst);
            origDst->operandFlags |= 0x40;
        }
    }

    if (otherDst)
        Tuple::AppendDst(cur, otherDst);

    AttachInstrMemRefRegsInline(cur);

    if ((cur->opcode == OPASSIGN || cur->opcode == 0x525 ||
         (cur->opcode && cur->opcode < OPCOUNT && MscIsTupCopy(cur, 1))) &&
        !Tuple::CmpLeafs(cur->src, cur->dst) &&
        !Tuple::QuerySideEffectHelper(cur, 1)) {
        Tuple::Free(cur);
        cur = Tuple::MakeExcept(OPNOP, g_103e8204);
    }

    InsertBeforeInline(tls_0.state.insertPoint, cur);
    return cur;
}
