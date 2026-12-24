// Makes a new unnamed variable of the current function, and its user symbol.
struct tagSYMBOL;
struct tagSYMTAB;
struct tagSYM {
    void *field_0;
    tagSYMBOL *symbol;
    unsigned char storage;
};
struct tagFUNC {
    char field_0[0x18];
    tagSYMTAB *symtab;
};
enum tagMEMPOOL { FunctionPool = 0 };
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
tagSYM *SymMakeUserVar(tagSYMBOL *);
extern __declspec(thread) tagFUNC *tls_dcd0;

// @ 0x10230390 forced frame align pad
extern "C" tagSYM *sub_10230390()
{
    tagSYM *sym = SymMakeUserVar(newnametab(tls_dcd0->symtab, 6, 0, 2, FunctionPool, 4, 0, 1));
    sym->storage = 7;
    return sym;
}
