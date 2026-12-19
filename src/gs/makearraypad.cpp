// Creates the __$ArrayPad symbol and attaches it to a function for /GS array protection.
struct tagSYMBOL;
struct tagSYMTAB;

enum tagMEMPOOL { POOL_0 = 0 };

struct tagSYM {
    char pad_00[0x0a];
    unsigned char flags; // 0x0a
};

struct tagFUNC {
    char pad_00[0x18];
    tagSYMTAB *symtab;       // 0x18
    char pad_1c[0x4c];
    tagSYMBOL *arrayPadSym;  // 0x68
    char pad_6c[0x78];
    unsigned long flags;     // 0xe4
};

tagSYMBOL *__fastcall newnametabwithname(
    char *name, tagSYMTAB *symtab, unsigned int a, long b, unsigned short c,
    tagMEMPOOL pool, int d, unsigned long e, unsigned char f, int g);
unsigned int __fastcall SSSetPASIndex(tagSYMBOL *sym, unsigned int idx);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);

// @ 0x101a49c0 exact
void __fastcall GSMakeArrayPad(tagFUNC *fn)
{
    tagSYMBOL *sym = newnametabwithname((char *)"__$ArrayPad", fn->symtab, 1, 8, 1, POOL_0, 1, 0, 0, 1);
    SSSetPASIndex(sym, 1);
    tagSYM *var = SymMakeUserVar(sym);
    var->flags |= 4;
    fn->flags |= 2;
    fn->arrayPadSym = sym;
}
