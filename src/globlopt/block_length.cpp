// LoptCalcBlockLength (globlopt.obj): the length of the body of a loop that unrolls a block move, as a tuple: the
// count times the integer constant at +0x28 of the loop's tuple at +0x28 when that is a constant, otherwise the
// converted count (LoptConvertLoopCount) times the count itself, or times its logarithm when the count is a power
// of two (a product, 0x52e, or a shift, 0x530). The type is unsigned, 8 bytes without the code generation pass and
// 4 with it.
enum TyBaseType { TyUnsigned = 2 };
enum TyFEAlign { TyAlignDefault = 0 };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // A copy constructor of its own: TupleType arguments are copy-constructed into their stack slot.
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, int size) { Init(base, size, TyAlignDefault); }
};

struct tagFUNC;

class Tuple {
public:
    char pad_0[0xc];
    unsigned char kind;                            // 0x0c
    char pad_d[0x28 - 0xd];
    __int64 value;                                  // 0x28: an integer constant's value
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

struct tagLOOP {
    char pad_0[0x28];
    Tuple *field_28;                                // 0x28: the loop's count
};

enum { KIND_INT_CONST = 7 };

extern __declspec(thread) unsigned char tls_0[0xdf00];   // the thread's block

Tuple *__fastcall LoptConvertLoopCount(tagLOOP *loop, TupleType type, tagFUNC *fn);
extern TupleType g_103e7904;                            // the type of a constant in a block move

Tuple *__fastcall LoptCalcBlockLength(tagLOOP *loop, __int64 n, tagFUNC *func);

// @ 0x10157cc0 forced 0,1,12,2,3,4,5,6,10,7,8,9,11; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg count ecx
Tuple *__fastcall LoptCalcBlockLength(tagLOOP *loop, __int64 n, tagFUNC *func)
{
    TupleType type;
    {
        // A second object for the type: the original reads it once more into a register, and its stack slot is free after that.
        TupleType made(TyUnsigned, *(int *)(tls_0 + 0x123f4) == 0 ? 8 : 4);   // 1 while the code generation pass runs
        Tuple *count = loop->field_28;
        if (count->kind == KIND_INT_CONST)
            return Tuple::MakeIntConst(made, n * count->value);
        type.bits = made.bits;
    }
    Tuple *converted = LoptConvertLoopCount(loop, type, func);
    int log = 0;
    if (n > 0 && (n & (n - 1)) == 0) {
        unsigned long low = (unsigned long)n;    // the low half only, as in the original
        while (low >>= 1)
            log++;
        return Tuple::MakeTmpBinary(0x530, type, converted,
                                    Tuple::MakeIntConst(g_103e7904, (__int64)log), Tuple::InsertBefore,
                                    *(Tuple **)(tls_0 + 0xde54))->dst;     // +0xde54: where a new tuple goes before
    }
    return Tuple::MakeTmpBinary(0x52e, type, converted, Tuple::MakeIntConst(g_103e7904, n),
                                Tuple::InsertBefore, *(Tuple **)(tls_0 + 0xde54))->dst;
}
