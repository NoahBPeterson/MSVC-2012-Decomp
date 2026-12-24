#define VV 1
// @ 0x100ccf80 forced 0,1,2,3,4,7,8,10,12,13,28,5,6,14,15,20,21,22,23,24,25,26,27,11,16,17,9/18,19
class TupleType {
public:
    union { unsigned bits; unsigned short half; };
    static bool EquivType(const TupleType &a, const TupleType &b);
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};
struct tagSYM { TupleType type; char field_4[0x20]; int field_24; };
extern TupleType g_103e8184, g_103e8188, g_103e818c;
extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];
int MscOpcodeFaultsIfNotAligned(unsigned long opcode, int alignment);




#if VV == 1
#define SZ (sym->type.Size())
#elif VV == 2
#define SZ (sym->type.half & 0xfff)
#elif VV == 3
static __forceinline unsigned short SizeOf(tagSYM *s) { __assume(s != 0); return s->type.half & 0xfff; }
#define SZ SizeOf(sym)
#elif VV == 4
static __forceinline unsigned short SizeOf(TupleType t) { unsigned short n = t.half & 0xfff; __assume(n < 0x1000); return n; }
#define SZ SizeOf(sym->type)
#elif VV == 5
static __forceinline unsigned short SizeOf(TupleType t) { unsigned short n = t.bits & 0xfff; __assume(n < 0x1000); return n; }
#define SZ SizeOf(type)
#elif VV == 6
static __forceinline unsigned short SizeOf(const TupleType &t) { unsigned short n = (unsigned short)t.bits; __assume(n < 0x10000); return n & 0xfff; }
#define SZ SizeOf(sym->type)
#elif VV == 7
static __forceinline unsigned short SizeOf(const TupleType &t) { unsigned short n = (unsigned short)t.bits; __assume(n < 0x10000); return n & 0xfff; }
#define SZ SizeOf(type)
#elif VV == 8
static __forceinline unsigned short SizeOf(const TupleType &t) { return (unsigned short)t.bits & (unsigned short)0xfff; }
#define SZ SizeOf(type)
#endif
#define IS_XMM(t) (t.bits == g_103e8184.bits || t.bits == g_103e8188.bits || t.bits == g_103e818c.bits || \
              (t.BaseType() == 0xc && SZ <= 16) || (t.BaseType() == 0xd && SZ <= 16) || \
              (t.BaseType() == 0xe && SZ <= 16) || t.BaseType() == 5)
int __fastcall MscCheckSymAlignmentConstraint(unsigned long opcode, tagSYM *sym, unsigned char align)
{
    int ret = 0;
    int n = sym->field_24;
    if (n < 16) {
#if 1
        TupleType type = sym->type;
        if (!IS_XMM(type))
#else
        TupleType &type = sym->type;
        if (!IS_XMM(type))
#endif
            return 1;
#if 0
        n = 16;
#endif
        if ((TupleType::EquivType(sym->type, g_103e818c) || (type.BaseType() == 0xe && SZ <= 16)) &&
            (Opcode_dope[opcode] & 0x4000000) && Opcode_oprnum[opcode] >= 3)
            return 0;
#if 1
        n = 16;
#endif
    }
    int count = 0;
    for (unsigned m = n; m >>= 1; )
        count++;
    if (align >= (unsigned char)(count + 1) || !MscOpcodeFaultsIfNotAligned(opcode, n))
        ret = 1;
    return ret;
}
