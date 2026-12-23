#include "tuple.h"
struct tagSYM { char field_0[0x28]; long offset; };
struct Module {
    char field_0[0x363];
    unsigned char field_363;
    char field_364[0x30];
    unsigned flags;
};
extern __declspec(thread) Module *tls_850;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
int CgiBlkMovToCallLegal(Tuple *, Tuple **const);
int CgiFindMemIntrinAlignmentInBytes(unsigned short, Tuple *, Tuple **const);

// @ 0x10151930 open 85% layout: counts entry=1 fill and speed off recover idiv for the signed remainder but split off cold blocks; ordinary compilation expands the remainder.
int CgiGcpuBlockIntrinBreakAlignOracle(Tuple *instr, Tuple **const args)
{
    if (tls_850->flags & 0x10000000)
        return 0;
    unsigned char flags = (unsigned char)instr->field_4a;
    _ReadWriteBarrier(); // Preserve the byte loads before testing flags and kind.
    if (flags)
        return 0;
    switch (instr->intrinNum) {
    case 0x96:
        if (!CgiBlkMovToCallLegal(instr, args))
            return 0;
        break;
    case 0x97: case 0xad: {
        unsigned char kind = args[1]->kind;
        _ReadWriteBarrier();
        if (kind != 7)
            return 0;
    }
    }
    unsigned short op = instr->intrinNum;
    switch (op) {
    case 0x96: case 0x97:
        if (!tls_850->field_363 && args[0]->kind == 3 && args[0]->sym->offset % 8)
            return 0;
        break;
    case 0xac: case 0xad: {
        int alignment = CgiFindMemIntrinAlignmentInBytes(op, instr, args);
        if (alignment != 1 && alignment != 2 && !tls_850->field_363)
            return 0;
        break;
    }
    }
    return 1;
}
