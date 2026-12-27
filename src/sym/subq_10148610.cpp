// build: ltcg /O2
// SymFindEquiv (sym.obj): the piece of a symbol that has a given type, size and offset. Without a size, the largest
// floating-point piece at the offset. When there is none, *pprev is the piece after which a new one belongs.

class TupleType {
public:
    unsigned bits;                  // the size (12 bits), the base type (5 bits), flags
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline bool IsInt() const { return ((1 << BaseType()) & 0x1e) != 0; }
    __forceinline int IsFloat() const { return BaseType() == 6 || BaseType() == 7; }
    int GetIndex() const;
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
    // Used by the two walks by offset: with the plain member there, the compiler's choices come out differently.
    __forceinline tagSYM *Next() const { return equivNext; }
};

struct ThreadState {                // in this file's own link it starts at 0x50 of the thread's block
    char field_50[0x113f4 - 0x50];
    tagSYM *regSyms;                // 0x113f4
    char field_113f8[0x123f4 - 0x113f8];
    int separateRegFiles;           // 0x123f4
};
extern __declspec(thread) ThreadState tls_50;
extern const TupleType g_103ea52c;
extern TupleType g_103f388c;
extern TupleType g_103f3888;
extern TupleType g_103f3884;
static __forceinline bool IsPow2(unsigned x)
{
    return (x & (x - 1)) == 0;
}

extern const int g_10002820[42];            // per-index enregistration results
unsigned char __fastcall TyMdCanEnReg(TupleType type);

// The callees, kept as calls: the whole-program build knows from their bodies which registers and which memory a call
// leaves alone, and that is why the original still has `type` and the piece in registers after EquivType but reads them
// again after CanEnreg.
// The matched body of 0x100cce90 (src/fgopt/equivtype.cpp).
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

// A stand-in that only reads the type, not the original's code (548 bytes, src/tupleType/subq_100e0460.cpp), as in
// src/tupleType/canenreg.cpp. For the function below only the call in CanEnreg matters, not this body.
__declspec(noinline) int TupleType::GetIndex() const
{
    return bits;
}

// 0x100e0170, with the meaning of its matched body (src/mdmisc/tymdcanenreg.cpp) in this file's words.
__declspec(noinline) unsigned char __fastcall TyMdCanEnReg(TupleType type)
{
    if (type.IsFloat() && type.Size() && type.Size() <= 8 && IsPow2(type.bits & 0xfff) && !tls_50.separateRegFiles)
        return 1;
    return 0;
}

// The matched body of 0x1015a8f0 (src/tupleType/canenreg.cpp).
__declspec(noinline) int TupleType::CanEnreg() const
{
    int index = GetIndex();
    if (TyMdCanEnReg(*this) == 1)
        return 1;
    return g_10002820[index];
}

__forceinline bool IsVectorType(const TupleType &type)
{
    return TupleType::EquivType(type, g_103f3884) || TupleType::EquivType(type, g_103f3888) ||
           TupleType::EquivType(type, g_103f388c) || (type.BaseType() == 0xc && type.Size() <= 0x10) ||
           (type.BaseType() == 0xd && type.Size() <= 0x10) || (type.BaseType() == 0xe && type.Size() <= 0x10);
}

// The sizes are tested with `!=`: `==` gives one more block that is only a jump, and the original has no place for it.
__forceinline int TupleType::IsCompatibleWith(TupleType other) const
{
    if (bits == other.bits)
        return 1;
    if (IsInt()) {
        if (other.IsInt() || (tls_50.separateRegFiles == 0 && other.IsFloat() && other.CanEnreg())) {
            if (Size() != other.Size())
                return 0;
            return 1;
        }
        return 0;
    }
    if (IsFloat()) {
        if ((other.IsInt() && tls_50.separateRegFiles == 0 && CanEnreg()) || other.IsFloat()) {
            if (Size() != other.Size())
                return 0;
            return 1;
        }
        return 0;
    }
    return IsVectorType(*this) && IsVectorType(other);
}

// @ 0x10148610 forced 0,11,12,13,14,15,110,30,31,1,113,4,5,6,7,8,9,10,51,72,73,32,33,34,35,36,37,26,27,28,16,17,45,29~,38,39,40,41,42,101,102,103,104,111,112,18,19,23,24,60,61,25,92,48,50,69,70,71,52,53,20,21,22,43,44,46,47,66,67,68,49,62,63,81,82,87,88,89,90~,54,74,75,56,76,77,58,59,79,80,93,94,91,64,65,83,84,85,86,95,96,97,98,109~,99,100,105,106,78,107,108,55,57/114,115,2,3; counts entry=100000 fill @1=1 @2=9 @5=1 @6=0 @13=1 @14=0 @25=0 @26=1 @29=1 @30=3 @33=0 @34=1 @45=1 @46=9 @49=1 @50=3 @61=1 @62=99 @65=1 @66=3 @77=0 @78=1 @81=9 @82=1 @101=0 @102=1 @109=99 @110=1 @113=1 @114=9 @117=1 @118=9 @121=1 @122=3 @129=99 @130=1 @149=3 @150=1 @157=0 @158=1 @161=1 @162=3 @165=0 @166=1 @181=0 @182=1 @189=1 @190=9 @193=99 @194=1 @197=1 @198=99; reg _bits$1 esi; swap 102
tagSYM *__fastcall SymFindEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset, tagSYM **pprev)
{
    tagSYM *root = sym->root;
    tagSYM *piece;
    tagSYM *prev;                   // stays unset when the list is empty, as in the original

    if (root->kind == 1) {
        int bits = size * 8;
        if ((root->type.bits == g_103ea52c.bits || (root->type.BaseType() == 0xd && root->type.Size() <= 0x10))
            && bits <= 0x20)
            root = &tls_50.regSyms[root->id + 16];
        // Sizes and offsets of a register's pieces are in bits.
        for (piece = root->root; ; piece = piece->equivNext) {
            if (bits == piece->size && offset * 8 == piece->offset && root->type.BaseType() == piece->type.BaseType())
                return piece;
        }
    }
    if (size != 0) {
        for (piece = root; piece; piece = piece->Next()) {
            if (piece->offset == offset && piece->size == size && piece->type.IsCompatibleWith(type)
                && (tls_50.separateRegFiles == 0 || type.IsFloat() == piece->type.IsFloat()))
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
    } else {
        unsigned bestSize = 0;          // declared before `best`: the order decides two instructions
        tagSYM *best = 0;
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
    }
    if (pprev)
        *pprev = prev;
    return 0;
}
