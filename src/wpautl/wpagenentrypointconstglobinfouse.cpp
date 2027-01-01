// build: ltcg /Ob1
// Assigns the known values of the globals in a set at the entry of a function.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagBV;
struct tagSYMTAB;
extern tagSYMTAB Symtab0;
extern const unsigned long SymExtractOpcode[];
unsigned long SbvNext(tagBV *);
tagSYMBOL *symtablook(tagSYMTAB *, unsigned long);
tagSYM *SymMakeUserVar(tagSYMBOL *);
Tuple *WpaConstructGlobInitValue(tagFUNC *, tagSYM *);
// @ 0x1012ce20 forced 0,1,3,5,14,6,7,8,9,11,12,13,10,15,4/2
// Finds the next tuple of a kind.
__declspec(noinline) Tuple *Tuple::FindNext(Tuple *t, unsigned char kind)
{
    t = t->next;
    while (t && t->kind != kind)
        t = t->next;
    return t;
}
void WpaGenEntryPointConstGlobInfoUse(tagFUNC *func, tagBV *globals)
{
    Tuple *entry = Tuple::FindNext((*func->blocks_block)->first, 0x17);
    Tuple *where = Tuple::FindNext(entry, 0x16);
    while (where) {
        if (where->opcode == 0x598)
            break;
        where = Tuple::FindNext(where, 0x16);
    }
    if (!where)
        where = entry;
    for (unsigned long n = SbvNext(globals); n != -1; n = SbvNext(0)) {
        tagSYMBOL *symbol = symtablook(&Symtab0, n);
        tagSYM *sym = SymMakeUserVar(symbol);
        if (symbol->storage == 1 && ((symbol->bits & 0x1f) == 3 || (symbol->bits & 0x1f) == 4 || (symbol->bits & 0x1f) == 0xc))
            sym->field_b |= 0x20;
        Tuple *value = WpaConstructGlobInitValue(func, sym);
        if (value)
            Tuple::MakeUnary(0x510, sym->type, Tuple::MakeSym(SymExtractOpcode[sym->kind], sym->type, sym), value,
                             Tuple::InsertAfter, where);
    }
}
