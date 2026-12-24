// The SSA peephole that turns a VINSERT128 of a value into its own upper half into a broadcast from memory.
struct tagSYM {
    char pad_0[8];
    unsigned char kind;             // 8
    char pad_9[0x17];
    unsigned number;                // 0x20
};
struct tagBLOCK;

enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };
class TupleType {
public:
    unsigned bits;                  // bits 0..11: the size, 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN); }
    TyBaseType Base() const { return (TyBaseType)(bits >> 12 & 0x1f); }
    // The __assume keeps the shift and the mask together.
    TyBaseType CheckedBase() const { unsigned base = bits >> 12 & 0x1f; __assume(base < 32); return (TyBaseType)base; }
    unsigned short Size() const { return bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char pad_d[3];
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14: the SSA definition number above two flag bits
    union { Tuple *prev; Tuple *ud_link; };     // 0x18
    unsigned operandFlags;          // 0x1c
    char pad_20[8];
    union { tagSYM *reg; __int64 value; };      // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
};

struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    void *list;
};
struct ThreadState {
    char field_8[0x114cc - 8];
    SsaDefUses *defUses;            // by SSA definition number
};
extern __declspec(thread) ThreadState tls_8;
extern const unsigned long RegAttrib[];
extern const TupleType g_103fa2b4;

Tuple *PpSsaFindDef(Tuple *use, Tuple **definition);
Tuple *PpSsaDefInRange(Tuple *first, Tuple *last, Tuple *leaf);
void PpSsaTupAppendSrc(Tuple *t, Tuple *src);
void PpSsaTupRemoveSrc(Tuple *t, Tuple *src);
unsigned long MapOpcode(unsigned long opcode);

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

static __forceinline unsigned UseCount(Tuple *def)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->defUses[def->field_14 >> 2].count;
}

static __forceinline __int64 IntValue(Tuple *leaf) { __assume(leaf != 0); return leaf->value; }
static __forceinline bool IsMemory(Tuple *leaf) { return leaf->kind == 6 || leaf->kind == 2; }

// @ 0x1021fda0 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad; reg t1567 ecx
int PpSsaVINSERT128(Tuple *t, Tuple **out)
{
    Tuple *leaf = t->src;
    Tuple *other = leaf->next;
    if (other->next->value != 1)
        return 0;
    Tuple *link = SsaDef(leaf);
    if (!link || !IsPhysReg(leaf))
        return 0;
    if (!SsaDef(other) || !IsPhysReg(other) || link != other->ud_link)
        return 0;

    Tuple *definition;
    Tuple *def = PpSsaFindDef(leaf, &definition);
    unsigned size;
    switch (def->opcode) {
    case 0x13f:
    case 0x329:
        leaf = def->src;
        if (!IsMemory(leaf)) {
            Tuple *inner = SsaDef(leaf);
            if (!inner || !IsPhysReg(leaf) || UseCount(inner) != 1)
                return 0;
            def = PpSsaFindDef(leaf, &definition);
            if (def->opcode != 0x154 && def->opcode != 0x33e)
                return 0;
            leaf = def->src;
        }
        size = 8;
        break;

    case 0x28c:
    case 0x28d:
    case 0x3d5:
    case 0x3d6:
        if (IntValue(def->src->next->next) != 0)
            return 0;
        // fall through
    case 0x1fb:
    case 0x2aa:
    case 0x3ca:
    case 0x3e6:
        leaf = def->src;
        other = leaf->next;
        link = SsaDef(leaf);
        if (!link || !IsPhysReg(leaf))
            return 0;
        if (!SsaDef(other) || !IsPhysReg(other) || link != other->ud_link)
            return 0;
        if (UseCount(link) != 2)
            return 0;
        def = PpSsaFindDef(leaf, &definition);
        switch (def->opcode) {
        case 0x13e:
        case 0x151:
        case 0x154:
        case 0x159:
        case 0x328:
        case 0x33c:
        case 0x33e:
        case 0x342:
            break;
        default:
            return 0;
        }
        leaf = def->src;
        if (TupleType::EquivType(t->type, g_103fa2b4) || t->type.Base() == 0xc && t->type.Size() <= 0x10)
            size = 4;
        else
            size = 8;
        break;

    case 0x1de:
    case 0x3ab:
        leaf = def->src;
        if (IntValue(leaf->next) != 0)
            return 0;
        if (!IsMemory(leaf)) {
            Tuple *inner = SsaDef(leaf);
            if (!inner || !IsPhysReg(leaf) || UseCount(inner) != 1)
                return 0;
            def = PpSsaFindDef(leaf, &definition);
            if (def->opcode != 0x13e && def->opcode != 0x328)
                return 0;
            leaf = def->src;
        }
        size = 4;
        break;

    default:
        return 0;
    }

    if (!IsMemory(leaf) || (leaf->operandFlags & 0x100))
        return 0;
    if (PpSsaDefInRange(def->next, t->prev, leaf))
        return 0;
    if (t->opcode == 0x4c3)
        t->opcode = MapOpcode(size == 4 ? 0x4c7 : 0x4c8);
    else
        t->opcode = MapOpcode(size == 4 ? 0x2ec : 0x2eb);
    Tuple::ChangeLeafType(leaf, TupleType(t->type.CheckedBase(), size));
    PpSsaTupAppendSrc(t, leaf);
    PpSsaTupRemoveSrc(t, t->src);
    PpSsaTupRemoveSrc(t, t->src);
    PpSsaTupRemoveSrc(t, t->src);
    *out = t->next;
    return 1;
}
