// Counting the arguments of a call that are addresses or constants, which can be put in place of the inlinee's formals.
#include "inl_b226.h"

struct tagFUNC {
    int field_0;
    tagSYMBOL *result;                                  // 0x04  the formal for a returned structure
    char field_8[0xdc];
    unsigned flags;                                     // 0xe4
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
struct TLSSTATE {
    char field_0[0x123f4];
    int linkTime;
};
extern __declspec(thread) TLSSTATE tls_0;

tagSYM *SSGetBESym(tagSYMBOL *symbol);

// @ 0x10095a00 forced 0,3,8,10,11,12,15,16,17,26,27~,34,32,31,13,14,2,28,30,25~,4,5,6,7,22,23,24,19,20,9,1,18,21/29,33; counts entry=1000 bi@9.0=0:0:0 bi@65.0=0:0:0 fill; speed off; reg _arg$2 eax; reg _arg$3 eax
int NumActualAddresses(tagFUNC *func, Tuple *entry, Tuple *call)
{
    int count = 0;
    if (func->flags & 0x40)
        return 0;
    tagSYMBOL *result = func->result;
    Tuple *arg = call->src;
    if (result) {
        for (arg = arg->next; arg; arg = arg->next) {
            if (IsReg(arg) && Read_def(Read_sym(arg))) {
                Tuple *def = Read_def(Read_sym(arg));
                if (def->opcode == OP_ASSIGN || def->opcode == OP_LDOBJ)
                    break;
            }
        }
        Tuple *actual = arg->sym->def->src;
        if (actual->kind == KIND_ADDR)
            SSGetBESym(result)->actual = actual;
        arg = arg->next;
    } else {
        arg = arg->next;
    }
    for (Tuple *formal = entry->formals; arg; arg = arg->next) {
        if (((1 << arg->kind) & 6) && arg->sym->def) {
            Tuple *def = arg->sym->def;
            if (def->opcode == OP_ASSIGN || def->opcode == OP_LDOBJ) {
                Tuple *actual = def->src;
                if ((((1 << actual->kind) & 0x18) || actual->kind == KIND_CONST) &&
                    !(tls_0.linkTime && actual->kind == KIND_DATA_ADDR && (actual->symbol->flags & 0x40))) {
                    count++;
                    formal->sym->actual = actual;
                } else {
                    formal->sym->actual = 0;
                }
                formal = formal->next;
            }
        }
    }
    return count;
}
