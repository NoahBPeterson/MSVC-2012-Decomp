// Replaces the uses of each formal by the address or constant recorded on it, walking the inlinee's body.
#include "inl_b226.h"

struct tagFUNC {
    char field_0[8];
    struct tagENTRY **entry;                            // 0x08
};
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
    char field_8[0x14];
    Tuple *first;                                       // 0x1c
};
struct TLSSTATE {
    char field_0[0x10734];
    int pogo;                                           // 0x1073c of the thread's block
};
extern __declspec(thread) TLSSTATE tls_8;

tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

CHECKED_READ(depth)

static __forceinline bool IsPogoOptimize()
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    return state->pogo == 2;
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

// @ 0x1008ba80 open 93% regalloc: with layout 0,48,1,2,5,7,8,46,47,9,10,11,12,13,15,26,30,31,45,49,14,16,17,21,22,23,24,3,4,18,19,20,25,6/27,28,29,32,33,34,35,36,37,38,39,40,41,42,43,44 and slots next -20, list -16, sym -12 only 3 bytes differ: at the end of the inner loop the original loads next into eax and copies it to esi, ours loads esi and copies it to eax; reg, spill, prio and copyprop on next, a volatile next and seven spellings of the loop did not give it
void SubstituteActualAddresses(Tuple *t, int depth)
{
    for (t = t->next; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x579) {
            SubstituteActualAddresses((*t->scope->symbol->func->entry)->first, depth);
            continue;
        }
        if (t->opcode == 0x58d) {
            SubstituteActualAddresses(t->scope->first, depth);
            continue;
        }
        Tuple *next;
        for (Tuple *leaf = t->src; leaf; leaf = next) {
            next = leaf->next;
            if (leaf->kind != KIND_SYM || leaf->sym->kind != 5)
                continue;
            Tuple *actual = leaf->sym->base->actual;
            if (!actual)
                continue;
            if (actual->kind == KIND_ADDR) {
                tagSYM *base = actual->sym->base;
                if (Read_depth(base) == 0 || Read_depth(base) > depth)
                    base->depth = depth;
            }
            if (leaf->isBase) {
                if (KindIn(actual, 0x18)) {
                    Tuple *list;
                    Tuple *ref = Tuple::FindMemRef(t, leaf, &list);
                    int saved = actual->sym->base->depth;
                    tagSYM *sym = SymMakeEquiv(actual->sym, ref->type, SizeOf(ref), 0);
                    sym->depth = saved;
                    actual->sym->base->depth = saved;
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
                    t->call->field_4a |= 4;
                Tuple::ReplaceAndUnlinkSrc(t, leaf, actual);
                Tuple::Free(leaf);
            }
            if (IsPogoOptimize() && actual->kind == KIND_CONST && t->opcode == 0x53d) {
                Tuple *use = Tuple::FindUse(t, 0);
                unsigned char useKind = use->kind;
                __assume(use != 0);
                if (useKind == KIND_BRANCH &&
                    (use->field_3c || use->opcode == 0x54d ||
                     (use->opcode > 0x5bb && use->opcode < 0x71d && use->opcode != 0x627 && use->opcode != 0x63f &&
                      use->opcode != 0x6ae && use->opcode != 0x6af))) {
                    if (use->call->site->flags & 1)
                        use->call->flags |= 0x1000;
                }
            }
        }
    }
}
