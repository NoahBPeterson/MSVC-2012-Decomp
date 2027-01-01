// @ 0x1005f0e0 forced 0,1,8,9,18,39,2,40,19,20,21,22,23,24,30,31,32,33,34,35,36,38,3,4,5,6,7,25,10/11,12,13,14,15,16,17,26,27,28,29,37; frame align pad; conv ?db_frameproc_update@DebugSSymbols@DebugInfoClasses@@AAEXPAUtagSYMBOL@@@Z dead=0; conv ?MergeComequIntoSymbol@DebugSSymbols@DebugInfoClasses@@AAEXPAUtagSYMBOL@@00@Z dead=0; spill k0
// build: /GS
// DebugInfoClasses::DebugSSymbols::db_symbol from dbg.obj: emits the CodeView
// record of one symbol, dispatching on its storage class and type.
#include "module.h"
#include "fesymbol.h"
struct tagSEGDSCR {
    char field_0[0x4c];
    unsigned char field_4c;
};

namespace DebugInfoClasses {
class DebugSSymbols {
private:
    void db_namesym(tagSYMBOL *, tagSYMBOL *, long);
    void db_typedef(tagSYMBOL *);
    void db_frameproc_update(tagSYMBOL *);
    void db_label(tagSYMBOL *);
    void db_constant(tagSYMBOL *);
    void db_cconst(tagSYMBOL *);
    void db_annotation(tagSYMBOL *);
    void MergeComequIntoSymbol(tagSYMBOL *, tagSYMBOL *, tagSYMBOL *);
public:
    void db_symbol(tagSYMBOL *, bool);
};
}

tagSYMBOL *__fastcall symlook(unsigned long, tagMOD *);

// The tests of the symbol's bits, each with the assertion after the read (it keeps the shift and the mask).
static __forceinline unsigned char IsMarked(tagSYMBOL *s) { unsigned char v = s->field_36_0; __assume(s != 0); return v; }
static __forceinline unsigned ScopeOf(tagSYMBOL *s) { unsigned v = s->scope_3f; __assume(s != 0); return v; }
static __forceinline unsigned Bit4Of(tagSYMBOL *s) { unsigned v = s->field_3f_4; __assume(s != 0); return v; }
static __forceinline int StorageOf(tagSYMBOL *s) { int v = s->storage; __assume(s != 0); return v; }

void DebugInfoClasses::DebugSSymbols::db_symbol(tagSYMBOL *sym, bool force)
{
    if (!(force || IsMarked(sym) || (StorageOf(sym) == 1 && ScopeOf(sym) == 3)
          || (StorageOf(sym) == 1 && ScopeOf(sym) == 1 && ((sym->flags_20 & 0x800) || Bit4Of(sym)))))
        return;
    if (StorageOf(sym) == 1 && !sym->name) {
        if ((sym->mod->flags & 0x400000) && (sym->flags_20 & 0x600) == 0x600 && sym->segment) {
            unsigned char type = ((tagSEGDSCR *)sym->segment)->field_4c;
            if (type == 0 || type == 0x1b || type == 0x20 || type == 0x1f)
                db_cconst(sym);
        }
        return;
    }
    switch (StorageOf(sym)) {
    case 1:
        db_namesym(sym, sym, 0);
        break;
    case 3:
        switch (sym->field_35_c) {
        case 0:
            db_label(sym);
            break;
        case 2:
            db_cconst(sym);
            break;
        case 0x57:
            break;
        case 0x5a:
            db_annotation(sym);
            break;
        default:
            if (sym->field_47_0)
                db_label(sym);
            break;
        }
        break;
    case 4:
        db_frameproc_update(sym);
        break;
    case 7: {
        tagSYMBOL *other = symlook(sym->field_5f, sym->mod);
        if (other && other->storage != 4 && other->field_36_0) {
            char localBuf[0xc8];
            tagSYMBOL &local = *(tagSYMBOL *)localBuf;
            MergeComequIntoSymbol(sym, other, &local);
            db_namesym(&local, other, sym->size_18);
            other->field_41 |= 1;
        }
        break;
    }
    case 8:
        db_constant(sym);
        break;
    case 0xb:
        db_typedef(sym);
        break;
    }
}
