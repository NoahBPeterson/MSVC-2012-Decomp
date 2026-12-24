// build: /O2
// SymFindEquiv (sym.obj): the piece of a symbol that has a given type, size and offset.

class TupleType {
public:
    unsigned bits;                  // the size (12 bits), the base type (5 bits), flags
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline bool IsInt() const { return ((1 << BaseType()) & 0x1e) != 0; }
    __forceinline int IsFloat() const { return BaseType() == 6 || BaseType() == 7; }
    int CanEnreg() const;
    int IsCompatibleWith(TupleType other) const;
    static bool EquivType(const TupleType &, const TupleType &);
};

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    tagSYMBOL *parent;              // 0x04
    char field_8[0x2c];
    unsigned char kind;             // 0x34
    char field_35[0xa];
    unsigned char flags;            // 0x3f
    unsigned char flags2;           // 0x40
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;                 // 0x00
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    unsigned char pad_9[3];
    tagSYM *root;                   // 0x0c
    tagSYM *equivNext;              // 0x10: the pieces, by falling offset
    unsigned char pad_14[0xc];
    long id;                        // 0x20
    unsigned size;                  // 0x24
    long offset;                    // 0x28
    unsigned char pad_2c[0x38];
    __forceinline tagSYM *Next() const { tagSYM *next = equivNext; __assume(next != this); return next; }
};

struct ThreadState {
    char field_0[0x113f4];
    tagSYM *regSyms;                // 0x113f4
    char field_113f8[0x123f4 - 0x113f8];
    int separateRegFiles;           // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;
extern const TupleType g_103ea52c;
extern const TupleType g_103f3884, g_103f3888, g_103f388c;

__forceinline bool IsVectorType(const TupleType &type)
{
    return TupleType::EquivType(type, g_103f3884) || TupleType::EquivType(type, g_103f3888) ||
           TupleType::EquivType(type, g_103f388c) || (type.BaseType() == 0xc && type.Size() <= 0x10) ||
           (type.BaseType() == 0xd && type.Size() <= 0x10) || (type.BaseType() == 0xe && type.Size() <= 0x10);
}

__forceinline int TupleType::IsCompatibleWith(TupleType other) const
{
    if (bits == other.bits)
        return 1;
    if (IsInt()) {
        if (other.IsInt() || (tls_0.separateRegFiles == 0 && other.IsFloat() && other.CanEnreg()))
            if (Size() == other.Size())
                return 1;
        return 0;
    }
    if (IsFloat()) {
        if ((other.IsInt() && tls_0.separateRegFiles == 0 && CanEnreg()) || other.IsFloat())
            if (Size() == other.Size())
                return 1;
        return 0;
    }
    return IsVectorType(*this) && IsVectorType(other);
}

// @ 0x10148610 open 87% regalloc: with `frame align pad` and registers forced for about ten values (_type$1 esi, _sym$1 edi, _next$1 eax, _prev$1 ebx, _prev$1#3 edx, ...) about a third of the difference is left, block order not counted
tagSYM *__fastcall SymFindEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset, tagSYM **pprev)
{
    tagSYM *root = sym->root;
    tagSYM *piece;
    tagSYM *prev;

    if (root->kind == 1) {
        int bits = size * 8;
        if (root->type.bits == g_103ea52c.bits || (root->type.BaseType() == 0xd && root->type.Size() <= 0x10 && bits <= 0x20))
            root = &tls_0.regSyms[root->id + 16];
        for (piece = root->root; ; piece = piece->equivNext) {
            if (bits == piece->size && offset * 8 == piece->offset && piece->type.BaseType() == root->type.BaseType())
                return piece;
        }
    }
    if (size == 0) {
        tagSYM *best = 0;
        unsigned bestSize = 0;
        for (piece = root; piece; piece = piece->Next()) {
            if (piece->offset == offset && piece->size >= bestSize && piece->type.IsFloat()) {
                bestSize = piece->size;
                best = piece;
            }
            if (!piece->Next() || piece->Next()->offset < offset) {
                prev = piece;
                break;
            }
        }
        if (best)
            return best;
    } else {
        for (piece = root; piece; piece = piece->Next()) {
            if (piece->offset == offset && piece->size == size && piece->type.IsCompatibleWith(type)
                && (tls_0.separateRegFiles == 0 || piece->type.IsFloat() == type.IsFloat()))
                return piece;
            if (!piece->Next() || piece->Next()->offset < offset) {
                prev = piece;
                break;
            }
        }
        tagSYMBOL *symbol = root->root->symbol;
        if (symbol && symbol->kind == 1 && (symbol->flags & 0xe) == 2 && !symbol->parent && (symbol->flags2 & 1)
            && root->offset == offset && (type.BaseType() == 4 || type.BaseType() == 3))
            return root;
    }
    if (pprev)
        *pprev = prev;
    return 0;
}
