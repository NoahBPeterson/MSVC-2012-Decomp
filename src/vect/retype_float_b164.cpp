// build: ltcg /GS
// Vectoriser: computes in single precision what the loop computes in double precision and then shortens.
#include <float.h>

struct tagSYM;
class TupleType {
public:
    union {
        unsigned bits;
        struct { unsigned short size : 12; unsigned short base : 4; };
    };
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};

// A floating-point constant as the back end keeps it.
#pragma pack(push, 4)
struct s_realt {
    double value;
    short precision;
};
#pragma pack(pop)

class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *instr;                   // 0x18: the instruction of a result
    int field_1c;
    int field_20;
    union {
        tagSYM *sym;                // 0x24
        s_realt real;               // 0x24: of a floating-point constant (kind 8)
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;       // 0x48
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static Tuple *UnlinkDst(Tuple *, Tuple *);
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceAndUnlinkDst(Tuple *, Tuple *, Tuple *);
    static void RemoveEx(Tuple *);
};

struct SymStorage {
    char field_0[0x10];
    SymStorage *next;
};

struct tagSYM {
    TupleType type;
    int field_4;
    int field_8;
    SymStorage *storage;            // 0xc
    int field_10;
    int field_14;
    Tuple *definition;              // 0x18
    int field_1c;
    int field_20;
    int size;                       // 0x24
    int offset;                     // 0x28
};

