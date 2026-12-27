// TupleType::IsCompatibleWith (tupleType.obj): can one type be used where the other is expected.
// build: ltcg

class TupleType;
extern TupleType g_103f3884, g_103f3888, g_103f388c;     // the three vector types
extern const int g_10002820[42];            // per-index enregistration results

struct ThreadState {                // this file's own link puts the block at 0x40
    char field_40[0x123f4 - 0x40];
    int field_123f4;
};
extern __declspec(thread) ThreadState tls_40;

class TupleType {
public:
    unsigned bits;                  // 0x00: 12-bit size, 5-bit base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return bits & 0xfff; }
    int GetIndex() const;
    int CanEnreg() const;
    int IsCompatibleWith(TupleType other) const;
    static bool EquivType(const TupleType &a, const TupleType &b);
};
unsigned char __fastcall TyMdCanEnReg(TupleType type);

// Four stand-ins with their callees' meaning, not the original's code (the real ones are in fgopt.obj, tupleType.obj and
// mdmisc.obj). They tell the whole-program build what the original's knew: EquivType stores nothing, so the other type's
// word stays in its register over the calls, and needs ecx and edx itself; CanEnreg copies the type and keeps neither.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    unsigned x = a.bits, y = b.bits;
    return (x >> 12) == (y >> 12) && (x & 0xfff) == (y & 0xfff);
}

__declspec(noinline) int TupleType::GetIndex() const
{
    return bits;
}

__declspec(noinline) unsigned char __fastcall TyMdCanEnReg(TupleType type)
{
    TupleType *p = &type;
    return (unsigned char)(p->bits & 1);
}

__declspec(noinline) int TupleType::CanEnreg() const
{
    int index = GetIndex();
    if (TyMdCanEnReg(*this) == 1)
        return 1;
    return g_10002820[index];
}

// Integers go with integers, pointers (6, 7) and what lives in a register; everything else only within the vectors.
// @ 0x100a2ad0 forced 0,1,46,2,3,9,42,44,45,6,43,10,36,37,38,41,4,5,7,8,11,12,13,14,15,18,19,21,23,20,24,25,26,27,28,29,31,33,34,35,39,40,16,17,30,32/22
int TupleType::IsCompatibleWith(TupleType other) const
{
    if (bits == other.bits)
        return 1;
    unsigned kind = BaseType();
    int result = 1;
    if (((1 << kind) & 0x1e)) {
        if ((((1 << other.BaseType()) & 0x1e) ||
              (tls_40.field_123f4 == 0 && (other.BaseType() == 6 || other.BaseType() == 7) && other.CanEnreg()))) {
            if (Size() == other.Size())
                return result;
        }
        result = 0;
    } else if (kind == 6 || kind == 7) {
        if (((((1 << other.BaseType()) & 0x1e) && tls_40.field_123f4 == 0 && CanEnreg()) ||
              other.BaseType() == 6 || other.BaseType() == 7)) {
            if (Size() == other.Size())
                return result;
        }
        result = 0;
    } else {
        if (!(TupleType::EquivType(*this, g_103f3884) || TupleType::EquivType(*this, g_103f3888) ||
        TupleType::EquivType(*this, g_103f388c) || (kind == 0xc && Size() <= 0x10) ||
        (kind == 0xd && Size() <= 0x10) || (kind == 0xe && Size() <= 0x10)))
            return 0;
        if (!(TupleType::EquivType(other, g_103f3884) || TupleType::EquivType(other, g_103f3888) ||
        TupleType::EquivType(other, g_103f388c) || (other.BaseType() == 0xc && other.Size() <= 0x10) ||
        (other.BaseType() == 0xd && other.Size() <= 0x10) || (other.BaseType() == 0xe && other.Size() <= 0x10)))
            result = 0;
    }
    return result;
}
