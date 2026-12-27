#include "tuple.h"
class VectorOpcodeTableMD {
public:
    Tuple *(*translate[3085])(Tuple *);             // by intrinsic number
    unsigned short opcode[3085];
};
extern const VectorOpcodeTableMD vectorOpcodeTableMD;

// Translates an intrinsic with the function the table has for its number, if any.
// @ 0x10176d40 exact
Tuple *VECT_CgTranslateIntrinsic(Tuple *t)
{
    Tuple *(*translate)(Tuple *) = vectorOpcodeTableMD.translate[t->intrinNum];
    if (translate)
        return translate(t);
    return t;
}
