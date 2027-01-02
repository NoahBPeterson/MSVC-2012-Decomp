#include "builder_types.h"
#include "context.h"

tagSYM *SymMakeTmpReg(TupleType);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
extern const int Vex_Opcodes[];

// @ 0x1004b890 forced 0,1,2,3,5,4; frame align pad
tagSYM *Tuple::SetRenameTmpSym(tagSYM *sym)
{
    tagSYM *base = sym->base;
    if (!base->rename)
        base->rename = SymMakeTmpReg(base->type);
    if (sym->size_u)
        return SymMakeEquiv(base->rename, sym->type, sym->size_u, sym->offset - sym->base->offset);
    return base->rename;
}

// @ 0x10150fa0 exact
Tuple *Tuple::MakePhysRegTmpReg(unsigned long, TupleType type)
{
    // The linked function is specialized for physical register 353.
    CContext *state = &tlsContext;
    __assume(state != 0); // Keep the TLS base adjustment separate from the load.
    RegisterEntry *reg = &((RegisterEntry *&)state->registers)[353];
    tagSYM *tmp = SymMakeTmpReg(type);
    return MakeReg(0x4fb, type, tmp, (tagSYM *)reg);
}

// @ 0x100ef650 forced 0,3,4,1,2
void Tuple::MarkAsManagedPtrType(Tuple *t)
{
    if (tlsContext.module->flags_398_u8 & 2) {
        t->set_isGcPtrRef(1);
        if ((1u << t->kind) & 0xe)
            t->sym->flags_a |= 0x40;
    } else {
        t->set_isRefPtr(1);
    }
}

// @ 0x1012dc20 forced 0,1,3,2
__int64 Tuple::MaxValForType(TupleType type)
{
    if ((type.bits & 0x1f000) == 0x1000)
        return (1i64 << ((type.bits & 0xfff) * 8 - 1)) - 1;
    return FixIval(-1, type);
}

// @ 0x100c0750 forced 0,3,4/1,2
unsigned long MapOpcode(unsigned long opcode)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->module->vex && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}
