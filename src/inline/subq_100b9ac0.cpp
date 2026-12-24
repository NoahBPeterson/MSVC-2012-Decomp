// @ 0x100b9ac0 open 95% layout: the profile splits the switch on the kind of the actual (7 is tested first, then 6, 8 and the default moved away). Written as ifs in that order, with counts entry=1000 fill, speed off, frame align pad, formal in ebx, actual in edi and instr in esi, the instructions follow the original until instr is reloaded into ebx and the type is kept in esi, which no reg line gave
// Puts the actual argument where an inlinee's instruction uses the formal (inline.obj).
#include "rewrite_b177.h"

extern __declspec(thread) int tls_dcbc;             // the line new tuples get
extern __declspec(thread) int tls_dcc0;             // that line, saved

static __forceinline void SetLine(Tuple *t)
{
    tls_dcc0 = tls_dcbc;
    tls_dcbc = t->line;
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline Tuple *DefOf(tagSYM *sym) { __assume(sym != 0); return sym->def; }
// Returns the mask, not a bool: the original keeps the and.
static __forceinline int IsAddress(Tuple *t)
{
    int mask = (1 << t->kind) & 0x18;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline void RestoreLine() { tls_dcbc = tls_dcc0; }

static __forceinline void MoveDefBefore(Tuple *instr, Tuple *def)
{
    Tuple::Unlink(def);
    Tuple::InsertBefore(instr, def);
    MoveExpr(def, 0);
}

void RewriteFormal(Tuple *instr, Tuple *formal, Tuple *(*replace)(Tuple *, Tuple *, Tuple *))
{
    tagSYM *symbol = formal->sym;
    tagSYM *base = symbol->base;
    if (!base->references)
        return;
    tagACTUAL *argument = base->actual;
    Tuple *actual = argument->value;
    if (!actual)
        return;
    if (formal->operandFlags & 0x80) {
        if (IsAddress(actual)) {
            Tuple *found;
            Tuple *ref = Tuple::FindMemRef(instr, formal, &found);
            unsigned long op = SymOpcode(actual->sym);
            Tuple *dst = instr->dst;
            Tuple *(*put)(Tuple *, Tuple *, Tuple *) = Tuple::ReplaceDst;
            if (found != dst)
                put = Tuple::ReplaceSrc;
            put(instr, ref, Tuple::MakeSym(op, ref->type,
                                           SymMakeEquiv(argument->value->sym, ref->type, ref->type.Size(), 0)));
            return;
        }
        if (actual->kind == KIND_INT_CONST) {
            Tuple::ChangeLeafType(argument->value, formal->type);
            SetLine(instr);
            replace(instr, formal, Tuple::MakeTmpUnary(OP_COPY, argument->value->type, argument->value,
                                                       Tuple::InsertBefore, instr)->dst);
            RestoreLine();
            return;
        }
    }
    if (KindOf(formal) == KIND_DATA_ADDR) {
        unsigned long op = SymOpcode(actual->sym);
        tagSYM *sym = SymMakeEquiv(argument->value->sym, symbol->type, symbol->size, symbol->offset);
        actual = Tuple::MakeDataAddr(op, sym);
        if (sym->base->addressTaken)
            SymSetAddrTaken(sym);
        else
            sym->field_9 |= 2;
    }
    if (actual->type.bits == formal->type.bits) {
        replace(instr, formal, actual);
    } else {
        switch (actual->kind) {
        case KIND_REG:
        case KIND_SYM: {
            tagSYM *sym = SymMakeEquiv(actual->sym, formal->type, formal->type.Size(), symbol->offset);
            Tuple *leaf;
            if (KindOf(actual) == KIND_SYM)
                leaf = Tuple::MakeSym(actual->opcode, formal->type, sym);
            else
                leaf = Tuple::MakeReg(OP_REG, formal->type, sym, sym->base);
            replace(instr, formal, leaf);
            break;
        }
        case KIND_DATA_ADDR:
        case KIND_CODE_ADDR:
            { unsigned bits = formal->type.bits; replace(instr, formal, actual)->type.bits = bits; }
            break;
        case KIND_6:
            actual->type.bits = formal->type.bits;
            replace(instr, formal, actual);
            break;
        case KIND_INT_CONST:
            replace(instr, formal, Tuple::MakeIntConst(formal->type, actual->value));
            break;
        case KIND_FLOAT_CONST:
            replace(instr, formal, Tuple::MakeFloatConst(formal->type, (s_realt *)&actual->real));
            break;
        default:
            assert(g_10028228, 0x1cbf);
            __assume(0);
        }
    }
    if (IsRegOrSym(actual)) {
        Tuple *def = actual->sym->def;
        if (def) {
            MoveDefBefore(instr, def);
            return;
        }
    }
    if (actual->kind == KIND_6 && IsRegOrSym(actual->src) && DefOf(actual->src->sym))
        MoveDefBefore(instr, DefOf(actual->src->sym));
}
