// Lowers va_start: stores the address behind the last named argument in the argument list variable.
#include "expand_memory.h"
#include "context.h"

// @ 0x101ae190 forced 0,2,5,6,10,11,12,14,1/3,4,7,8,9,13
Tuple *CgiVaStart(Tuple *instr, Tuple **args)
{
    tagSYM *first;
    Tuple *last = args[1];
    if (last->kind == 7) {
        first = args[2]->sym;
    } else {
        tagSYM *sym;
        if (last->kind == 3 || last->kind == 2)
            sym = last->sym;
        else
            sym = last->src->sym;
        CContext *state = &tlsContext;
        __assume(state != 0);
        if (state->module->flags_398 & 0x78000000) {
            if (sym->storage != 5 && sym->storage != 4)
                sym = Tuple::FindDefSym(instr->src->next->sym->def, sym, 0)->src->sym;
        }
        first = SymMakeEquiv(sym, g_103fa5bc, 8, 8);
    }
    if (IsKind(args[0], 3)) {
        tagSYM *list = SymMakeEquiv(Read_sym(args[0]), g_103fa5bc, 8, 0);
        return Tuple::MakeUnary(0x114, g_103fa5bc, Tuple::MakeSym(SymExtractOpcode[list->storage], g_103fa5bc, list),
                                Tuple::MakeDataAddr(0x4fc, first), Tuple::InsertBefore, instr);
    }
    return Tuple::MakeUnary(0x114, g_103fa5bc, Tuple::MakeIndir(0x4fe, g_103fa5bc, 0, 0, args[0], 0, 1, 0xff),
                            Tuple::MakeDataAddr(0x4fc, first), Tuple::InsertBefore, instr);
}
