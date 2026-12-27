#pragma once
// How the vectorizer's intrinsics become machine code.
class Tuple;

class VectorOpcodeTableMD {
    enum { INTRINSICS = 3085 };
    typedef Tuple *(__fastcall *Translate)(Tuple *);

    __forceinline void Set(int intrinsic, unsigned short op, Translate function)
    {
        opcode[intrinsic] = op;
        translate[intrinsic] = function;
    }
public:
    // Both by intrinsic number: the function that translates the intrinsic (0: it needs none), and an opcode.
    Translate translate[INTRINSICS];
    unsigned short opcode[INTRINSICS];
    VectorOpcodeTableMD();
};
extern const VectorOpcodeTableMD vectorOpcodeTableMD;
