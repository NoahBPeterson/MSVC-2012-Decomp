// Finding or making the definition that stands for an aliased one once it is rewritten.
#include "context.h"
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

enum tagMEMPOOL { MEMPOOL_0 = 0 };

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e[2];                           // 0x0e
    TupleType type;                                     // 0x10
    unsigned ssaState : 2;                              // 0x14
    unsigned defNo : 30;                                // 0x14, the number of the definition, 0: none
    Tuple *ud_link;                                     // 0x18
    int field_1c[2];                                    // 0x1c
    tagSYM *sym;                                        // 0x24
    int field_28;                                       // 0x28
    int field_2c;                                       // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeTmpVar(TupleType type);
    void __thiscall set_ssa_DefNo(unsigned value);
};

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
        if (instr->opcode == 0x529) {
            if (instr->dst->next)
                def = instr->dst;
        } else if (leaf->ssaState == 2) {
            if (instr->opcode == 0x510) {
                Tuple *src = instr->src;
                if ((src->opcode == 0x4fc || src->opcode == 0x500) && src->sym == FirstDef(variables, variable)->sym)
                    def = src->ud_link;
            }
        } else if (instr->opcode == 0x512 || instr->opcode == 0x510) {
            Tuple *dst = instr->dst;
            if ((dst->opcode == 0x4fc || dst->opcode == 0x500) && dst->sym == FirstDef(variables, variable)->sym)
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
