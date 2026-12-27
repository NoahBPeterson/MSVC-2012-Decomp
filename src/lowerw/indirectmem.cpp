// Lowering of an indirect load/store instruction.
#include "typemap.h"

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    int GetIndex() const;
};
class Tuple;

void WvmMakeUnaligned(TupleType, int alignment);
Tuple *WvmMakeInstr(unsigned long opcode, TupleType);
extern TypeMap<unsigned long> g_103f9a70, g_103f9bc0;        // the load and store opcodes, by type index
extern TupleType g_103f99c4;

// @ 0x101830b0 forced 0,2,3,5,4/1; frame align pad
Tuple *WvmMakeIndirLoadStore(TupleType type, unsigned char alignment, int isVolatile, int isLoad)
{
    WvmMakeUnaligned(type, (int)(1i64 << (unsigned char)(alignment - 1)));
    if (isVolatile)
        WvmMakeInstr(0x6aa, g_103f99c4);
    int index = type.GetIndex();
    return WvmMakeInstr(isLoad ? g_103f9a70[index] : g_103f9bc0[index], type);
}
