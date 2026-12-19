// gs.obj: the symbol the /GS array pad of a function is written through.

struct tagSYMTAB;
struct tagSYMBOL;
struct tagSYM;
enum tagMEMPOOL { General = 0 };

// newnametabwithname, named by its address: the original has two functions of that name.
extern "C" tagSYMBOL *__fastcall sub_101a4a10(char *name, tagSYMTAB *tab, int, long, unsigned short, tagMEMPOOL, int,
                                              long, unsigned char, int);
unsigned SSSetPASIndex(tagSYMBOL *sym, unsigned index);
tagSYM *SymMakeUserVar(tagSYMBOL *sym);

struct tagFUNC {
    char field_0[0x18];
    tagSYMTAB *field_18;                // 0x18: the table the pad's symbol goes into
    char field_1c[0x68 - 0x1c];
    tagSYMBOL *arrayPad;                // 0x68
    char field_6c[0xe4 - 0x6c];
    unsigned flags;                     // 0xe4: bit 1 says the function has the pad
};

struct tagSYM {
    char field_0[0xa];
    unsigned char flags_a;              // 0x0a: bit 2 says the variable is generated
};

// @ 0x101a49c0 exact
void GSMakeArrayPad(tagFUNC *func)
{
    tagSYMBOL *pad = sub_101a4a10("__$ArrayPad", func->field_18, 1, 8, 1, General, 1, 0, 0, 1);
    SSSetPASIndex(pad, 1);
    SymMakeUserVar(pad)->flags_a |= 4;
    func->flags |= 2;
    func->arrayPad = pad;
}
