// build: ltcg
// Whether two operand types may stand for each other when a definition is merged into its single use.
class TupleType {
public:
    unsigned bits; // bits 0..11: the size, bits 12..16: the kind

    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
    unsigned Kind() const { return (bits >> 12) & 31; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};

extern const TupleType g_103f3370, g_103f3374, g_103f3378; // 0xc020, 0xd020, 0xe020: the 32-byte vectors

// Stands in for the original's body (fgopt/equivtype.cpp), for the link: it only reads the two types, so the caller keeps
// them in registers over the calls, and it does not keep ecx, so the caller loads that again for each call.
__declspec(noinline) bool __fastcall TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    unsigned x = a.bits, y = b.bits, i;
    for (i = 0; i < 32; i++)
        if (((x >> i) ^ (y >> i)) & 1)
            return false;
    return true;
}

static __forceinline int IsIntegerKind(unsigned kind)
{
    return (1 << kind) & 0x1e;
}

static __forceinline bool IsVectorType(const TupleType &type)
{
    return TupleType::EquivType(type, g_103f3370)
        || TupleType::EquivType(type, g_103f3374)
        || TupleType::EquivType(type, g_103f3378)
        || (type.Kind() == 12 && type.Size() <= 16)
        || (type.Kind() == 13 && type.Size() <= 16)
        || (type.Kind() == 14 && type.Size() <= 16);
}

// The `? true : false` matters: it gives `xor eax, eax / inc eax` for true and `xor al, al` for false.
// @ 0x100db850 forced 0,30,1,2,29,4,7,8,10,11,12,13,15,16,19,20,21,22,24,26,27,28,3/5,6,9,14,17,18,23,25
bool __fastcall SduTypesCompatible(TupleType a, TupleType b)
{
    unsigned kindA = a.Kind();
    unsigned kindB = b.Kind();

    return kindA == kindB
        || (IsIntegerKind(kindA) && IsIntegerKind(kindB))
        || (IsIntegerKind(kindA) && (kindB == 6 || kindB == 7))
        || (IsIntegerKind(kindB) && (kindA == 6 || kindA == 7))
        || (IsVectorType(a) && IsVectorType(b)) ? true : false;
}
