// Folds a lea into the instruction that adds a constant to its result, turns it into an add or a mov, or moves its
// address into the instructions that use the result.
// The declarations are its own and not those of immediates_b263.h: TupleType's constructors are always inlined here,
// and two callees stand below with their bodies.

enum tagMEMPOOL { MP_DEFAULT };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };

struct tagSYM {
    char field_0[8];
    unsigned char kind;                          // 0x08
    char field_9[3];
    tagSYM *base;                                // 0x0c: the full register
    char field_10[0x10];
    unsigned number;                             // 0x20
    long size, offset;                           // 0x24, 0x28
    char field_2c[0x38];
};

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN); }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    __forceinline TyBaseType Base() const { return (TyBaseType)(bits >> 12 & 0x1f); }
    static bool EquivType(const TupleType &, const TupleType &);
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                 // 0x04
    unsigned opcode;                             // 0x08
    unsigned char kind;                          // 0x0c
    char field_d[3];
    TupleType type;                              // 0x10
    unsigned ssaKind : 2;                        // 0x14
    unsigned ssa : 30;                           // the SSA definition number
    union { Tuple *def; Tuple *prev; };          // 0x18
    union {
        struct { unsigned scale : 4; unsigned field_1c : 3; unsigned isMemRefReg : 1; };
        unsigned flags;                          // 0x1c
    };
    int field_20;
    tagSYM *sym;                                 // 0x24
    union {
        __int64 value;                           // 0x28: of an integer constant
        struct { tagSYM *reg; tagSYM *symbol; };
        struct { unsigned low; long high; };
    };
    Tuple *src;                                  // 0x30
    Tuple *dst;                                  // 0x34
    long offset;                                 // 0x38: of an address

    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *FindMemRef(Tuple *, Tuple *, Tuple **);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *UnlinkDst(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *PrependSrc(Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *InsertAfterLeaf(Tuple *, Tuple *, Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void SwapSrcs(Tuple *);
    void set_ssa_DefNo(unsigned);
};

struct SsaUse { Tuple **link; Tuple *instr; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
struct TargetOptions { char field_0[0x398]; unsigned char flags; };

struct ThreadState {
    char field_0[0x850];
    TargetOptions *options;                      // 0x850
    char field_854[0xdd08 - 0x854];
    int field_dd08;                              // 0xdd08
    char field_dd0c[0x113f4 - 0xdd0c];
    tagSYM *regs;                                // 0x113f4: the physical registers
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *uses;                            // 0x114cc: the uses of each SSA definition
    char field_114d0[0x115ac - 0x114d0];
    int field_115ac;                             // 0x115ac
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];

enum { REG_FLAGS = 0x161 };

unsigned long MapOpcode(unsigned long);
int PpCcLiveAtTuple(Tuple *);
int PpSsaIsAGUOperationCandidate(Tuple *);
int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
void PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
void PpSsaTupAppendSrc(Tuple *, Tuple *);
void PpSsaTupRemove(Tuple *);
void PpAddCcDst(Tuple *);
void PpSsaRetypeReg(Tuple *, TupleType);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
tagSYM *RegGetSubReg(tagSYM *, int, int);
unsigned MdmDefCost(Tuple *);
unsigned MdmOprEncodeCost(Tuple *);

// Accessors: the original reads the member again at each use (docs/codegen.md, "Reading fields").
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}

// Accessors that look superfluous give the original's loads: c2 keeps the value apart from other reads of the member.
static __forceinline unsigned char KindOf(Tuple *t)
{
    return t->kind;
}

static __forceinline bool IsIntConst(Tuple *t)
{
    return KindOf(t) == 7;
}

// Whether a leaf is a physical register.
static __forceinline bool IsReg(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->kind == 1;
}

// Two returns keep the masks as values (docs/codegen.md, a kind test).
static __forceinline int MemRefKind(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// The uses of an SSA definition: the instruction of the first one; the place that points at the operand of use i, and
// the instruction of use i. The original reads the table again for each of the last two, hence the barriers.
static __forceinline Tuple *FirstUse(unsigned id)
{
    SsaDefUses *u = &tls_0.uses[id];
    __assume(u != 0);
    return u->list[0].instr;
}

static __forceinline Tuple **LinkOf(unsigned id, unsigned i)
{
    _ReadWriteBarrier();
    SsaDefUses *u = &tls_0.uses[id];
    __assume(u != 0);
    return u->list[i].link;
}

static __forceinline Tuple *InstrOf(unsigned id, unsigned i)
{
    _ReadWriteBarrier();
    SsaDefUses *u = &tls_0.uses[id];
    __assume(u != 0);
    return u->list[i].instr;
}

// The operand through which an instruction writes the flags.
static __forceinline Tuple *FlagsOf(Tuple *instr)
{
    return Tuple::FindDstRegInterf(instr, &tls_0.regs[REG_FLAGS]);
}

// The proven bodies of SbvTestBit (src/bitvect/sets.cpp, 0x100d3900) and Tuple::FindDstRegInterf
// (src/tuple/register_search.cpp, 0x100dea50), kept as calls: the whole-program link knew that they write no memory.
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV { tagSBV *head; };

static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline bool Overlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

__declspec(noinline) Tuple *Tuple::FindDstRegInterf(Tuple *instr, tagSYM *sym)
{
    tagSYM *base = sym->base;
    Tuple *p;
    for (p = instr->dst; p; p = p->next) {
        if (p->kind == 1) {
            tagSYM *reg = p->reg;
            if (reg && reg->base == base && Overlaps(reg, sym))
                break;
        } else if (p->kind == 10 && SbvTestBit((tagBV *)p->sym, base->number)) {
            break;
        }
    }
    return p;
}

// The next operand is read through its address where the original loads the first operand once more.
static __forceinline Tuple **NextLink(Tuple *t)
{
    return &t->next;
}

static __forceinline unsigned OpOf(Tuple *t)
{
    __assume(t != 0);
    return t->opcode;
}

// The tests of the kind of an operand once more, on the kind itself. The two types of the kind keep c2 from sharing the
// shift between the tests, which the original does not do either.
static __forceinline int IsLeafKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemRefKind(signed char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// The same test in the spelling that c2 does not share with the one above: the original shifts again.
static __forceinline int IsMemRefKindToo(signed char kind)
{
    int mask = 0x60 & (1 << (unsigned short)kind);
    if (!mask)
        return 0;
    return mask;
}

// Whether the SSA form knows the definition of an operand.
static __forceinline bool IsDefined(Tuple *t)
{
    if (!IsLeafKind(t->kind) && !IsMemRefKindToo(t->kind))
        return false;
    if (IsReg(t) && (RegAttrib[t->reg->number] & 4))
        return false;
    if (!t->def)
        return false;
    return true;
}

// Gives a register operand its old width again.
static __forceinline void NarrowReg(Tuple *leaf, TupleType type)
{
    leaf->reg = RegGetSubReg(&tls_0.regs[leaf->reg->base->number], type.Size() * 8, 0);
}

static __forceinline void SetDef(Tuple *leaf, Tuple *def)
{
    leaf->ssaKind = 0;
    leaf->set_ssa_DefNo(0);
    leaf->def = def;
}

// Whether the lea writes the register that it reads through this operand. The constant comes first in the size test,
// and the number has a variable of its own, for the order of the operands in the original's compares.
static __forceinline bool WritesReg(Tuple *t, Tuple *dst, tagSYM *r)
{
    unsigned full = r->base->number;
    tagSYM *reg = dst->reg;
    if (reg->number == r->number)
        return true;
    if (4 != t->type.Size())
        return false;
    unsigned number = reg->number;
    return number == RegGetSubReg(&tls_0.regs[full], 32, 0)->number;
}

// The original tests the halves one after the other.
static __forceinline bool IsZero(__int64 v)
{
    union { __int64 whole; struct { unsigned low; long high; }; } value;
    value.whole = v;
    if (value.low)
        return false;
    if (value.high)
        return false;
    return true;
}

// Whether the target wants an address computation to stay a lea.
static __forceinline bool KeepLea(Tuple *t)
{
    return PpSsaIsAGUOperationCandidate(t) && (tls_0.options->flags & 0x40);
}

// IsReg for the base of the address. The __assume after each read gives the kind a value of its own, which the original
// keeps for the tests in IsDefined further down.
static __forceinline unsigned char BaseKind(Tuple *base)
{
    unsigned char kind = base->kind;
    __assume(base != 0);
    return kind;
}

static __forceinline tagSYM *BaseReg(Tuple *base)
{
    tagSYM *reg = base->reg;
    __assume(base != 0);
    return reg;
}

static __forceinline bool IsBaseReg(Tuple *base)
{
    return BaseKind(base) == 1 && BaseReg(base) && BaseReg(base)->kind == 1;
}

// @ 0x1008d760 forced 0,3,4,5,6,14,15,16,38,39,7,8,94,1,2,9,10,11,17,18,19,20,21,22,23,71,72,73,25,26,27,28,29,24,30,31,42,43,44,93,32,33,34,35,36,37,45,48,49,51,52,53,54,184,55,74,75,125,126,127,171,172,173,185~,131,132,133,177,178,78,79,80,113,159,114,115,116,117,161,162,128,129,130,176,174,168,91,92,50,146,147,148,181,90,76,150,154~,186,151,152,153,56,57,58,59,87,88,66,82,83,110,111,112,163,164,84,104,105,101,182,183~,134,135,137,138,139,140,141,142,143,144,145,179,180,191,192,85,86,106,107,108,109,60,62,63,64,69,65,70,67,68,95,96,121,122,98,99,100,123,124,165,166,61,155,158,203,204,205,206,207,209,210,81,160,118,119,120,170,167,77,149~,102,103,46,47,229,169~,89,136,175~,97/12,13,230,190,201,40,41,187,188,189,193,194,195,198,199,200,216,219,220,226,227,221,222,225,223,228,224,217,218,196,197,156,157~,212,213,214,215,208,202,211; speed off; cse L37 off; cse L40 off; cse L43 off; cse L165#8 off; cse L173#5 off; cse L34#2 off; cse L46#2 off; recalc k0 on; cse L95#8 off; cse L108#9 off; cse L112#7 off; cse L108#5 off; reg _use$1#1 edx; reg _type$1#1 edi; reg _ea$1#1 esi; spill _changed$1; prio _t$1 1; prio _baseReg$1 2; reg _useDst$1 ecx; reg _link$1#5 ebx; cse L52#6 off; recalc t2546 off; reg s3055 ecx; reg _total$2 edx; prio _leaf$1 3; prio t2577 4; prio _total$2 5; reg t2577#2 edx; reg t2406 ecx; reg t2407 eax; reg t2551 ecx; reg t2548 ecx; reg t2418 ecx; reg t2537 eax; reg _use$1#2 eax; prio _symbol$1 170; counts entry=1000000000 fill L9#1=9/1 L15#1=9/1 L20#1=9/1 L77#1=9/1 L80#1=9/1 L82#1=9/1 L27#1=1/4 L27#2=1/9 L27#3=1/9 L29#1=9/1 L31#1=9/1 L37#1=9/1 L40#1=1000/1 L43#1=99/1 L54#1=1000/1 L85#1=1/4 L87#1=3/7 L95#1=9/1 L133#1=1000/1 L165#1=1/9 L165#2=99/1 L179#1=4/6 L245#1=3/7 L247#1=1000/1 L255#1=1000/1 v@1=2:1000,4:1000,6:1000,1:1000,3:1000,5:1000,7:1000 L63#1=99/1; order 7 4 < 2; corder _id$1$4081 < _offset$1$4163 < _out$1$4084; csplit _ref$1$4118; order 103 3 < 2; cse L25#7 off; swap 490; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
int PpSsaLea(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (!IsReg(dst))
        return 0;
    _ReadWriteBarrier();                         // the original reads dst's kind again
    if (!IsDefined(dst))
        return 0;
    Tuple *ea = t->src;
    if (!MemRefKind(ea))
        return 0;
    tagSYM *symbol = ea->symbol;
    unsigned id = dst->ssa;
    Tuple *base = ea->src;
    Tuple *index = ea->dst;
    if (!base)
        return 0;
    if (!IsBaseReg(base))
        return 0;
    tagSYM *baseReg = base->reg;
    if (baseReg->number == 5)
        return 0;

    // The only use adds a constant: take that into the address.
    if (tls_0.uses[id].count == 1) {
        Tuple *use = FirstUse(id);
        Tuple *useDst;
        if (use->type.Size() <= t->type.Size() && (useDst = use->dst) != 0 && IsReg(useDst)) {
            __int64 total = ea->offset;
            if (!index || !tls_0.field_115ac || total || symbol) {
                bool folds = false;
                if (OpOf(use) == 3) {
                    Tuple *first = use->src;
                    if (IsIntConst(NextOf(first))) {
                        total += NextOf(first)->value;
                        folds = true;
                    }
                } else if (OpOf(use) == 0xf7) {
                    total += 1;
                    folds = true;
                } else if (OpOf(use) == 0x75) {
                    total -= 1;
                    folds = true;
                } else if (OpOf(use) == 0x29e) {
                    Tuple *first = use->src;
                    if (IsIntConst(NextOf(first))) {
                        total -= NextOf(first)->value;
                        folds = true;
                    }
                }
                if (folds && total >= (int)0x80000000 && total <= 0x7fffffff) {
                    Tuple *flags = FlagsOf(use);
                    if (!flags || !tls_0.uses[flags->ssa].count) {
                        TupleType type = use->type;
                        if (type.Size() < 4)
                            type = TupleType(type.Base(), 4);
                        Tuple::UnlinkDst(use, useDst);
                        Tuple::ReplaceDst(t, dst, useDst);
                        useDst->def = t;
                        PpSsaRetypeReg(useDst, type);
                        Tuple::Remove(use, 0);
                        ea->offset = (long)total;
                        *out = t;
                        if (IsZero(total) && !index && !symbol) {
                            Tuple *copy = Tuple::Copy(base, MP_DEFAULT);
                            PpSsaTupReplaceSrc(t, ea, copy);
                            PpSsaRetypeReg(copy, type);
                            t->type = type;
                            t->opcode = MapOpcode(0x13b);
                        }
                        return 1;
                    }
                }
            }
        }
    }

    if (!IsDefined(base))
        return 0;
    Tuple *baseDef = base->def;
    if (!baseDef)
        return 0;
    if (ea->scale > 0)
        return 0;
    __int64 offset = ea->offset;
    if (!symbol) {
        TupleType type = dst->type;
        if (!index) {
            if (IsZero(offset) && !PpSsaIsAGUOperationCandidate(t)) {
                PpSsaTupReplaceSrc(t, ea, base);
                t->opcode = MapOpcode(0x13b);
                PpSsaRetypeReg(t->src, type);
                *out = t;
                return 1;
            }
            if (WritesReg(t, dst, baseReg) && !PpCcLiveAtTuple(t) && !PpSsaIsAGUOperationCandidate(t)) {
                PpSsaTupReplaceSrc(t, ea, base);
                Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, offset));
                PpAddCcDst(t);
                t->opcode = MapOpcode(3);
                PpSsaRetypeReg(t->src, type);
                *out = t;
                return 1;
            }
        } else {
            if (!IsZero(offset))
                return 0;
            Tuple *copy;
            if (WritesReg(t, dst, baseReg) && !PpCcLiveAtTuple(t) && !KeepLea(t)) {
                copy = Tuple::Copy(index, MP_DEFAULT);
                PpSsaTupReplaceSrc(t, ea, base);
            } else {
                if (!WritesReg(t, dst, index->reg))
                    return 0;
                if (PpCcLiveAtTuple(t))
                    return 0;
                if (KeepLea(t))
                    return 0;
                copy = Tuple::Copy(base, MP_DEFAULT);
                PpSsaTupReplaceSrc(t, ea, index);
            }
            PpSsaTupAppendSrc(t, copy);
            PpAddCcDst(t);
            t->opcode = MapOpcode(3);
            PpSsaRetypeReg(t->src, type);
            PpSsaRetypeReg(*NextLink(t->src), type);
            *out = t;
            return 1;
        }
    } else if (index)
        return 0;

    // Is the lea cheaper than a longer address in each use?
    if (!tls_0.field_dd08 && tls_0.uses[id].count > 1) {
        Tuple *last = 0;
        unsigned added = 0;
        unsigned leaCost = MdmDefCost(t);
        unsigned eaCost = MdmOprEncodeCost(ea);
        for (unsigned i = 0; i < tls_0.uses[id].count; ++i) {
            Tuple **link = LinkOf(id, i);
            Tuple *use = InstrOf(id, i);
            if (use->opcode != 0x529 && use->opcode != 0x52a && last != use) {
                Tuple *leaf = *link;
                if (leaf->isMemRefReg) {
                    Tuple *found;
                    Tuple *ref = Tuple::FindMemRef(use, leaf, &found);
                    if (ref->kind == 2 || ref->kind == 3 || ref->kind == 6 || ref->kind == 5) {
                        unsigned cost = MdmOprEncodeCost(ref);
                        unsigned more;
                        if (eaCost > cost)
                            more = eaCost - cost;
                        else
                            more = 0;
                        added += more;
                    }
                } else
                    added += eaCost;
                if (leaCost <= added)
                    return 0;
                last = use;
            }
        }
    }

    int changed = 0;
    if (tls_0.field_115ac && tls_0.uses[id].count > 5) {
        if ((signed char)offset != (long)offset)
            return 0;
        if (symbol)
            return 0;
    }

    // Whether every use can take the address.
    for (unsigned i = 0; i < tls_0.uses[id].count; ++i) {
        Tuple **link = LinkOf(id, i);
        Tuple *use = InstrOf(id, i);
        Tuple *leaf = *link;
        if (leaf->type.Size() > t->type.Size())
            return 0;
        if (leaf->isMemRefReg) {
            Tuple *found;
            Tuple *ref = Tuple::FindMemRef(use, leaf, &found);
            if (symbol && ref->symbol)
                return 0;
            if (tls_0.field_115ac && use->opcode == 0x114) {
                switch (ea->opcode) {
                case 0x4fe:
                case 0x501:
                    if (ref->opcode == 0x4ff && !ref->offset && !ref->symbol) {
                        if (ea->offset)
                            return 0;
                        if (ea->symbol)
                            return 0;
                    }
                    break;
                case 0x4ff:
                    if (!ea->offset && !ea->symbol) {
                        if (ref->offset)
                            return 0;
                        if (ref->symbol)
                            return 0;
                    }
                    break;
                }
            }
        } else {
            if (use->opcode != 0x13b)
                return 0;
            if (!IsReg(use->dst))
                return 0;
            if (use->type.Size() < 4)
                return 0;
        }
        if (!PpCanPropagateForward(base, t, use))
            return 0;
    }

    for (unsigned i = 0; i < tls_0.uses[id].count;) {
        Tuple **link = LinkOf(id, i);
        Tuple *use = InstrOf(id, i);
        SsaRemoveAllUses(use);
        Tuple *leaf = use->dst;
        int pass = 0;
        for (;;) {
            if (!leaf) {
                if (pass++)
                    break;
                leaf = use->src;
                if (!leaf)
                    break;
            }
            Tuple *next = leaf->next;
            if (IsMemRefKind(leaf->kind)) {
                if (leaf->src && leaf->src->def == dst) {
                    leaf->offset += (long)offset;
                    if (symbol)
                        leaf->symbol = symbol;
                }
                if (leaf->dst && leaf->dst->def == dst) {
                    leaf->offset += (long)(offset << leaf->scale);
                    if (symbol)
                        leaf->symbol = symbol;
                }
            } else if (IsDefined(leaf) && leaf->def == dst) {
                TupleType type = leaf->type;
                if (leaf->isMemRefReg) {
                    Tuple *copy = Tuple::ReplaceSrc(use, leaf, base);
                    if (((unsigned short)copy->type.bits ^ (unsigned short)type.bits) & 0xfff) {
                        Tuple::ChangeLeafType(copy, type);
                        NarrowReg(copy, type);
                    }
                    SetDef(copy, baseDef);
                } else {
                    use->opcode = MapOpcode(0x114);
                    Tuple *ref = Tuple::ReplaceSrc(use, leaf, ea);
                    if (((unsigned short)ref->type.bits ^ (unsigned short)type.bits) & 0xfff) {
                        ref->type.bits ^= (ref->type.bits ^ type.bits) & 0x1ffff;
                        Tuple::ChangeLeafType(ref->src, type);
                        NarrowReg(ref->src, type);
                    }
                    ref->src->ssaKind = 0;
                    ref->src->set_ssa_DefNo(0);
                    ref->src->def = baseDef;
                }
                changed = 1;
            }
            leaf = next;
        }
        SsaAddAllUses(use);
        // Removing the uses may have moved another one into this place.
        if (LinkOf(id, i) == link)
            ++i;
    }
    if (changed) {
        *out = t->next;
        if (!tls_0.uses[id].count)
            PpSsaTupRemove(t);
    }
    return changed;
}
