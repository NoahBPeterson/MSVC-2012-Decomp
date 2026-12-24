// Fold a two-register add into the addressing modes of all its users.
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *parent;
    char field_10[0x10];
    unsigned number;
    char field_24[0x64 - 0x24];
};

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagBLOCK {
    char field_0[0x20];
    class Tuple *end;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    unsigned ssaKind : 2;
    unsigned ssa : 30;                           // the SSA definition number
    Tuple *def;
    union {
        struct { unsigned field_1c : 7; unsigned isMemRefReg : 1; unsigned scaled : 1; unsigned field_1d : 4; unsigned aligned : 1; };
        unsigned flags;
    };
    char field_20[8];
    union { tagSYM *reg; unsigned field_28; };
    union { tagBLOCK *block; tagSYM *sym; };
    Tuple *src;
    Tuple *dst;
    long displacement;
    unsigned char field_3c;

    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *FindMemRef(Tuple *, Tuple *, Tuple **);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    void set_ssa_DefNo(unsigned);
};

struct SsaUse {
    Tuple **operand;
    Tuple *instruction;
};
struct SsaDefUses {
    unsigned count, capacity;
    SsaUse *list;
};

struct ThreadState {
    char field_0[0x1073c];
    int mode;
    char field_10740[0x113f4 - 0x10740];
    tagSYM *registers;
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *uses;
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];

int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
void PpSsaTupRemove(Tuple *);
tagSYM *RegGetSubReg(tagSYM *, int, int);

// Accessors: the original reads the member again at each use (docs/codegen.md, "Reading fields").
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline Tuple *NextOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->next;
}

static __forceinline tagSYM *RegOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->reg;
}

// Whether a leaf is a physical register.
static __forceinline bool IsReg(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->kind == 1;
}

// Two returns keep the masks as values (docs/codegen.md, a kind test).
static __forceinline int LeafKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int MemRefKind(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IntegerType(TupleType type)
{
    int mask = (1 << (type.bits >> 12 & 0x1f)) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// Whether the SSA form knows the definition of an operand.
static __forceinline bool HasDef(Tuple *t)
{
    if (!LeafKind(t->kind) && !MemRefKind(t->kind))
        return false;
    if (IsReg(t) && (RegAttrib[t->reg->number] & 4))
        return false;
    if (!t->def)
        return false;
    return true;
}

// How many uses an SSA definition has.
static __forceinline unsigned UseCount(unsigned id)
{
    SsaDefUses *uses = tls_0.uses;
    __assume(uses != 0);
    return uses[id].count;
}

// A use of an SSA definition: the place that points at the operand, and the instruction. The table is read again for each.
static __forceinline Tuple **LinkOf(unsigned id, unsigned i)
{
    SsaDefUses *use = *(SsaDefUses *volatile *)&tls_0.uses + id;
    return use->list[i].operand;
}

static __forceinline Tuple *InstrOf(unsigned id, unsigned i)
{
    SsaDefUses *use = *(SsaDefUses *volatile *)&tls_0.uses + id;
    return use->list[i].instruction;
}

static __forceinline unsigned char AlignOf(Tuple *t) { unsigned char a = t->field_3c; _ReadWriteBarrier(); return a; }
static __forceinline void resizeRegister(Tuple *leaf, int width)
{
    leaf->reg = RegGetSubReg(&tls_0.registers[leaf->reg->parent->number], width * 8, 0);
}

static __forceinline void linkUse(Tuple *&operand, Tuple *def)
{
    operand->ssaKind = 0;
    operand->set_ssa_DefNo(0);
    operand->def = def;
}

// @ 0x100e8cb0 open 95% regalloc: with cse L16#7 and L16#6 off, frame align pad and 11 registers forced only two places and the block order differ: the original loads user into esi again at the end of the replacement, ours after the inner loop, and drops one xor eax; a guessed profile makes it worse
int __fastcall PpSsaAddReg(Tuple *t, Tuple **out)
{
    if (tls_0.mode == 1)
        return 0;
    if (UseCount(Tuple::FindDstRegInterf(t, &tls_0.registers[0x161])->ssa))
        return 0;
    Tuple *dst = t->dst;
    if (!IsReg(dst))
        return 0;
    Tuple *src = t->src;
    if (!IsReg(src))
        return 0;
    if (RegOf(dst)->parent != RegOf(src)->parent)
        return 0;
    if (!IsReg(NextOf(src)))
        return 0;
    if (!HasDef(src))
        return 0;
    if (RegOf(dst)->number == 0x15)
        return 0;

    // Validate every use before mutating any operand.
    unsigned id = dst->ssa;
    if (UseCount(id) > 3)
        return 0;
    for (unsigned i = 0; i < UseCount(id); ++i) {
        Tuple **slot = LinkOf(id, i);
        Tuple *user = InstrOf(id, i);
        Tuple *leaf = *slot;
        if (leaf->type.Size() > t->type.Size())
            return 0;
        if (!IntegerType(leaf->type) || !leaf->isMemRefReg)
            return 0;
        Tuple *other;
        Tuple *mem = Tuple::FindMemRef(user, leaf, &other);
        if (mem->dst || mem->sym)
            return 0;
        if (!PpCanPropagateForward(t->src->next, t, user))
            return 0;
    }

    Tuple *baseDef = t->src->def;
    Tuple *indexDef = t->src->next->def;
    Tuple *sum = t->dst;
    for (unsigned i = 0; i < UseCount(id); ) {
        Tuple **slot = LinkOf(id, i);
        Tuple *user = InstrOf(id, i);
        SsaRemoveAllUses(user);
        int pass = 0;
        for (Tuple *mem = user->dst; ; mem = user->src) {
            for (; mem; mem = mem->next) {
                unsigned char kind = mem->kind;
                if (!MemRefKind(kind) || !mem->src || mem->src->def != sum)
                    continue;
                TupleType addressType = mem->src->type;
                tagSYM *sym = mem->sym;
                Tuple *replacement;
                if (kind == 6) {
                    replacement = Tuple::MakeIndir(0x4ff, mem->type, sym, mem->displacement,
                        t->src, t->src->next, mem->field_28, AlignOf(mem));
                    replacement->aligned = mem->aligned;
                    _ReadWriteBarrier();
                    replacement->flags ^= (replacement->flags ^ mem->flags) & 0x100;
                } else {
                    replacement = Tuple::MakeEa(0x4ff, mem->type, sym, mem->displacement,
                        t->src, t->src->next);
                }
                if (replacement->src->type.Size() != addressType.Size()) {
                    Tuple::ChangeLeafType(replacement->src, addressType);
                    resizeRegister(replacement->src, addressType.Size());
                    Tuple::ChangeLeafType(replacement->dst, addressType);
                    resizeRegister(replacement->dst, addressType.Size());
                }
                if (mem == user->dst)
                    mem = Tuple::ReplaceDst(user, mem, replacement);
                else
                    mem = Tuple::ReplaceSrc(user, mem, replacement);
                linkUse(replacement->src, baseDef);
                linkUse(replacement->dst, indexDef);
            }
            if (pass++)
                break;
        }
        SsaAddAllUses(user);
        // Removal may have moved the next use into the current slot.
        if (LinkOf(id, i) == slot)
            ++i;
    }
    *out = t->block->end;
    PpSsaTupRemove(t);
    return 1;
}
