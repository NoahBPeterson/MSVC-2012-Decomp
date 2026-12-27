// Vectoriser opcode-table lookups.
#include "context.h"
class VectorOpcodeTable {
public:
    static unsigned long __fastcall HasOpcode(unsigned short op);
};

int __fastcall PogoMdIntrinIsCall(unsigned short op);

class Tuple {
public:
    char pad[0x48];
    unsigned short opcode;
};

// @ 0x10177600 forced 0,3,4/1,2
bool __fastcall VNF_IsAllowableStmtFormIntrinsic(Tuple *t)
{
    if (tlsContext.profileMode) {
        if (PogoMdIntrinIsCall(*(unsigned short *)&t->opcode))
            return false;
    }
    return VectorOpcodeTable::HasOpcode(*(unsigned short *)&t->opcode) ? true : false;
}
