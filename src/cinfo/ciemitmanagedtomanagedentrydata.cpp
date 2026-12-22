// Emits the data symbol that describes a managed-to-managed entry, with the method's signature in the metadata.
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
enum INIT_TYPE { INIT_ENTRY = 0x14 };
tagSYMBOL *CiCreateUnmanagedEntryDataSymbol(tagSYMBOL *, INIT_TYPE);
void IMetaGetMethodSigFromToken(tagCILMETASCOPE *, unsigned long, const unsigned char **, unsigned long *);
unsigned long IMetaGetManagedSignature(const unsigned char *, unsigned long, unsigned char *);
unsigned long IMetaMakeGlobal(tagCILMETASCOPE *, const char *, unsigned char *, int, int);
char *getmem(unsigned, unsigned);
extern __declspec(thread) tagMOD *tls_850;
// @ 0x100ee530 forced frame align pad
void CiEmitManagedToManagedEntryData(tagSYMBOL *sym, tagSYMBOL *entry)
{
    if (!(sym->bits & 0x8000) || (sym->bits & 0x400) || !(sym->flags & 0x1000000) || (sym->flags & 0x400000))
        return;
    tagSYMBOL *data = CiCreateUnmanagedEntryDataSymbol(sym, INIT_ENTRY);
    entry->field_96 = data;
    const unsigned char *sig;
    unsigned long length;
    IMetaGetMethodSigFromToken(&tls_850->scope, sym->token, &sig, &length);
    unsigned char *buffer = (unsigned char *)getmem(8, length + 2);
    // Field signature prefix: a field of a managed function type.
    unsigned char prefix[] = { 0x06, 0x1b };
    buffer[0] = prefix[0];
    buffer[1] = prefix[1];
    unsigned long size = IMetaGetManagedSignature(sig, length, buffer + 2);
    data->field_4d = IMetaMakeGlobal(&tls_850->scope, data->name, buffer, size + 2, (data->bits & 0x1e0) == 0x80);
    data->flags |= 0x200000;
}
