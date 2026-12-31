// SzoMakeRetypeLeaf (sizeopt.obj): gives a leaf the type of a value of `size` bytes. A leaf that already has that
// type and size is given back as it is; a shared one is copied first. A register or constant leaf gets the symbol
// of the new type (a register leaf whose register is of class 1 gets the fitting subregister as well), a leaf of
// kind 5 or 6 grows by the size. The rare kinds and the subregister are in the cold piece.
// Tuple::Copy's pool argument is a tagMEMPOOL enum in the public symbol, not the int of the shared header.
#include "tuple.h"
enum tagMEMPOOL { MP_HEAP = 0 };

struct tagSYM;

// With these two constructors the class is not plain data, so an argument of this type is built in its slot
// (`push; mov r, esp; mov [r], bits`) instead of being pushed from memory.


enum { };

struct tagSYM {
    char field_0[8];
    unsigned char field_8;                         // 1: a register-table entry
    char pad_9[0x28 - 9];
    int size;                                      // 0x28, in bytes
};

tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
tagSYM *RegGetSubReg(tagSYM *reg, int size, int offset);

// @ 0x101ad9e0 forced 0,2,4,5,6,12,13,1,3/8,10,11,9,7
Tuple *__fastcall SzoMakeRetypeLeaf(Tuple *leaf, TupleType type, int size)
{
    if (TupleType::EquivType(leaf->type, type) && leaf->sym->size == size)
        return leaf;
    unsigned low = type.bits & 0xfff;
    if (leaf->operandFlags & 0x40)
        leaf = Tuple::Copy(leaf, MP_HEAP);
    if (leaf->kind == KIND_REG) {
        leaf->sym = SymMakeEquiv(leaf->sym, type, low, size);
        if (leaf->reg && leaf->reg->field_8 == 1)
            leaf->reg = RegGetSubReg(leaf->reg, low << 3, leaf->sym->size << 3);
    } else if (leaf->kind == 2) {
        leaf->sym = SymMakeEquiv(leaf->sym, type, low, size);
    } else if ((unsigned char)(leaf->kind - 5) <= 1) {   // the cast: `sub al, 5; cmp al, 1; ja`, as in the original
        leaf->field_38 += size;
    }
    leaf->type = type;
    return leaf;
}
