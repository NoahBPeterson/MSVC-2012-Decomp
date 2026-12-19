// build: ltcg /Oi
// p2symtab.obj: the name a COFF symbol is written under.
#include <string.h>

struct tagSYMBOL {
    void *field_0;
    char *name;                                   // 0x04: the copy of the name the symbol holds
};

enum tagMEMPOOL { NamePool = 4 };
char *__fastcall namestring2(tagSYMBOL *sym, unsigned char flags);
char *__fastcall pstrdup(const char *text, tagMEMPOOL pool);

// A stand-in with the callee's meaning (the original is not matched): a symbol that shares its name string
// with another holds a copy of it. It reads no second argument, as the original does not: the whole-program
// link then leaves it out of the call. noinline keeps it a call.
__declspec(noinline) int __fastcall share_namestring(tagSYMBOL *sym, int)
{
    return sym->name != 0 && namestring2(sym, 0) != 0;
}

// The name to write: a shared one as it is; a name longer than the eight bytes a COFF symbol holds as a copy
// from the name pool, taken by the reader that undecorates; any other as it comes.
// @ 0x10120140 exact
char *__fastcall coff_namestring(tagSYMBOL *sym)
{
    if (share_namestring(sym, 0))
        return sym->name;
    char *name = namestring2(sym, 0);
    if (strlen(name) > 8)
        return pstrdup(name, NamePool);
    return name;
}
