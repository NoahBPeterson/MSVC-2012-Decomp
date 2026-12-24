// build: ltcg
// Vectoriser: undo an integer conversion by doing the operation in the narrower type.
struct tagSYM;

class TupleType {
public:
    union {
        unsigned bits;                  // bits 12..16: the base type
        unsigned short size : 12;
    };
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                     // 0x10
    int field_14;
    Tuple *ud_link;                     // 0x18: of an operand the instruction that defines it
    unsigned operandFlags;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;                        // 0x24
    __int64 value;                      // 0x28: of a constant
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34

    static Tuple *FindUse(Tuple *t, Tuple **leaf);
    static Tuple *MakeTmpInstrNoSrc(unsigned long op, TupleType type, void (__fastcall *insert)(Tuple *, Tuple *),
                                    Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static __int64 FixIval(__int64 value, TupleType type);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Free(Tuple *t);
    static void Remove(Tuple *t, int);
};

struct SymbolUses {
    char field_0[0x10];
    int field_10;
};

struct tagSYM {
    char field_0[0xc];
    SymbolUses *field_c;
    char field_10[8];
    Tuple *def;                         // 0x18: the only definition, when the symbol has one
};

__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b) { return a.bits == b.bits; }
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->next->ud_link = t->ud_link;
    Free(t);
}
void SsaRemoveAllUses(Tuple *t);
void SsaAddAllUses(Tuple *t);

static __forceinline Tuple *DefOf(Tuple *leaf)
{
    tagSYM *sym = leaf->sym;
    __assume(leaf != 0);
    Tuple *def = sym->def;
    __assume(sym != 0);
    return def;
}

// Is the operand a register or symbol (kinds 1 and 2)?
static __forceinline bool IsSymbolLeaf(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    return mask != 0;
}

static __forceinline bool IsConversion(Tuple *t) { return t->opcode >= 0x52c && t->opcode <= 0x52e; }

static __forceinline const TupleType &TypeOf(Tuple *t) { __assume(t != 0); return t->type; }

// @ 0x101620a0 open 96% layout:
Tuple *VECT_DemoteIntConvert(Tuple *t, int)
{
    if (!IsConversion(t))
        return 0;
    Tuple *dst = t->dst;
    if (!IsSymbolLeaf(dst) || !DefOf(dst) || !dst->sym->field_c->field_10)
        return 0;
    Tuple *leafUsed;
    Tuple *user = Tuple::FindUse(t, &leafUsed);
    Tuple *use = leafUsed;
    if (use->type.size >= dst->type.size)
        return 0;
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
        if (leaf->kind == 7)
            continue;
        if (!IsSymbolLeaf(leaf) || !DefOf(leaf))
            return 0;
        Tuple *def = DefOf(leaf);
        if (def->opcode != 0x514 || !TupleType::EquivType(TypeOf(def->src), TypeOf(use)))
            return 0;
    }
    SsaRemoveAllUses(t);
    SsaRemoveAllUses(user);
    Tuple *instr = Tuple::MakeTmpInstrNoSrc(t->opcode, use->type, Tuple::InsertBefore, t);
    Tuple *result = Tuple::ReplaceSrc(user, leafUsed, instr->dst);
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
        Tuple *operand = leaf;
        if (IsSymbolLeaf(leaf) && DefOf(leaf)) {
            Tuple *def = DefOf(leaf);
            SsaRemoveAllUses(def);
            operand = Tuple::UnlinkSrc(def, def->src);
            Tuple::Remove(def, 0);
        } else if (leaf->kind == 7) {
            operand = Tuple::MakeIntConst(result->type, Tuple::FixIval(leaf->value, result->type));
        }
        Tuple::AppendSrc(instr, operand);
    }
    instr->dst->ud_link = instr;
    result->ud_link = instr->dst;
    SsaAddAllUses(instr);
    SsaAddAllUses(user);
    Tuple::Remove(t, 0);
    return instr;
}
