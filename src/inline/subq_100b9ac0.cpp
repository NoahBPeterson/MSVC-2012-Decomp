// build: /Zc:wchar_t-
// Puts the actual argument where an inlinee's instruction uses the formal (inline.obj).
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "rewrite_b177.h"
#include "context.h"

// TupleType::Size without the cast to unsigned short.
static __forceinline unsigned short SizeOf(const TupleType &type) { return type.bits & 0xfff; }


// The next two read through a reference whose address is asserted. The assertion is always true and makes no code, but it
// keeps each read a value of its own: the original tests a kind and a def again where it has just read them.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char &kind = t->kind;
    __assume(&kind != 0);
    return kind;
}
static __forceinline Tuple *DefOf(tagSYM *sym) { Tuple *&def = sym->def; __assume(&def != 0); return def; }
// The kind in a register before its test. With KindOf in this place c2 loads the formal's type above the test.
static __forceinline unsigned char CheckedKind(Tuple *t) { __assume(t != 0); return t->kind; }
// Returns the mask, not a bool: the original keeps the and.
static __forceinline int IsAddress(Tuple *t)
{
    int mask = (1 << KindOf(t)) & 0x18;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void SetLine(Tuple *t)
{
    ((int &)tlsContext.savedLine) = tlsContext.line;
    tlsContext.line = t->line;
}
static __forceinline void RestoreLine() { tlsContext.line = ((int &)tlsContext.savedLine); }

static __forceinline void MoveDefBefore(Tuple *instr, Tuple *def)
{
    Tuple::Unlink(def);
    Tuple::InsertBefore(instr, def);
    MoveExpr(def, 0);
}

// @ 0x100b9ac0 forced 0,2,3,7,12,13,14,15,16,17,1,4,5,29,6,18,19,44,45,36,37,20,21,22,23,46,47,38,49,50,48,30,51,55/24,40,41,42,43,25,26,27,28,8,31,32,33,34,9,10,35,11,52,53,39,54; frame align pad; speed off; reg s1036 ecx; reg t850 eax; reg t861 eax; reg t868 ecx; reg t866 edx; reg t880 esi; prio t878 first; reg t862 ecx; cse L13 off; cse L29 off; counts entry=100000 v@4=2:300,4:200,6:200,12:100,10:50,15:20 fill
void RewriteFormal(Tuple *instr, Tuple *formal, Tuple *(*replace)(Tuple *, Tuple *, Tuple *))
{
    tagSYM *base = formal->sym->base;
    if (!base->field_1c)
        return;
    tagACTUAL *argument = (tagACTUAL *)base->field_34_sym;
    Tuple *actual = argument->value;
    if (!actual)
        return;
    if (formal->operandFlags & 0x80) {
        if (IsAddress(actual)) {
            Tuple *found;
            Tuple *ref = Tuple::FindMemRef(instr, formal, &found);
            unsigned long op = IsKind3Or4(actual->sym) || IsKind5Or6(actual->sym) ? OP_AUTO_SYM : OP_STATIC_SYM;
            Tuple *dst = instr->dst;                // read before the compare, as in the original
            (found == dst ? Tuple::ReplaceDst : Tuple::ReplaceSrc)(instr, ref,
                Tuple::MakeSym(op, ref->type, SymMakeEquiv(argument->value->sym, ref->type, SizeOf(ref->type), 0)));
            return;
        }
        if (KindOf(actual) == KIND_INT_CONST) {
            Tuple::ChangeLeafType(argument->value, formal->type);
            SetLine(instr);
            replace(instr, formal, Tuple::MakeTmpUnary(OP_COPY, argument->value->type, argument->value,
                                                       Tuple::InsertBefore, instr)->dst);
            RestoreLine();
            return;
        }
    }
    if (KindOf(formal) == KIND_DATA_ADDR) {
        unsigned long op = IsKind3Or4(actual->sym) || IsKind5Or6(actual->sym) ? OP_AUTO_SYM : OP_STATIC_SYM;
        tagSYM *sym = SymMakeEquiv(argument->value->sym, formal->sym->type, formal->sym->size_u, formal->sym->offset);
        actual = Tuple::MakeDataAddr(op, sym);
        if (sym->base->field_10)
            SymSetAddrTaken(sym);
        else
            sym->flags |= 2;
    }
    if (actual->type.bits == formal->type.bits) {
        replace(instr, formal, actual);
    } else {
        switch (actual->kind) {
        case KIND_REG:
        case KIND_SYM: {
            tagSYM *sym = SymMakeEquiv(actual->sym, formal->type, SizeOf(formal->type), formal->sym->offset);
            Tuple *leaf;
            if (CheckedKind(actual) == KIND_SYM)
                leaf = Tuple::MakeSym(actual->opcode, formal->type, sym);
            else
                leaf = Tuple::MakeReg(OP_REG, formal->type, sym, sym->base);
            replace(instr, formal, leaf);
            break;
        }
        case KIND_DATA_ADDR:
        case KIND_CODE_ADDR: {
            TupleType type = formal->type;          // the original has it before the call
            replace(instr, formal, actual)->type = type;
            break;
        }
        case KIND_6:
            actual->type = formal->type;
            replace(instr, formal, actual);
            break;
        case KIND_INT_CONST:
            replace(instr, formal, Tuple::MakeIntConst(formal->type, actual->value));
            break;
        case KIND_FLOAT_CONST:
            replace(instr, formal, Tuple::MakeFloatConst(formal->type, (s_realt *)&actual->real));
            break;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\inline.c", 0x1cbf);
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
