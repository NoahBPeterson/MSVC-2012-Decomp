// Replaces the uses of each formal by the address or constant recorded on it, walking the inlinee's body.
#include "func.h"
#include "block.h"
#include "inl_b226.h"
#include "context.h"

struct tagENTRY {
    char field_0[0x1c];
    Tuple *first;                                       // 0x1c
};
struct tagSYMBOL {
    char field_0[0x34];
    tagFUNC *func;                                      // 0x34
};
struct tagSCOPEREF {
    int field_0;
    tagSYMBOL *symbol;                                  // 0x04
};

tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

CHECKED_READ(field_44)

static __forceinline bool IsPogoOptimize()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->profileMode == 2;
}
static __forceinline unsigned OpcodeFor(tagSYM *sym)
{
    if (((volatile tagSYM *)sym)->kind == 4 || ((volatile tagSYM *)sym)->kind == 5 || ((volatile tagSYM *)sym)->kind == 3 || ((volatile tagSYM *)sym)->kind == 6)
        return 0x4fc;
    return 0x4fd;
}
static __forceinline unsigned short SizeOf(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

// @ 0x1008ba80 forced 0,48,1,2,5,7,8,46,47,9,10,11,12,13,15,26,30,31,45,49,14,16,17,21,22,23,24,3,4,18,19,20,25,6/27,28,29,32,33,34,35,36,37,38,39,40,41,42,43,44; spill _next$1; prio _next$1 first
void SubstituteActualAddresses(Tuple *t, int depth)
{
    for (t = t->next; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode_u32 == 0x579) {
            SubstituteActualAddresses((*((tagSCOPEREF *)t->scope)->symbol->func->blocks_block)->first, depth);
            continue;
        }
        if (t->opcode_u32 == 0x58d) {
            SubstituteActualAddresses((Tuple *)t->scope, depth); // here the field is the head of a list
            continue;
        }
        Tuple *next;
        for (Tuple *leaf = t->src; leaf; leaf = next) {
            next = leaf->next;
            if (leaf->kind != KIND_SYM || leaf->sym->kind != 5)
                continue;
            Tuple *actual = (Tuple *)leaf->sym->base->field_34_p;
            if (!actual)
                continue;
            if (actual->kind == KIND_ADDR) {
                tagSYM *base = actual->sym->base;
                if (Read_field_44(base) == 0 || Read_field_44(base) > depth)
                    base->field_44 = depth;
            }
            if (leaf->isMemRefReg) {
                if (KindIn(actual, 0x18)) {
                    Tuple *list;
                    Tuple *ref = Tuple::FindMemRef(t, leaf, &list);
                    int saved = actual->sym->base->field_44;
                    tagSYM *sym = SymMakeEquiv(actual->sym, ref->type, SizeOf(ref), 0);
                    sym->field_44 = saved;
                    actual->sym->base->field_44 = saved;
                    unsigned op = OpcodeFor(actual->sym);
                    Tuple *direct = Tuple::MakeSym(op, ref->type, sym);
                    direct->isVolatile = Tuple::HasVolatile(ref);
                    Tuple::SetManagedInfoFromTuple(direct, ref);
                    Tuple *dst = t->dst;
                    (list == dst ? Tuple::ReplaceDst : Tuple::ReplaceSrc)(t, ref, direct);
                } else {
                    Tuple *copy = Tuple::MakeTmpUnary(0x510, actual->type, actual, Tuple::InsertBefore, t);
                    Tuple::ReplaceSrc(t, leaf, copy->dst);
                }
            } else {
                if (IsPogoOptimize() && t->kind == KIND_CALL && actual->kind == KIND_DATA_ADDR)
                    ((tagCALLINFO *)t->call)->field_4a |= 4;
                Tuple::ReplaceAndUnlinkSrc(t, leaf, actual);
                Tuple::Free(leaf);
            }
            if (IsPogoOptimize() && actual->kind == KIND_CONST && t->opcode_u32 == 0x53d) {
                Tuple *use = Tuple::FindUse(t, 0);
                unsigned char useKind = use->kind;
                __assume(use != 0);
                if (useKind == KIND_BRANCH &&
                    (use->field_3c || use->opcode_u32 == 0x54d ||
                     (use->opcode_u32 > 0x5bb && use->opcode_u32 < 0x71d && use->opcode_u32 != 0x627 && use->opcode_u32 != 0x63f &&
                      use->opcode_u32 != 0x6ae && use->opcode_u32 != 0x6af))) {
                    if (((tagCALLINFO *)use->call)->site->flags & 1)
                        ((tagCALLINFO *)use->call)->flags |= 0x1000;
                }
            }
        }
    }
}
