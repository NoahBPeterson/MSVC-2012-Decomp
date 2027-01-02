// build: ltcg
// Replace a load by the register whose store reaches it: `store [m], r; ...; use [m]` becomes `use r`.
#include "context.h"
// The original calls the TupleType constructor out of line.
#define TUPLETYPE_MAKE __declspec(noinline)
#include "symbol.h"
enum TyBaseType { TYBASE_FLOAT = 5 };
enum tagMEMPOOL { POOL_0 = 0 };

extern const TupleType g_103e7370, g_103e736c, g_103e7368;     // the 16-byte vector types

struct SSAUSE {
    int field_0;
    Tuple *instr;
};

struct SsaDefUses {
    unsigned count;
    int field_4;
    SSAUSE *uses;
};

extern const unsigned long RegAttrib[];

int PpSsaIndir1Covers2(Tuple *, Tuple *);
int MscCanReplaceMemWithReg(Tuple *, Tuple *, tagSYM *, int);
int MscCanResizeRegisterToSize(tagSYM *, unsigned);
int PpSsaTupDominatesIndir(Tuple *, Tuple *, unsigned long, Tuple *);
int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
void PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);

// The accessors stay calls; the link sees that they keep ecx.
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }
__declspec(noinline) TupleType &Tuple::get_tupleType() { return type; }
__declspec(noinline) unsigned short Tuple::get_tupleTypeSize() { return type.bits & 0xfff; }
__declspec(noinline) TyBaseType Tuple::get_tupleTypeBaseType() { return (TyBaseType)(type.bits & 0x1f000); }

static __forceinline int KindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char KindOf(Tuple *leaf) { unsigned char v = leaf->kind; __assume(leaf != 0); return v; }
static __forceinline tagSYM *RegOf(Tuple *leaf) { tagSYM *v = leaf->reg; __assume(leaf != 0); return v; }
static __forceinline int IsPhysReg(Tuple *leaf)
{
    if (KindOf(leaf) != 1)
        return 0;
    tagSYM *reg = RegOf(leaf);
    return reg && reg->kind == 1;
}

// The definition an SSA leaf refers to; none for a register that takes no part in SSA.
static __forceinline Tuple *SsaDef(Tuple *leaf)
{
    if (!KindIn(KindOf(leaf), 6) && !KindIn(KindOf(leaf), 0x60))
        return 0;
    if (IsPhysReg(leaf) && (RegAttrib[RegOf(leaf)->number] & 4))
        return 0;
    return leaf->ud_link;
}

// The same for the source of a statement, read from the statement each time.
static __forceinline Tuple *SsaDefOfSource(Tuple *t)
{
    if (!KindIn(KindOf(t->src), 6)) {
        if (!KindIn(KindOf(t->src), 0x60))
            return 0;
    }
    if (IsPhysReg(t->src) && (RegAttrib[RegOf(t->src)->number] & 4))
        return 0;
    return t->src->ud_link;
}

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

static __forceinline int IsFloat(const TupleType &type)
{
    unsigned bits = type.bits;
    __assume(&type != 0);
    return (bits & 0x1f000) == 0x5000;
}

static __forceinline unsigned short SizeOf(const TupleType &type) { return (unsigned short)type.bits & 0xfff; }

static __forceinline unsigned ByteSize(Tuple *t) { return (unsigned short)t->type.bits & 0xfff; }

static __forceinline int IsVector(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c)
        || TupleType::EquivType(type, g_103e7368))
        return 1;
    unsigned base = type.Base();
    return base == 12 && SizeOf(type) <= 16 || base == 13 && SizeOf(type) <= 16 || base == 14 && SizeOf(type) <= 16;
}

// The same with the comparisons in place, as the original has it for the load.
static __forceinline int IsVectorInline(const TupleType &type)
{
    unsigned bits = type.bits;
    if (bits == g_103e7370.bits || bits == g_103e736c.bits || bits == g_103e7368.bits)
        return 1;
    unsigned base = (bits >> 12) & 0x1f;
    return base == 12 && SizeOf(type) <= 16 || base == 13 && SizeOf(type) <= 16 || base == 14 && SizeOf(type) <= 16;
}

