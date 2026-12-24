// @ 0x101a3390 forced 0,3,6,8,9,10,11,12,13,14,15,18,7/1,2,4,5,16,17; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _fieldType$1 edi; reg _type$2 esi; reg _bits$1#2 esi; reg _narrow$1 ebx; reg _wide$1 esi; reg t465 ecx; reg t488 eax
// RdrBitAccess (reader.obj): a bit-field read. It shifts and masks the loaded word, and frees the two operands that
// hold the width and the position.
class Tuple;
typedef void (*InsertFn)(Tuple *, Tuple *);
enum TyBaseType { TY_NONE };
enum TyFEAlign { ALIGN_0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
    TyBaseType BaseType() const { return (TyBaseType)((bits >> 12) & 0x1f); }

private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagTUPSTACK {
    tagTUPSTACK *next;                              // 0x00
    Tuple *head;                                    // 0x04
    Tuple *tail;                                    // 0x08
    unsigned short flags;                           // 0x0c
    unsigned short field_e;
    Tuple *freeList;                                // 0x10: the width, and behind it the position
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned char operandFlags;                     // 0x1c
    char field_1d[7];
    int field_24;                                   // 0x24
    int value;                                      // 0x28
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static void Free(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
};

extern TupleType g_103ea4bc, g_103ea4cc;
extern __declspec(thread) int tls_123f4;            // set: values smaller than an int are widened first

Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);

Tuple *RdrBitAccess(tagTUPSTACK *stack, TupleType type)
{
    TupleType fieldType = type;
    int bits = type.Size() * 8;
    if (tls_123f4 && type.Size() < 4)
        bits = 32;
    int width = stack->freeList->value;
    int position = stack->freeList->next->value;
    stack->flags &= ~4;
    if (tls_123f4 && type.Size() < 4) {
        Tuple *narrow = RdrTopStackDst(stack, 0, g_103ea4cc);
        TupleType wide;
        wide = TupleType(type.BaseType(), 4, ALIGN_0);
        stack->tail = Tuple::MakeTmpUnary(0x514, wide, narrow, Tuple::InsertListAfter, stack->tail);
        type = wide;
    }

    Tuple *value = RdrTopStackDst(stack, 0, g_103ea4cc);
    if ((type.bits & 0x1f000) == 0x1000) {          // signed: shift to the top and back
        Tuple *shift = Tuple::MakeTmpBinary(0x530, type, value,
            Tuple::MakeIntConst(g_103ea4bc, bits - position - width), Tuple::InsertListAfter, stack->tail);
        value = shift->dst;
        stack->tail = Tuple::MakeTmpBinary(0x537, type, value,
            Tuple::MakeIntConst(g_103ea4bc, bits - width), Tuple::InsertListAfter, shift);
    } else {
        if (position) {
            stack->freeList->next->prev = 0;
            stack->tail = Tuple::MakeTmpBinary(0x537, type, value, stack->freeList->next,
                Tuple::InsertListAfter, stack->tail);
            value = stack->tail->dst;
        }
        unsigned __int64 mask = 0xffffffffffffffff >> (64 - width);
        stack->tail = Tuple::MakeTmpBinary(0x531, type, value,
            Tuple::MakeIntConst(type, mask), Tuple::InsertListAfter, stack->tail);
    }
    if (!(stack->freeList->next->operandFlags & 0x40))
        Tuple::Free(stack->freeList->next);
    if (!(stack->freeList->operandFlags & 0x40))
        Tuple::Free(stack->freeList);
    stack->freeList = 0;
    if (tls_123f4 && fieldType.Size() < type.Size())
        stack->tail = Tuple::MakeTmpUnary(0x514, fieldType, stack->tail->dst, Tuple::InsertListAfter, stack->tail);
    return value;
}
