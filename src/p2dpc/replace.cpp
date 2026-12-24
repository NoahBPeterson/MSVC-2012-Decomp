// build: /Zc:wchar_t-
#include "tuple.h"

struct tagSYM {
    TupleType type;
    unsigned field_4;
    unsigned char kind;
    tagSYM *base;
    unsigned field_10, field_14;
    Tuple *def;
    char field_1c[8];
    unsigned field_24;
    char field_28[0x28];
    unsigned char flags;
};
extern const unsigned long SymExtractOpcode[];
void SymSetSyDef(tagSYM *, Tuple *);
tagSYM *SymKeyToSym(unsigned long);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
__declspec(noreturn) void assert(const unsigned short *, int);
void sub_10236600(Tuple *);
unsigned sub_10234380(Tuple *, Tuple *, Tuple **);
typedef void (__fastcall *Insert)(Tuple *, Tuple *);
extern "C" Tuple *sub_10235210(Tuple *, Tuple *, Tuple *, Insert, Tuple *);

static __forceinline bool HasSymbol(Tuple *t)
{
    return ((1u << t->kind) & 6) != 0;
}

static __forceinline unsigned SymbolMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    __assume(mask <= 6);
    return mask;
}

static __forceinline void UpdateDef(Tuple *dst, Tuple *def)
{
    if (SymbolMask(dst) && dst->sym->def) {
        if (!dst->sym->base->field_10)
            dst->sym->def = def;
        else
            SymSetSyDef(dst->sym, def);
    }
}

// The test for a register or variable leaf. Spelling the mask out twice keeps it a value of its own (`and`, not `test`);
// a local for it does that too, but leaves an unused stack slot.
static __forceinline int LeafMask(Tuple *t)
{
    if ((1 << t->kind) & 6)
        return (1 << t->kind) & 6;
    return 0;
}

static __forceinline tagSYM *SrcSym(Tuple *t)
{
    Tuple *src = t->src;
    __assume(src != 0);
    return src->sym;
}

class PointsToAnalysis {
public:
    union AddrOf {
        struct { unsigned key; long offset; };
        AddrOf();
    };
private:
    static AddrOf GetAddrOf(tagSYM *, const AddrOf *);
    static void ReplaceLGOpmbarg(Tuple *);
    void ReplaceDerefInInstr(Tuple *, AddrOf *);
};

// @ 0x102367c0 forced 0,3,5,6,7,8,9,10,11,12,13,14,4,2,1; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void PointsToAnalysis::ReplaceLGOpmbarg(Tuple *t)
{
    Tuple *operand;
    Tuple *def = Tuple::FindDefSym(t, SrcSym(t), &operand);
    if (def->opcode != 0x50d)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x739);
    if (def->src->kind != 3)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x73a);
    tagSYM *sym = def->src->sym;
    Tuple::Remove(def, 0);
    operand = 0;
    unsigned value = sub_10234380(t, t->src->next, &operand);
    if (operand)
        Tuple::Remove(operand, 0);
    if (!sym->field_24)
        sym->field_24 = value;
    Tuple *dst = t->dst;
    Tuple *replacement = Tuple::MakeUnary(0x510, dst->type, dst, Tuple::MakeDataAddr(0x4fc, sym),
                                          Tuple::InsertBefore, t);
    Tuple *out = replacement->dst;
    if (LeafMask(out) && out->sym->def) {
        // Both update paths read the destination symbol again after the base test.
        tagSYM *volatile &dest = out->sym;
        if (!out->sym->base->field_10) {
            dest->def = replacement;
        } else {
            SymSetSyDef(dest, replacement);
        }
    }
    Tuple::Remove(t, 0);
}

// @ 0x102366b0 forced reg t edi; reg src ecx; prio t first; cwidth a 8; frame align pad
void PointsToAnalysis::ReplaceDerefInInstr(Tuple *t, AddrOf *list)
{
    if (t->opcode != 0x510 && t->opcode != 0x525)
        return;
    Tuple *src = t->src;
    Tuple *deref = t->dst;
    if (deref->kind != 6) {
        if (src->kind != 6)
            return;
        deref = src;
    }
    if (!deref)
        return;
    Tuple *address = deref->src;
    AddrOf a = GetAddrOf(address->sym, list);
    if (!(a.offset | a.key) || (a.key == ~0u && !a.offset))
        return;
    tagSYM *sym = SymKeyToSym(a.key);
    if (sym->flags & 2)
        return;
    unsigned short size = (unsigned short)t->type.bits & 0xfff;
    __assume(size <= 0xfff);
    tagSYM *equiv = SymMakeEquiv(sym, t->type, size, a.offset);
    Tuple *value = Tuple::MakeSym(SymExtractOpcode[sym->kind], t->type, equiv);
    if ((sym->flags & 8) && sym != sym->base)
        sym->base->flags |= 8;
    if (deref == src)
        Tuple::ReplaceAndUnlinkSrc(t, deref, value);
    else
        Tuple::ReplaceAndUnlinkDst(t, deref, value);
    if (HasSymbol(address) && address->sym->def)
        sub_10236600(address->sym->def);
}

struct tagBLOCK { char pad[0x1c]; Tuple *first, *last; };
struct BlockRange { tagBLOCK *first, *last; };
struct tagFUNC {
    char pad[8];
    BlockRange *blocks;
    char field_c[0x3c];
    unsigned lineBase;
    char field_4c[0x98];
    unsigned flags;
};
extern __declspec(thread) unsigned tls_dcbc, tls_dcb0;

static __forceinline void UnlinkDef(Tuple *src)
{
    if (SymbolMask(src) && src->sym->def) {
        Tuple *def = src->sym->def;
        Tuple::RemoveDst(def, def->dst);
    }
}
