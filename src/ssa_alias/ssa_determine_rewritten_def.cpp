// Finding or making the definition that stands for an aliased one once it is rewritten.
#include "tuple.h"
#include "context.h"
struct tagSYM;


enum tagMEMPOOL { MEMPOOL_0 = 0 };


// Reading the table through this keeps the reads apart, as the original has them.
static __forceinline Tuple *FirstDef(Tuple **variables, int variable)
{
    __assume(variables != 0);
    return variables[variable];
}

// Whether the instruction defines the variable already: a phi, or a copy from or to a tuple with the variable's name.
static __forceinline int FindDef(Tuple *instr, Tuple *leaf, Tuple **variables, int variable, Tuple *&def)
{
    def = 0;
    if (FirstDef(variables, variable)) {
        if (instr->opcode_u32 == 0x529) {
            if (instr->dst->next)
                def = instr->dst;
        } else if (leaf->ssaState == 2) {
            if (instr->opcode_u32 == 0x510) {
                Tuple *src = instr->src;
                if ((src->opcode_u32 == 0x4fc || src->opcode_u32 == 0x500) && src->sym == FirstDef(variables, variable)->sym)
                    def = src->ud_link;
            }
        } else if (instr->opcode_u32 == 0x512 || instr->opcode_u32 == 0x510) {
            Tuple *dst = instr->dst;
            if ((dst->opcode_u32 == 0x4fc || dst->opcode_u32 == 0x500) && dst->sym == FirstDef(variables, variable)->sym)
                def = dst;
        }
        if (def)
            return 1;
    }
    return 0;
}

// `variables` holds the first definition of each variable, or 0. Returns whether *result is a definition that the
// instruction has already.
// @ 0x10158800 forced 0,2,3,4,5,6,19,20,16,21,22,23,25,26,27,1,7,13,15,17,18,24,8,9,10,11,12/14~; frame align pad
int SsaDetermineRewrittenDef(Tuple *instr, Tuple *leaf, Tuple **variables, Tuple **result)
{
    TupleType type;
    int variable;
    if (leaf->kind == 7) {
        type = instr->type;
        variable = leaf->field_28;
    } else {
        CContext *state = &tlsContext;
        __assume(state != 0);
        type = leaf->type;
        variable = state->definitionHash[leaf->defNo];
    }
    Tuple *def;
    int found = FindDef(instr, leaf, variables, variable, def);
    if (!def) {
        Tuple *first = FirstDef(variables, variable);
        if (first) {
            def = Tuple::Copy(first, MEMPOOL_0);
            def->type = type;
        } else {
            def = Tuple::MakeTmpVar(type);
            variables[variable] = def;
        }
        def->set_ssa_DefNo(0);
        def->ssaState = 0;
        def->ud_link = 0;
    }
    *result = def;
    return found;
}
