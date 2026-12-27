#include "tuple.h"
#include "accessors.h"
#include "context.h"

struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned flags;
    tagSYM *base;
    char field_10[8];
    Tuple *definition;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
struct Subscript;
bool VECT_SameArrayBaseAndSubscripts(Subscript *, Subscript *);
int WpaSymbolIsKilledBeforeDynInitializers(tagSYMBOL *);
Tuple *ItfDefInRange(Tuple *, Tuple *, Tuple *);
Tuple *MscNewLeafForLVO(Tuple *, Tuple *, tagSYM *, tagSYM *, int);

// @ 0x1016a400 forced 0,1,3,4,5,6,7,8,9,10,2,11,12
int MscInterferesWithInitializers(Tuple *leaf)
{
    if (Ltcg.value) {
        tagSYM *sym = 0;
        if ((1u << leaf->kind) & 0x60)
            sym = leaf->src->sym;
        else if (leaf->kind == 2)
            sym = leaf->sym;
        if (sym && sym->base->symbol && WpaSymbolIsKilledBeforeDynInitializers(sym->base->symbol))
            return 1;
    }
    if (tlsContext.initializerCall)
        return ItfDefInRange(tlsContext.initializerCall, tlsContext.initializerCall, leaf) != 0;
    return 0;
}

// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md).
static __forceinline int mscRegKindMask(Tuple *operand)
{
    int mask = (1u << operand->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

CHECKED_READ(definition)
CHECKED_READ(opcode)

// @ 0x10193300 forced 0,1,2,3,4,5,6,7,8,9,11,13,12,10; frame align pad; reg _last$1 esi; reg s22 eax
int MscDestructorForSym(Tuple *list, tagSYM *sym)
{
    Tuple *last = 0;
    for (Tuple *t = list; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            last = t;
    if (last && last->kind == 14) {
        Tuple *arg = last->src->next;
        if (arg && mscRegKindMask(arg) && Read_definition(arg->sym)) {
            Tuple *def = Read_definition(arg->sym);

            if (Read_opcode(def) == 0x50d || Read_opcode(def) == 0x524)

                return MscNewLeafForLVO(def, def->src, sym, 0, 0) != 0;
        }
    }
    return 0;
}

// @ 0x10193380 forced 0,1,3,4,5,7,8,2,6
int MscReplaceLeafsForLVO(Tuple *instr, tagSYM *old, tagSYM *replacement)
{
    int changed = 0;
    Tuple *next;
    for (Tuple *p = instr->src; p; p = next) {
        next = p->next;
        Tuple *leaf = MscNewLeafForLVO(instr, p, old, replacement, 1);
        if (leaf) {
            Tuple::ReplaceSrc(instr, p, leaf);
            changed = 1;
        }
    }
    for (Tuple *p = instr->dst; p; p = next) {
        next = p->next;
        Tuple *leaf = MscNewLeafForLVO(instr, p, old, replacement, 1);
        if (leaf) {
            Tuple::ReplaceDst(instr, p, leaf);
            changed = 1;
        }
    }
    return changed;
}

// @ 0x101a91d0 forced 0,1,9,2,8,3,4,5,6,7
bool MscQuestionMatchLhs(Tuple *a, Tuple *b)
{
    Tuple *left = a->dst, *right = b->dst;
    if (!Tuple::CmpLeafs(left, right))
        return true;
    if (((unsigned char &)tlsContext.tls_f5d5) && left->kind == 6 && right->kind == 6 && a->field_14 && b->field_14 &&
        VECT_SameArrayBaseAndSubscripts((Subscript *)a->field_14, (Subscript *)b->field_14))
        return true;
    return false;
}

// @ 0x100ccf40 forced 0,5,6,9,10,1/7,8,2,3,4
int MscCheckSymSizeConstraint(Tuple *instr, Tuple *leaf, int *)
{
    if (instr->opcode == 0x1b2) {
        if (leaf == instr->dst && ((unsigned short)leaf->type.bits & 0xfff) != 2)
            return 0;
    } else if (instr->opcode == 0x250 || instr->opcode == 0x375) {
        if (leaf == instr->dst && ((unsigned short)leaf->type.bits & 0xfff) != 1)
            return 0;
    }
    return 1;
}
