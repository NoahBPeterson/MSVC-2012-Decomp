// Copies a symbol into the outlined function's table and moves or copies what it names there.
#include "func.h"
#include "fesymbol.h"
#include "module.h"
#include "context.h"
struct tagSYMTAB;
struct tagBESYMTAB;
struct SymbolRef { int field_0; SymbolRef *next; unsigned long hash; };
struct SymbolList { int field_0; SymbolRef *first; };
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[8];
    tagSYM *next;
    char field_14[0x25];
    char field_39, field_3a, field_3b;
    int field_3c;
    tagSYM *copy;
};
tagSYMBOL *symlook(unsigned long, tagMOD *);
tagSYMBOL *symlookglobal(unsigned long, tagMOD *);
void symcopy(tagSYMBOL *, tagSYMTAB *);
void symmove(tagSYMBOL *, tagSYMTAB *, tagSYMTAB *);
tagSYM *SymCopyToSymtab(tagSYM *, tagBESYMTAB *);
// @ 0x101de250 forced frame align pad; reg t321 eax; reg t323 eax
void OtlCopyUnsharedSymbol(tagSYM *sym, tagFUNC *from, tagFUNC *to, tagBESYMTAB *table)
{
    for (tagSYM *member = sym->next; member; member = member->next) {
        member->field_39 = sym->field_39;
        member->field_3a = sym->field_3a;
        member->field_3b = sym->field_3b;
    }
    tagSYM *copy = SymCopyToSymtab(sym, table);
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->module->flags & 0x400000) {
        tagSYMBOL *symbol = sym->symbol;
        if (symbol) {
            if (symbol->flags & 0x400) {
                if (!symlookglobal(symbol->hash, symbol->mod))
                    symmove(symbol, from->symtab, to->symtab);
            } else if (symbol->flagsLow & 0x80) {
                for (SymbolRef *ref = ((SymbolList *)symbol->def_37)->first; ref; ref = ref->next) {
                    tagSYMBOL *found = symlook(ref->hash, symbol->mod);
                    if (found && (found->flags & 0x400) && !symlookglobal(found->hash, found->mod))
                        symcopy(found, to->symtab);
                }
            }
        }
    }
    do {
        sym->copy = copy;
        sym = sym->next;
        copy = copy->next;
    } while (sym);
}
