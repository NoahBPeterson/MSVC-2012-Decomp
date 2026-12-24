// @ 0x1005f0e0 forced 0,1,8,9,18,39,2,40,19,20,21,22,23,24,30,31,32,33,34,35,36,38,3,4,5,6,7,25,10/11,12,13,14,15,16,17,26,27,28,29,37; frame align pad; conv ?db_frameproc_update@DebugSSymbols@DebugInfoClasses@@AAEXPAUtagSYMBOL@@@Z dead=0; conv ?MergeComequIntoSymbol@DebugSSymbols@DebugInfoClasses@@AAEXPAUtagSYMBOL@@00@Z dead=0; spill k0
// build: /GS
// DebugInfoClasses::DebugSSymbols::db_symbol from dbg.obj: emits the CodeView
// record of one symbol, dispatching on its storage class and type.
struct tagMOD;
struct tagSEGDSCR {
    char field_0[0x4c];
    unsigned char field_4c;
};
struct tagMOD {
    char field_0[0x394];
    unsigned flags;                 // 0x394
};
#pragma pack(push, 1)
struct tagSYMBOL {
    void *field_0;                  // 0x00
    void *name;                     // 0x04
    tagMOD *mod;                    // 0x08
    tagSEGDSCR *segment;            // 0x0c
    char field_10[8];
    unsigned field_18;              // 0x18
    char field_1c[4];
    unsigned field_20;              // 0x20
    char field_24[8];
    unsigned field_2c;              // 0x2c
    char field_30[4];
    unsigned char storage;          // 0x34
    signed char field_35;           // 0x35
    unsigned char field_36_0 : 1;   // 0x36
    unsigned char field_36_1 : 7;
    char field_37[4];
    unsigned field_3b;              // 0x3b
    unsigned char field_3f_0 : 1;   // 0x3f
    unsigned char scope : 3;
    unsigned char field_3f_4 : 1;
    unsigned char field_3f_5 : 3;
    unsigned char field_40;         // 0x40
    unsigned char field_41;         // 0x41
    char field_42[5];               // 0x42
    unsigned char field_47_0 : 1;   // 0x47
    unsigned char field_47_1 : 7;
    char field_48[0x11];
    unsigned field_59;              // 0x59
    char field_5d[2];
    unsigned long field_5f;         // 0x5f
    char field_63[0xc8 - 0x63];
};
#pragma pack(pop)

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
static __forceinline unsigned ScopeOf(tagSYMBOL *s) { unsigned v = s->scope; __assume(s != 0); return v; }
static __forceinline unsigned Bit4Of(tagSYMBOL *s) { unsigned v = s->field_3f_4; __assume(s != 0); return v; }
static __forceinline int StorageOf(tagSYMBOL *s) { int v = s->storage; __assume(s != 0); return v; }

void DebugInfoClasses::DebugSSymbols::db_symbol(tagSYMBOL *sym, bool force)
{
    if (!(force || IsMarked(sym) || (StorageOf(sym) == 1 && ScopeOf(sym) == 3)
          || (StorageOf(sym) == 1 && ScopeOf(sym) == 1 && ((sym->field_20 & 0x800) || Bit4Of(sym)))))
        return;
    if (StorageOf(sym) == 1 && !sym->name) {
        if ((sym->mod->flags & 0x400000) && (sym->field_20 & 0x600) == 0x600 && sym->segment) {
            unsigned char type = sym->segment->field_4c;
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
        switch (sym->field_35) {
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
            tagSYMBOL local;
            MergeComequIntoSymbol(sym, other, &local);
            db_namesym(&local, other, sym->field_18);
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
