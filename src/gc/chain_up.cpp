#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYM {
    char field_0[8];
    unsigned char kind, field_9, flags;
    char field_b[13];
    Tuple *definition;
};

// @ 0x100ef440 forced 0,1,2,3,4,5,28,6,9,10,11,12,13,14,15,16,18,20,21,22,23,25,26,27,7,8,17,19,24
int GCSetGCPtrRefonSDSUChainUpwards(Tuple *instr)
{
    int changed = 0;
    switch ((unsigned)instr->opcode) {
    case 0x50d: case 0x510:
        if (instr->src->kind == 7 && !*reinterpret_cast<__int64 *>(&instr->src->field_28)) {
            instr->src->set_isGcPtrRef(1);
            instr->dst->set_isGcPtrRef(1);
        }
        break;
    case 0x512: case 0x513: case 0x53d:
        break;
    default:
        return 0;
    }
    for (Tuple *p = instr->src; p; p = p->next) {
        if (p->kind != KIND_REG || !p->reg || p->sym->kind != 3 ||
            !p->sym->definition || (p->operandFlags & 0x80))
            continue;
        if (!(p->sym->flags & 0x40)) {
            changed = 1;
            p->sym->flags |= 0x40;
        }
        if (!(p->sym->definition->flags & 0x80)) {
            changed = 1;
            p->sym->definition->set_isGcPtrRef(1);
        }
        tagSYM *sym = p->sym;
        if ((1u << sym->definition->dst->kind) & 6) {
            _ReadWriteBarrier(); // The recursive call reloads the definition from the same symbol.
            changed = GCSetGCPtrRefonSDSUChainUpwards(sym->definition) || changed;
        }
    }
    return changed;
}
