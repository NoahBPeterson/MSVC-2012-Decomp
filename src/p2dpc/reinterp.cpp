#include "tuple.h"
extern TupleType g_103fa598;

struct tagSYM {
    TupleType type;
    char pad[8];
    tagSYM *name;
};
class DPCCodeEmitter {
protected:
    static int UseArray(tagSYM *);
    void GenReinterpreter(TupleType);
    void GenReinterpreter(Tuple *);
    int GenSrcOprReinterpreter(Tuple *);
    int GenDstOprReinterpreter(Tuple *);
};

// @ 0x10232690 forced frame align pad
void DPCCodeEmitter::GenReinterpreter(Tuple *t)
{
    if (UseArray(t->sym->name))
        GenReinterpreter(g_103fa598);
    else
        GenReinterpreter(t->sym->type);
}

// @ 0x10232bd0 exact
int DPCCodeEmitter::GenSrcOprReinterpreter(Tuple *t)
{
    int result = 0;
    unsigned type = t->type.bits;
    if ((1u << t->kind) & 6) {
        tagSYM *sym = t->sym->name;
        if (UseArray(sym)) {
            if (type != 0x2004) {
                GenReinterpreter(TupleType(type));
                result = 1;
            }
        } else if (sym->type.bits != type) {
            GenReinterpreter(TupleType(type));
            result = 1;
        }
    }
    return result;
}

// @ 0x1022f9f0 forced prio this first; reg this ebx; reg result edi; reg t178 eax; reg s15 ecx
int DPCCodeEmitter::GenDstOprReinterpreter(Tuple *t)
{
    int result = 0;
    unsigned type = t->type.bits;
    if (UseArray(t->sym->name)) {
        if (type != 0x2004) {
            GenReinterpreter(g_103fa598);
            result = 1;
        }
    } else if (t->sym->type.bits != type) {
        GenReinterpreter(t->sym->type);
        result = 1;
    }
    return result;
}
