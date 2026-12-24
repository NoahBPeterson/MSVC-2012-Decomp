// @ 0x10191ac0 open 92% regalloc: with value ebx, from esi and owner edi forced (each also prio first), then ref edx, symbol ecx, leafType eax, sym edx and current esi (both prio first), kind cl and the first load of dst eax, every block has the original's instructions but one: the original copies the symbol to a second register (mov eax, ecx) before the tests of kinds 5 and 6; an __assume or copyprop off does not keep that copy. MakeFloatConst's copied type needs its stack pointer in esi, and the block order is left
// Puts the callee's return value where the call used its result (inline.obj).
#include "rewrite_b177.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

Tuple *SubstituteReturnExpr(Tuple *instr, Tuple *&value)
{
    Tuple *use;
    Tuple *owner = Tuple::FindUseSym(instr, instr->dst->sym, &use);
    Tuple *from = value;
    switch (from->kind) {
    case KIND_REG:
        _ReadWriteBarrier();                        // two cases, not one: the original tests each kind
    case KIND_SYM: {
        Tuple *result;
        if (from->type.bits == use->type.bits) {
            result = Tuple::ReplaceAndUnlinkSrc(owner, use, from);
            Tuple::Free(use);
        } else {
            tagSYM *sym = SymMakeEquiv(from->sym, use->type, use->type.Size(), 0);
            Tuple *current = value;
            unsigned char kind = current->kind;
            _ReadWriteBarrier();                    // the original loads the kind before the type
            TupleType leafType = use->type;
            Tuple *leaf;
            if (kind == KIND_SYM)
                leaf = Tuple::MakeSym(current->opcode, leafType, sym);
            else
                leaf = Tuple::MakeReg(OP_REG, leafType, sym, sym->base);
            result = Tuple::ReplaceSrc(owner, use, leaf);
            Tuple::Free(value);
            value = leaf;
        }
        if (IsRegOrSym(result)) {
            Tuple *def = result->sym->def;
            if (def) {
                Tuple::Unlink(def);
                def->rangeNumber += owner->rangeNumber;
                Tuple::InsertBefore(owner, def);
                MoveExpr(def, owner->rangeNumber);
            }
        }
        return owner;
    }
    case KIND_DATA_ADDR:
        if (use->operandFlags & 0x80) {
            Tuple *found;
            Tuple *ref = Tuple::FindMemRef(owner, use, &found);
            tagSYM *symbol = from->sym;
            unsigned long op;                       // use is set after the first test: the original stores it there
            if (SymKind(symbol) == 3) { use = ref; op = OP_AUTO_SYM; }
            else { use = ref; op = SymKind(symbol) == 4 || IsKind5Or6(symbol) ? OP_AUTO_SYM : OP_STATIC_SYM;
            }
            _ReadWriteBarrier();
            Tuple *leaf = Tuple::MakeSym(op, use->type, SymMakeEquiv(from->sym, use->type, ref->type.Size(), 0));
            leaf->isVolatile = Tuple::HasVolatile(use);
            (found == owner->dst ? Tuple::ReplaceDst : Tuple::ReplaceSrc)(owner, use, leaf);
            Tuple::Free(value);
            value = leaf;
        } else {
            Tuple::ReplaceSrc(owner, use, from);
        }
        return owner;
    case KIND_CODE_ADDR:
        break;
    case KIND_INT_CONST: {
        TupleType &type = use->type;
        if (!TupleType::EquivType(from->type, type)) {
            Tuple *leaf = Tuple::MakeIntConst(type, from->value);
            if (value->isGcPtrRef & 0x80)
                leaf->set_isGcPtrRef(1);
            Tuple::ReplaceSrc(owner, use, leaf);
            Tuple::Free(value);
            value = leaf;
            return owner;
        }
        break;
    }
    default:
        assert(g_10028228, 0x1f1b);
        __assume(0);
    case KIND_FLOAT_CONST: {
        TupleType &type = use->type;
        if (!TupleType::EquivType(from->type, type)) {
            Tuple *leaf = Tuple::MakeFloatConst(type, (s_realt *)&from->real);
            Tuple::ReplaceSrc(owner, use, leaf);
            Tuple::Free(value);
            value = leaf;
            return owner;
        }
        break;
    }
    }
    Tuple::ReplaceSrc(owner, use, from);
    return owner;
}
