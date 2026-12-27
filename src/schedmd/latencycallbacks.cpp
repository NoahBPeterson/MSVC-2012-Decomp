// Both scheduling tables mark the opcodes that use a latency callback with
// bit 0x10000 of the first dword. SchmdDagLatency adds one to this result.
#include "tuple.h"
#include "sym.h"
#include "context.h"

struct tagMOD {
    char pad[0x398];
    unsigned char flags_398;
};

enum { KIND_INDIR = 4, KIND_INT_CONST = 7 };

extern const unsigned long RegAttrib[];
int SchmdHasMemoryAccesses(Tuple *atom, int scanDst, int scanSrc);

static __forceinline unsigned baseType(Tuple *op)
{
    return op->type.bits >> 12 & 0x1f;
}

static __forceinline bool specialCount(Tuple *op)
{
    return op->kind == KIND_INT_CONST || op->kind == KIND_INDIR
        || (op->kind == 3 && op->opcode != 0x4fc)
        || (op->kind == 5 && (op->opcode == 0x502 || op->opcode == 0x503));
}

// @ 0x100e4a70 forced 0,98,99,100,101,102,115,116,117,118,143,165,166,121,123,124,125,130,131,119,120,162,163,164,103,104,105,106,107,147,148,132,133,134,135,136,137,161,138,155,156,157,158,160,126,149,114,108,109,159,152,122/1,2,3,4,5,6,7,8,9,10,11,12,13,14,16,18,19,20,21,23,25,26,27,28,29,30,31,32,33,34,24,36,37,38,39,40,42,43,44,45,46,51,41,17,47,48,49,50,79,15,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,35,72,73,81,22,74,75,76,77,78,80,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,110,111,113,112,127,128,129,139,141,142,144,140,145,146~,150,151,153,154; reg t926 edx
int SchmdLatencyCallbacks(Tuple *atom)
{
    CContext *state = &tlsContext;
    // Keep the thread-block base separate from its global pointer, as in fuid.cpp.
    __assume(state != 0);
    if (state->module->flags_398 & 0x40) {
        // OpSchedInfoAtom
        switch ((unsigned)atom->opcode) {
        case 0x12:
            if (!SchmdHasMemoryAccesses(atom, 0, 1))
                return 0;
            if (atom->src->next->kind == KIND_REG) {
                if (((unsigned short)atom->src->type.bits & 0xfff) == 2)
                    return 9;
                return 8;
            }
            if (((unsigned short)atom->src->type.bits & 0xfff) == 2)
                return 1;
            return 0;

        case 0x13:
        case 0x14:
        case 0x15:
            if (!SchmdHasMemoryAccesses(atom, 0, 1))
                return 0;
            if (atom->src->next->kind == KIND_REG) {
                if (((unsigned short)atom->type.bits & 0xfff) == 2)
                    return 11;
                return 10;
            }
            if (((unsigned short)atom->type.bits & 0xfff) == 2)
                return 2;
            return 1;

        case 0x18:
        case 0x103:
            return atom->src->kind != KIND_INDIR && atom->src->kind != KIND_REG;

        case 0x66:
            if (SchmdHasMemoryAccesses(atom, 0, 1))
                return 4;
            if (((unsigned short)atom->src->type.bits & 0xfff) == 4)
                return 6;
            return 5;

        case 0x67:
            if (SchmdHasMemoryAccesses(atom, 0, 1))
                return 6;
            if (((unsigned short)atom->src->type.bits & 0xfff) != 4)
                return 6;
            return 5;

        case 0x69:
        case 0x6f: {
            int extra;
            if (((unsigned short)atom->dst->type.bits & 0xfff) == 4)
                extra = 7;
            else
                extra = 8;
            return SchmdHasMemoryAccesses(atom, 0, 1) + extra;
        }

        case 0x76:
        case 0xf3:
            switch (((unsigned short)atom->src->type.bits & 0xfff)) {
            case 1: return 32;
            case 2: return 41;
            case 4: return 56;
            default: return 196;
            }

        case 0xf5:
        case 0xf6: {
            unsigned size = ((unsigned short)atom->type.bits & 0xfff);
            if (size == 2)
                return SchmdHasMemoryAccesses(atom, 0, 1) + 5;
            int latency = 4;
            if (size != 4) {
                if (specialCount(atom->src->next))
                    latency = 13;
                else
                    latency = 10;
            }
            return latency;
        }

        case 0x13e:
            if (((1u << baseType(atom->dst)) & 0x1e) && atom->dst->kind == KIND_REG)
                return 2;
            return 0;

        case 0x143:
        case 0x15e:
            if (SchmdHasMemoryAccesses(atom, 0, 1))
                return 2;
            return SchmdHasMemoryAccesses(atom, 1, 0) ? 1 : 0;

        case 0x15b:
        case 0x160:
            if (((unsigned short)atom->type.bits & 0xfff) != 2)
                return 0;
            return SchmdHasMemoryAccesses(atom, 0, 1) + 1;

        case 0x15f:
            if (SchmdHasMemoryAccesses(atom, 1, 0))
                return 1;
            return SchmdHasMemoryAccesses(atom, 0, 1) ? 2 : 0;

        case 0x163:
            if (((unsigned short)atom->src->type.bits & 0xfff) == 8)
                return 11;
            return SchmdHasMemoryAccesses(atom, 0, 1) + 5;

        case 0x1e2:
        case 0x1e4:
        case 0x1e5:
        case 0x1e6:
        case 0x1e7:
        case 0x1e8:
        case 0x1ea:
        case 0x1eb:
            if (specialCount(atom->src->next))
                return 0;
            return SchmdHasMemoryAccesses(atom, 0, 1) + 1;

        case 0x200: {
            // Like SchmdPortCallbacks, reload the second source to read the full constant.
            unsigned char kind = atom->src->next->kind;
            return (kind == KIND_INT_CONST
                && (kind == KIND_INT_CONST ? *(__int64 *)&(*(Tuple *volatile *)&atom->src->next)->field_28 : 0) == 1)
                ? 0 : 13;
        }

        case 0x203: {
            unsigned char kind = atom->src->next->kind;
            if (kind == KIND_INT_CONST
                && (kind == KIND_INT_CONST ? *(__int64 *)&(*(Tuple *volatile *)&atom->src->next)->field_28 : 0) == 1)
                return SchmdHasMemoryAccesses(atom, 1, 0) ? 6 : 4;
            return 11;
        }

        case 0x289:
            if (((unsigned short)atom->type.bits & 0xfff) != 4)
                return 10;
            return SchmdHasMemoryAccesses(atom, 1, 0) ? 3 : 1;

        case 0x28b:
            if (((unsigned short)atom->type.bits & 0xfff) != 4)
                return 8;
            return SchmdHasMemoryAccesses(atom, 1, 0) ? 3 : 1;

        default:
            __assume(0);
        }
    }

    // OpSchedInfoK8. Two of the cases 0x32d..0x334 are inferred: that table marks only 0x32d, 0x32e and 0x332, but the
    // original's search tree has two more values there with the same result (it splits at the middle value).
    unsigned opcode = atom->opcode;
    switch (opcode) {
    case 0x10:
        if (!SchmdHasMemoryAccesses(atom, 0, 1))
            return 11;
        if (((unsigned short)atom->type.bits & 0xfff) == 2)
            return 14;
        return 13;

    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15: {
        if (!SchmdHasMemoryAccesses(atom, 1, 0))
            return opcode == 0x12 ? 1 : 2;
        int extra;
        if (opcode == 0x12)
            extra = 0;
        else
            extra = 1;
        int fromRegister;
        if (atom->src->kind == KIND_INT_CONST)
            fromRegister = 0;
        else
            fromRegister = 1;
        return extra + 4 * (fromRegister + 1);
    }

    case 0x76:
        return 8 * ((unsigned short)atom->type.bits & 0xfff) + 8;

    case 0x7e:
    case 0x7f:
    case 0x129:
    case 0x12a:
    case 0x12b:
    case 0x13b:
        if (SchmdHasMemoryAccesses(atom, 0, 1))
            return 4;
        return SchmdHasMemoryAccesses(atom, 1, 0) ? 3 : 1;

    case 0xf3: {
        int mem = SchmdHasMemoryAccesses(atom, 0, 1);
        return mem + 8 * ((unsigned short)atom->type.bits & 0xfff) + 10;
    }

    case 0xf4:
    case 0xf5:
    case 0xf6:
    case 0x163:
    case 0x4f6:
    case 0x4f7:
    case 0x4f8: {
        int mem = SchmdHasMemoryAccesses(atom, 0, 1);
        switch ((unsigned short)atom->type.bits & 0xfff) {
        case 1:
        case 4: return (mem + 1) * 3;
        case 2: return 3 * mem + 4;
        default: return 3 * mem + 5;
        }
    }

    case 0x114:
        if (((unsigned short)atom->dst->type.bits & 0xfff) == 2)
            return 4;
        return 3;

    case 0x13c:
    case 0x142:
    case 0x326:
    case 0x32a:
        return SchmdHasMemoryAccesses(atom, 1, 0) + 2;

    case 0x13d:
    case 0x141:
    case 0x327: {
        int read = SchmdHasMemoryAccesses(atom, 0, 1);
        int write = SchmdHasMemoryAccesses(atom, 1, 0);
        return 2 * read + write + 2;
    }

    case 0x13e:
        if (SchmdHasMemoryAccesses(atom, 1, 0))
            return 2;
        if (atom->src->kind == KIND_REG) {
            unsigned type = baseType(atom->src);
            if (type == 1 || type == 2)
                return 9;
        }
        return 4;

    case 0x143:
    case 0x15e:
    case 0x15f:
    case 0x32b:
    case 0x344:
    case 0x345: {
        int write = SchmdHasMemoryAccesses(atom, 1, 0);
        int read = SchmdHasMemoryAccesses(atom, 0, 1);
        return 2 * write + 5 * read + 2;
    }

    case 0x145:
    case 0x148:
    case 0x32d:
    case 0x32e:
    case 0x330:
    case 0x332:
    case 0x334:
        return 2 * SchmdHasMemoryAccesses(atom, 0, 1) + 2;

    case 0x154:
    case 0x155:
    case 0x159:
    case 0x15a:
    case 0x33e:
    case 0x33f:
    case 0x342:
    case 0x343:
        return SchmdHasMemoryAccesses(atom, 0, 1) + 2;

    case 0x158:
        if (atom->dst->kind == KIND_REG && (RegAttrib[atom->dst->reg->field_20] & 2))
            return atom->src->kind != KIND_REG ? 10 : 8;
        return 4;

    case 0x200:
    case 0x203: {
        int mem = SchmdHasMemoryAccesses(atom, 1, 0);
        if (atom->src->kind != KIND_INT_CONST)
            return mem + 6;
        if ((unsigned char)atom->src->field_28 == 1)
            return 3 * mem + 1;
        return mem + 7;
    }

    default:
        __assume(0);
    }
}
