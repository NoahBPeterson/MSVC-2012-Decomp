// build: ltcg /Ob1
#include "symbol.h"
#include "tuple.h"

struct tagSYMBOL {
    char field_0[0x36];
    unsigned char flags;
};
struct SymbolInfo {
    unsigned field_0;
    tagSYMBOL *symbol;
};

// Keep the wpautl callee visible: LTCG can leave number in edx across it.
__declspec(noinline) int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->info_c->symbol;
    return symbol && (symbol->flags & 0x20);
}

// @ 0x1019de90 forced 0,6,7,1,2,3,4,5
int WpaLeafIsSSAGlobArg(Tuple *leaf, unsigned *number)
{
    if ((leaf->operandFlags & 0x20000) && leaf->kind == 2 && WpaSymIsGlobal(leaf->sym)) {
        Tuple *def = leaf->ud_link;
        if (def) {
            unsigned id = (unsigned)def->field_14 >> 2;
            if (id) {
                *number = id;
                return 1;
            }
        }
    }
    return 0;
}
