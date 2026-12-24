// SzoRemoveOpImp (sizeopt.obj): removes a conversion or an assignment that does nothing. When its source has a
// definition that can write the destination itself, the instruction goes (the answer is 1); otherwise it becomes a plain
// assignment of the better type of the two. Without `perform` it only answers, and tells the type.
struct tagSYM;

// With these two constructors the class is not plain data, so an argument of this type is built in its slot.
class TupleType {
public:
    unsigned bits;

    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14[4];
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static void Remove(Tuple *t, int);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *FindUse(Tuple *t, Tuple **use);
};

#pragma pack(push, 1)
struct HighBits {
    unsigned short low;
    unsigned char high;
};
#pragma pack(pop)

struct tagSYM {
    char field_0[0xc];
    tagSYM *base;                   // 0x0c
    int field_10;                   // 0x10
    int field_14;
    Tuple *definition;              // 0x18
    char field_1c[0xc];
    int offset;                     // 0x28, in the base symbol
    char field_2c[0xc];
    HighBits highBits;              // 0x38: counts of known high bits
};

int MdTmpregIsColored(Tuple *t);
TupleType SmdBestType(Tuple *src, Tuple *dst);
int SzoReplace(Tuple *t, Tuple *a, Tuple *b, Tuple *(*f)(Tuple *, Tuple *, Tuple *));
void SzoResetLeafHiZero(Tuple *t);
void SymSetSyDef(tagSYM *sym, Tuple *definition);
unsigned long MapOpcode(unsigned long op);
Tuple *SzoRetypeLeaf(Tuple *leaf, TupleType type, int size);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline tagSYM *Sym(Tuple *t)
{
    _ReadWriteBarrier();
    return t->sym;
}

static __forceinline int IsSymbolOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void FindOwnReg(Tuple *t, tagSYM **reg)
{
    if (MdTmpregIsColored(t) && t->sym->base != t->reg->base)
        *reg = t->reg;
    else
        *reg = 0;
}

static __forceinline void SetDefinition(Tuple *leaf, Tuple *definition)
{
    if (leaf->sym->base->field_10)
        SymSetSyDef(Sym(leaf), definition);
    else
        Sym(leaf)->definition = definition;
}

// @ 0x10141c00 open 97% regalloc: with the lines conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1, conv ?SzoReplace... dead=3,
// counts entry=1000 fill, speed off and reg _reg$1#1 ecx all instructions and registers are the original's but for the
// store of reg: the original saves it after the branch on the base symbols, ours before it. Block order was not proven.
// Tried for the store: a second variable, a barrier, a volatile, struct or union local, other branch counts
int SzoRemoveOpImp(Tuple *t, int perform, TupleType *type)
{
    Tuple *src = t->src;
    if (IsSymbolOperand(src) && src->sym->definition) {
        Tuple *dst = t->dst;
        if (IsSymbolOperand(dst) && dst->sym->definition) {
            tagSYM *reg;
            FindOwnReg(src, &reg);
            Tuple *definition = Sym(src)->definition;
            HighBits highBits = dst->sym->highBits;
            if (definition->dst->sym->offset <= 0 && Sym(src)->offset <= 0) {
                if (!perform)
                    return 1;
                Tuple::UnlinkDst(t, dst);
                Tuple::Remove(t, 0);
                dst->sym->definition = 0;
                SzoReplace(definition, definition->dst, dst, Tuple::ReplaceDst);
                definition->dst->sym->highBits = highBits;
                SzoResetLeafHiZero(definition->dst);
                SetDefinition(definition->dst, definition);
                if (reg) {
                    Tuple *use;
                    definition->dst->reg = reg;
                    Tuple::FindUse(definition, &use);
                    use->reg = reg;
                }
                return 1;
            }
        }
    }
    TupleType best;
    if (IsSymbolOperand(t->dst) && t->dst->sym->definition)
        best = SmdBestType(src, t->dst);
    else
        best = t->dst->type;
    if (type)
        *type = best;
    if (perform) {
        if (t->opcode != 0x510 && (t->opcode <= 0x513 || t->opcode > 0x516))
            Tuple::RemoveSrc(t, t->src->next);
        unsigned long op;
        if (t->opcode <= 0 || (op = 0x13b, t->opcode >= 0x4f5))
            op = 0x510;
        t->opcode = MapOpcode(op);
        SzoRetypeLeaf(t->dst, best, 0);
        SzoRetypeLeaf(t->src, best, 0);
        t->type = best;
        Tuple *dst = t->dst;
        if (IsSymbolOperand(dst) && dst->sym->definition)
            SetDefinition(dst, t);
    }
    return 0;
}