enum ISA_AVAILABILITY { ISA_NONE = 0 };
class VectorOpcodeTable {
public:
    static unsigned long GetOpcode(unsigned short intrinsic);
    bool exists(unsigned long key, TupleType type, int width, ISA_AVAILABILITY &isa) const;
    bool exists(unsigned long key, TupleType type, TupleType type2, int width, ISA_AVAILABILITY &isa) const;
private:
    unsigned short lookup(unsigned long key, TupleType type, TupleType type2, int width, ISA_AVAILABILITY &isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;

unsigned char OptDoubleConstCanMakeSingle(Tuple *, s_realt *);
int OptDoubleConstMakeSingle(Tuple *);
unsigned short OptDemotedIntrinsicNum(Tuple *);
void OptRetypeOp(Tuple *, TupleType);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
void SymSetSyDef(tagSYM *, Tuple *);

extern TupleType g_103f38a0;        // a 4-byte integer (0x1004)
extern TupleType g_103f38c4;        // single precision (0x5004)
extern TupleType g_103f38c8;        // double precision (0x5008)

static __forceinline int IsSingle(Tuple *t)
{
    unsigned same = TupleType::EquivType(t->type, g_103f38c4);
    __assume(t != 0);
    return same;
}
static __forceinline int IsSingleType(TupleType &type)
{
    unsigned same = TupleType::EquivType(type, g_103f38c4);
    __assume(&type != 0);
    return same;
}
static __forceinline int IsDouble(Tuple *t)
{
    unsigned same = TupleType::EquivType(t->type, g_103f38c8);
    __assume(t != 0);
    return same;
}

// The mask is a variable, which keeps the original's `and eax, 6`.
static __forceinline int IsSymKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Reads the definition again at every use, as the original does.
static __forceinline Tuple *Definition(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->definition;
}

// Reads the symbol again at every use, as the original does for the result.
static __forceinline tagSYM *volatile &SymOf(Tuple *leaf)
{
    __assume(leaf != 0);
    return (tagSYM *volatile &)leaf->sym;
}
static __forceinline unsigned short IntrinsicOf(Tuple *t)
{
    unsigned short number = t->intrinNum;
    __assume(t != 0);
    return number;
}
static __forceinline void SetIntrinsic(Tuple *t, unsigned number)
{
    __assume(t != 0);
    t->intrinNum = number;
}

// `convert` shortens a double to a single. When its operand comes from an operation the vectoriser also has for
// singles, and all the operands of that operation are singles made longer or constants, the operation itself is done
// in single precision and the conversions go.
// @ 0x101ea580 forced spill t831; frame align pad; spill use; corder _use$1$3408 < _width$1$3402; reg s504 eax; reg s510 eax
void sub_101ea580(Tuple *convert, int width, ISA_AVAILABILITY &isa)
{
    s_realt real;
    Tuple *from = convert->src;
    if (!IsDouble(from))
        return;
    TupleType &type = convert->type;
    if (!IsSingleType(type))
        return;
    if (!IsSymKind(from->kind) || !Definition(from->sym))
        return;
    Tuple *op = Definition(from->sym);
    switch (op->opcode) {
    case 0x52c:
    case 0x52d:
    case 0x52e:
    case 0x534:
        if (!vectorOpcodeTable.exists(op->opcode, type, width, isa))
            return;
        break;
    case 0x553:
        if (!vectorOpcodeTable.exists(VectorOpcodeTable::GetOpcode(IntrinsicOf(op)), type, width, isa))
            return;
        break;
    default:
        return;
    }

    for (Tuple *s = op->src; s; s = s->next) {
        Tuple *leaf = s;
        if (op->kind == 0x12)
            leaf = s->sym->definition->src;
        unsigned char kind = leaf->kind;
        if (kind == 8 && IsDouble(leaf)) {
            if (!OptDoubleConstCanMakeSingle(leaf, &real))
                return;
        } else {
            if (!IsSymKind(kind) || !Definition(leaf->sym))
                return;
            Tuple *def = Definition(leaf->sym);
            if (def->opcode != 0x514)
                return;
            if (!IsSingle(def->src) && !TupleType::EquivType(def->src->type, g_103f38a0))
                return;
            if (!IsDouble(def->dst))
                return;
        }
    }

    SsaRemoveAllUses(op);
    Tuple *next;
    for (Tuple *s = op->src; s; s = next) {
        next = s->next;
        if (op->kind == 0x12)
            s = s->sym->definition->src;
        if (s->kind == 8 && s->type.size == 8)
            OptDoubleConstMakeSingle(s);
        if (IsSymKind(s->kind) && Definition(s->sym)) {
            Tuple *def = Definition(s->sym);
            if (IsSingle(def->src)) {
                SsaRemoveAllUses(def);
                Tuple *single = def->src;
                Tuple::UnlinkSrc(def, single);
                Tuple *use = op;
                if (op->kind == 0x12) {
                    use = Tuple::FindUse(s->sym->definition, &use);
                    OptRetypeOp(use, g_103f38c4);
                }
                Tuple::ReplaceAndUnlinkSrc(use, s, single);
                Tuple::RemoveEx(def);
                SsaAddAllUses(use);
            } else
                OptRetypeOp(def, g_103f38c4);
        }
    }

    SsaRemoveAllUses(convert);
    Tuple *result = convert->dst;
    Tuple::UnlinkDst(convert, result);
    Tuple::ReplaceAndUnlinkDst(op, op->dst, result);
    op->dst->instr = op;
    Tuple *dst = op->dst;
    if (IsSymKind(dst->kind) && Definition(dst->sym)) {
        if (dst->sym->storage->next == 0)
            SymOf(dst)->definition = op;
        else
            SymSetSyDef(SymOf(dst), op);
    }
    Tuple::RemoveEx(convert);
    OptRetypeOp(op, g_103f38c4);
    if (op->kind == 0x12) {
        for (Tuple *s = op->src; s; s = s->next) {
            OptRetypeOp(s->sym->definition, g_103f38c4);
            s->type = g_103f38c4;
        }
        SetIntrinsic(op, OptDemotedIntrinsicNum(op));
    }
    SsaAddAllUses(op);
}

// The bodies of four callees, which the whole-program link needs here (their markers are in optimize/retype.cpp,
// vect/table.cpp, tuple/findfirstuse.cpp and optimize/subq_100f70c0.cpp). From them it sees that OptRetypeOp leaves edx
// alone, that `exists` does not read `this`, and that the last two write no more than the variable they are given: /GS
// then keeps the cookie, but makes no copy of the parameter `isa` and does not move `real` up to the cookie.
void OptRetypeOp(Tuple *instr, TupleType type)
{
    instr->type = type;
    instr = instr->dst;
    instr->type = type;
    tagSYM *sym = instr->sym;
    sym->type = type;
    sym->size = type.bits & 0xfff;
}

bool VectorOpcodeTable::exists(unsigned long key, TupleType type, int width, ISA_AVAILABILITY &isa) const
{
    return vectorOpcodeTable.exists(key, type, type, width, isa);
}

static __forceinline bool SymsOverlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->storage == b->storage && a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

Tuple *Tuple::FindUse(Tuple *t, Tuple **use)
{
    tagSYM *sym = t->dst->sym;
    Tuple *u;
    for (u = t->next; u; u = u->next) {
        if (u->flags & 1) {
            Tuple *src = u->src;
            for (; src; src = src->next) {
                if (((1 << src->kind) & 6) && SymsOverlap(src->sym, sym))
                    break;
            }
            if (src) {
                if (use)
                    *use = src;
                break;
            }
        } else if (((1 << u->kind) & 0xffe) && ((1 << u->kind) & 6) && SymsOverlap(u->sym, sym)) {
            if (use)
                *use = u;
            u = 0;
            break;
        }
    }
    return u;
}

int _FMrt_r4(const s_realt *, float *);
int _FMr4_rt(const float *, s_realt *);
int _FMrt_r8(const s_realt *, double *);
int _FMr8_rt(const double *, s_realt *);

unsigned char OptDoubleConstCanMakeSingle(Tuple *t, s_realt *out)
{
    if (t->real.value > -FLT_MAX && t->real.value < FLT_MAX) {
        float single;
        s_realt narrowed;
        double widened;
        s_realt roundtrip;
        s_realt real = t->real;
        _FMrt_r4(&real, &single);
        _FMr4_rt(&single, &narrowed);
        _FMrt_r8(&narrowed, &widened);
        _FMr8_rt(&widened, &roundtrip);
        if (real.value == roundtrip.value) {
            *out = narrowed;
            return 1;
        }
    }
    return 0;
}
