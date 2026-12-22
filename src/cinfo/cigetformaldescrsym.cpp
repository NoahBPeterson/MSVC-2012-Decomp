// Gives the native entry symbol that stands for a managed function's formal, creating it on first use.
struct tagCILMETASCOPE {
    int field_0;
};
struct tagCALLGRAPHNODE {
    int field_0;
    struct tagSYMBOL *sym;          // 0x04
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;          // 0x2f4
    char field_2f8[0xa0];
    unsigned char field_398;        // 0x398
};
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    const char *name;               // 0x04
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    union {
        unsigned bits;              // 0x3b
        struct {
            unsigned bits_0 : 2;
            unsigned bits_2 : 3;
            unsigned cls : 4;
            unsigned bits_9 : 23;
        };
    };
    unsigned char field_3f;
    char field_40[0xd];
    unsigned field_4d;              // 0x4d
    char field_51[3];
    tagSYMBOL **field_54;           // 0x54
    tagCALLGRAPHNODE *node;         // 0x58
    union {
        unsigned field_5c;
        struct {
            unsigned char field_5c_0;
            unsigned short field_5d;
        };
    };
    char field_60[2];
    unsigned char field_62;
    char field_63[0x2f];
    tagSYMBOL *field_92;            // 0x92
    tagSYMBOL *field_96;            // 0x96
    int field_9a;
    unsigned long token;            // 0x9e
};
#pragma pack(pop)
struct TLSSTATE { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) TLSSTATE tls_8;
int is_entrypoint_helper(tagSYMBOL *, int);
tagSYMBOL *CiCreateNativeEntrySymbol(tagSYMBOL *, int);
void CiEmitManagedToNativeEntryAddrData(tagSYMBOL *, tagSYMBOL *);
void CgMarkInstantiateAndPropagate(tagSYMBOL *, int);
// @ 0x100f19b0 forced 0,2,3,5,6,8,9,10,11,12,13,14,7,1/4; conv ?CiCreateNativeEntrySymbol@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1; conv ?CiEmitManagedToNativeEntryAddrData@@YIXPAUtagSYMBOL@@0@Z dead=1; frame align pad; reg t224 edx
tagSYMBOL *CiGetFormalDescrSym(tagSYMBOL *sym, int)
{
    if (!(sym->mod->field_398 & 2))
        return sym;
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    if (state->module->field_398 & 1)
        return sym;
    if ((sym->flags & 0xc) == 0xc && is_entrypoint_helper(sym, 0))
        return sym;
    if (sym->bits & 0x120000)
        return sym;
    if (!sym->field_54[0])
        CiCreateNativeEntrySymbol(sym, 0);
    if (!sym->field_54[1])
        CiEmitManagedToNativeEntryAddrData(sym, 0);
    if ((sym->bits & 0x8000) && !(sym->bits & 0x400)) {
        CgMarkInstantiateAndPropagate(sym, 0);
        CgMarkInstantiateAndPropagate(sym->field_54[0], 0);
    }
    return sym->field_54[0];
}