// Whether two memory operands name the same place, apart from their registers.
static __forceinline int SameAddress(Tuple *a, Tuple *b)
{
    if (!(a->indirectSym && b->indirectSym && a->indirectSym->root == b->indirectSym->root || !a->indirectSym && !b->indirectSym))
        return 0;
    int first = a->indirectSym ? a->indirectSym->offset : 0;
    int second = b->indirectSym ? b->indirectSym->offset : 0;
    int secondOffset = b->offset;
    int firstOffset = a->offset;
    if (firstOffset + first != second + secondOffset)
        return 0;
    return 1;
}

// @ 0x100730b0 forced 0,1,3,4,5,6,7,8,9,10,12,13,14,15,16,17,18,29,30,31,32,33,34,35,82,84,85,86,87,89,90,36,37,38,39,40,41,42,43,45,47,49,51,52,53,54,56,58,60,62,63,83,64,68,69,71,72,74,75,76,77,78,79,80,81,88,19,21,22,23,24,25,26,27,28,65,66,70,73,55,61,44,50,57,48,59,46/2,11,20,67; conv ?PpSsaTupDominatesIndir@@YIHPAVTuple@@0K0@Z dead=2; reg _first$1 edi; reg _mem$1 eax; reg _mem$1#2 eax; reg _firstOffset$1 edx; reg _second$1 ecx; reg t1250 eax; corder $T11324 < tv1272; reg t1241#4 edx; order 32 3 < 1
int PpSsaIndirStore(Tuple *t, Tuple **out)
{
    if (KindOf(t->src) != 1 || !SsaDefOfSource(t))
        return 0;
    Tuple *mem = t->dst;
    if (mem->flags_1c & 0x2100)
        return 0;
    Tuple *base = mem->base;
    Tuple *index = mem->index;
    Tuple *leaf = 0;
    if (base && SsaDef(base))
        leaf = base;
    // The register with fewer uses gives the shorter list to look through.
    if (index && SsaDef(index)
        && (!leaf || State()->uses[leaf->field_14_u32 >> 2].count > State()->uses[index->field_14_u32 >> 2].count))
        leaf = index;
    if (!leaf)
        return 0;

    Tuple *def = leaf->ud_link;
    unsigned number = def->field_14_u32 >> 2;
    unsigned size = ByteSize(t);
    if (State()->uses[number].count > 0x100)
        return 0;
    for (unsigned i = 0; i < State()->uses[number].count; ++i) {
        Tuple *use = State()->uses[number].uses[i].instr;
        if (use == t)
            continue;
        for (Tuple *load = use->src; load; load = load->next) {
            if (load->kind != 6 || (load->flags_1c & 0x100))
                continue;
            if (use->get_kind() != 0xc || ByteSize(use) > size)
                continue;
            int isFloat = IsFloat(use->get_tupleType());
            if (isFloat != IsFloat(t->get_tupleType()))
                continue;
            if (IsVectorInline(load->type) != IsVector(t->src->get_tupleType()))
                continue;
            if (!PpSsaIndir1Covers2(mem, load) || !SameAddress(load, mem))
                continue;
            isFloat = IsFloat(load->type);
            if (isFloat != IsFloat(mem->get_tupleType()))
                continue;
            if (!MscCanReplaceMemWithReg(use, load, 0, 1)
                || !MscCanResizeRegisterToSize(t->src->reg, ByteSize(load))
                || !PpSsaTupDominatesIndir(t, use, 0, mem)
                || !PpCanPropagateForward(mem, t, use)
                || !PpCanPropagateForward(t->src, t, use))
                continue;
            // Built and not used; the original calls the constructor too.
            TupleType(load->get_tupleTypeBaseType(), load->get_tupleTypeSize());
            PpSsaTupReplaceSrc(use, load, Tuple::Copy(t->src, POOL_0));
            *out = t;
            return 1;
        }
    }
    return 0;
}
