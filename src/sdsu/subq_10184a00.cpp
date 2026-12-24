// SduRemoveTuple (sdsu.obj): removes a plain copy (dst = src) and hands src on to the use of dst.

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int BaseType() const { return (bits >> 12) & 0x1f; }
};
struct tagBLOCK;
struct tagSYM;
struct tagSYMBOL;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    union { tagBLOCK *block; unsigned operandFlags; void *region; };
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };
    Tuple *src;
    Tuple *dst;
    int field_38;

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeMbUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                              void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void Remove(Tuple *t, int how);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *FindMemRef(Tuple *t, Tuple *leaf, Tuple **out);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static void ChangeToExtract(Tuple *t);
};

// Symbol fields read here, at the offsets the original code shows.
struct tagSYM {
    TupleType ty;           // 0
    char field_4[0x14];
    Tuple *definition;      // 0x18
    char field_1c[4];
    unsigned field_20;      // 0x20
    unsigned long field_24; // 0x24
};

extern TupleType g_103f336c;
Tuple *__fastcall SduRemoveNoEffectDef(Tuple *);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// The mask of a kind, kept in a local and returned by value: that keeps the original's `and eax, 6`.
static __forceinline int SymbolMask(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsTree(Tuple *leaf)
{
    return SymbolMask(leaf) && leaf->sym->definition != 0;
}

// @ 0x10184a00 forced 0,1,7,22,2,3,8,9,10,16,17,4,5,6,18,19,20/11,12,13,14,15,21; frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg s554 edx; reg s555 esi; reg _use$1 ecx; reg t456 ecx; reg t457 ecx; order 16 11 < 10
void SduRemoveTuple(Tuple *t)
{
    Tuple *src = t->src;
    if (IsTree(src)) {
        Tuple *dst = t->dst;
        if (!dst) {
            SduRemoveNoEffectDef(src);
        } else {
            Tuple::UnlinkDst(t, dst);
            Tuple *def = src->sym->definition;
            Tuple::ReplaceDst(def, def->dst, dst);
            if (IsTree(dst))
                SymSetSyDef(def->dst->sym, def);
        }
    } else {
        Tuple *dst = t->dst;
        if (dst) {
            Tuple::UnlinkDst(t, dst);
            Tuple::UnlinkSrc(t, src);
            if (IsTree(dst)) {
                Tuple *use = 0;
                Tuple *user = Tuple::FindUseSym(t, dst->sym, &use);
                if ((use->operandFlags & 0x80) && src->kind == 3) {
                    Tuple *slot;
                    use = Tuple::FindMemRef(user, use, &slot);
                    Tuple::ChangeToExtract(src);
                    Tuple *leaf = use;   // its own name gives its own reload
                    Tuple::ChangeLeafType(src, leaf->type);
                    long offset = use->field_38;
                    if (offset) {
                        tagSYM *sym = src->sym;
                        src->sym = SymMakeEquiv(sym, sym->ty, sym->field_24, offset);
                    }
                    Tuple *first = user->src;
                    __assume(user != 0);
                    if (slot == first)
                        Tuple::ReplaceSrc(user, use, src);
                    else
                        Tuple::ReplaceDst(user, use, src);
                } else {
                    Tuple::ReplaceSrc(user, use, src);
                }
            } else if (t->type.BaseType() == 6 || t->type.BaseType() == 7) {
                Tuple::MakeMbUnary(0x525, t->type, dst, src,
                                   Tuple::MakeIntConst(g_103f336c, (int)((unsigned short)t->type.bits & 0xfff)),
                                   Tuple::InsertBefore, t);
            } else {
                Tuple::MakeUnary(0x510, t->type, dst, src, Tuple::InsertBefore, t);
            }
        }
    }
    Tuple::Remove(t, 0);
}
