// tuple.obj: Tuple::MakeTmpReg - a temporary register symbol and the register tuple that
// uses it. The symbol's alignment code is the one of src/sym/temporary.cpp; the free list of
// register tuples is at TLS+0x7ac (src/globopt/canonicalize.cpp).
#include "tuple.h"

struct tagSYM {
    TupleType type;                              // 0x00
    void *symbol;                                // 0x04
    unsigned char storage;                       // 0x08
    unsigned char flags_9, flags_a, flags_b;
    tagSYM *base;                                // 0x0c
    tagSYM *nextEquiv;                            // 0x10
    unsigned field_14;                           // 0x14
    Tuple *definition;                           // 0x18
    unsigned field_1c;                           // 0x1c
    unsigned long number;                        // 0x20
    long size;                                   // 0x24
    long offset;                                 // 0x28
    long frameOffset;                            // 0x2c
    unsigned char alignment;                     // 0x30
    char field_31[3];
};

// A register operand as the free list hands it out: the base carries the vfptr.
struct TupleBase {
    virtual int virtual_function_to_aid_debuggability();
    TupleBase *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char allocationFlags;
    unsigned char condition;
    TupleType type;
    int field_14[4];
};

class RegTuple : public TupleBase {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym;                                // 0x24
    tagSYM *reg;                                // 0x28
};

struct ThreadState {
    unsigned char field_8[0x7ac - 0x8];
    TupleBase *freeRegTuples;                   // 0x7ac
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;                          // 0x08
};
extern __declspec(thread) ThreadBlock tls_0;

tagSYM *__fastcall SymAlloc(unsigned char pool);
char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }

// Alignment is encoded as one plus the exponent.
__forceinline unsigned char encodeAlignment(unsigned bytes)
{
    unsigned bits = 0;
    while (bytes >>= 1)
        ++bits;
    unsigned char result = (unsigned char)bits;
    return ++result;
}

// Returning a byte here keeps the saved alignment reload byte-sized.
__forceinline unsigned char restrictAlignment(unsigned char alignment, TupleType type)
{
    if ((type.BaseType() == 6 || type.BaseType() == 7) &&
        (1i64 << (unsigned char)(alignment - 1)) > 8)
        return encodeAlignment(8);
    return alignment;
}

// @ 0x100a7260 forced 0,1,2,3,4,7,8,15,16,17,19,18,5,6,9,10,11,12,13,14; frame align pad
Tuple *Tuple::MakeTmpReg(TupleType type)
{
    TupleType ty(type);
    tagSYM *sym = SymAlloc(3);
    sym->type = ty;
    sym->size = ty.bits & 0xfff;
    sym->storage = 3;
    sym->base = sym;
    // Test the size in the low word before extracting it for the loop.
    unsigned char alignment = ((unsigned short)ty.bits & 0xfff)
        ? encodeAlignment((ty.bits & 0xfff) * 2 - 1) : encodeAlignment(8);
    sym->alignment = restrictAlignment(alignment, ty);

    // Reload the operand type after the temporary symbol has been initialized.
    TupleType regType(type);
    TupleBase *p = tls_0.state.freeRegTuples;
    if (p) {
        tls_0.state.freeRegTuples = p->next;
        memset(p, 0, sizeof(RegTuple));
    } else {
        p = (TupleBase *)getmem(0, sizeof(RegTuple));
    }
    p->allocationFlags |= 1;
    p->kind = 1;
    RegTuple *reg = ::new (p) RegTuple;
    reg->sym = sym;
    reg->reg = sym;
    reg->type = regType;
    reg->opcode = 0x4fb;
    return (Tuple *)reg;
}
