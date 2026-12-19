// Target-specific scheduling: instruction throughput callbacks for opcodes marked with bit 0x10000.
#include "tuple.h"

enum {
    KIND_INDIR = 4,
    KIND_INT_CONST = 7,
};

int SchmdHasMemoryAccesses(Tuple *atom, int src, int dst);

// @ 0x10253dc0 open 97% regalloc: whole body (682B, tier 3); every case matches except ax/cx swap in 0x69/0x6f mask, eax/ecx swap in 0x200/0x203 constant-1 checks, and three branch/epilogue merges
int SchmdThroughputCallbacks(Tuple *atom)
{
    switch ((unsigned)atom->opcode) {
    case 0x12:
        if (SchmdHasMemoryAccesses(atom, 0, 1) && atom->src->next->kind == KIND_REG)
            return 7;
        return 0;

    case 0x13:
    case 0x14:
    case 0x15:
        if (!SchmdHasMemoryAccesses(atom, 1, 0))
            return 0;
        if (atom->src->next->kind == KIND_REG) {
            if (((unsigned short)atom->type.bits & 0xfff) == 2)
                return 10;
            return 9;
        }
        return 1;

    case 0x18: {
        unsigned char kind = atom->src->kind;
        if (kind == KIND_INDIR || kind == KIND_REG)
            return 0;
        return 1;
    }

    case 0x69:
    case 0x6f: {
        int extra = (((unsigned short)atom->dst->type.bits & 0xfff) != 4 ? 1 : 0) + 6;
        return SchmdHasMemoryAccesses(atom, 0, 1) + extra;
    }

    case 0x76:
    case 0xf3:
        switch ((unsigned short)atom->src->type.bits & 0xfff) {
        case 1: return 0x1f;
        case 2: return 0x28;
        case 4: return 0x37;
        default: return 0xc3;
        }

    case 0xf5:
    case 0xf6: {
        unsigned size = (unsigned short)atom->type.bits & 0xfff;
        if (size == 2)
            return SchmdHasMemoryAccesses(atom, 0, 1) + 4;
        if (size == 4)
            return 0;
        Tuple *op = atom->src->next;
        if (op->kind == KIND_INT_CONST || op->kind == KIND_INDIR
            || (op->kind == 3 && op->opcode != 0x4fc)
            || (op->kind == 5 && (op->opcode == 0x502 || op->opcode == 0x503)))
            return 12;
        return 9;
    }

    case 0x163:
        if (((unsigned short)atom->src->type.bits & 0xfff) == 8)
            return 10;
        return SchmdHasMemoryAccesses(atom, 0, 1) + 4;

    case 0x1e6:
    case 0x1e7: {
        Tuple *op = atom->src->next;
        if (op->kind == KIND_INT_CONST || op->kind == KIND_INDIR
            || (op->kind == 3 && op->opcode != 0x4fc)
            || (op->kind == 5 && (op->opcode == 0x502 || op->opcode == 0x503)))
            return 0;
        return SchmdHasMemoryAccesses(atom, 0, 1);
    }

    case 0x200: {
        unsigned char kind = atom->src->next->kind;
        if (kind == KIND_INT_CONST
            && (kind == KIND_INT_CONST ? *(__int64 *)&(*(Tuple *volatile *)&atom->src->next)->field_28 : 0) == 1)
            return 0;
        return 12;
    }

    case 0x203: {
        unsigned char kind = atom->src->next->kind;
        if (kind == KIND_INT_CONST
            && (kind == KIND_INT_CONST ? *(__int64 *)&(*(Tuple *volatile *)&atom->src->next)->field_28 : 0) == 1)
            return SchmdHasMemoryAccesses(atom, 1, 0) ? 5 : 3;
        return 10;
    }

    case 0x289:
        if (((unsigned short)atom->type.bits & 0xfff) == 4)
            return SchmdHasMemoryAccesses(atom, 1, 0) ? 2 : 0;
        return 9;

    case 0x28b:
        if (((unsigned short)atom->type.bits & 0xfff) == 4)
            return SchmdHasMemoryAccesses(atom, 1, 0) ? 2 : 0;
        return 7;

    default:
        __assume(0);
    }
}
