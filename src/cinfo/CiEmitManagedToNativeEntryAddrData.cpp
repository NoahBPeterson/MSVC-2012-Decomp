// Managed-to-native entry address data (cinfo.obj).
enum INIT_TYPE { INIT_2 = 2 };
struct tagCILMETASCOPE;
struct tagCINFO {
    char field_0[4];
    struct tagSYMBOL *entryAddr; // 0x04
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    char *name;              // 0x04
    char field_8[0x18];
    unsigned flags_20;       // 0x20
    char field_24[0x17];
    unsigned flags_3b;       // 0x3b
    char field_3f[0x0e];
    unsigned long addrData;  // 0x4d
    char field_51[3];
    tagCINFO *cinfo;         // 0x54
};
#pragma pack(pop)
struct C2State {
    char field_0[0x2f4];
    char scope[1];           // tagCILMETASCOPE at 0x2f4
};
extern __declspec(thread) C2State *tls_850;

tagSYMBOL *__fastcall CiCreateUnmanagedEntryDataSymbol(tagSYMBOL *sym, INIT_TYPE type);
unsigned long __fastcall IMetaMakeGlobal(tagCILMETASCOPE *scope, const char *name, unsigned char *sig, int len, int flag);

// @ 0x100eef40 exact
void __fastcall CiEmitManagedToNativeEntryAddrData(tagSYMBOL *sym, tagSYMBOL *)
{
    struct { unsigned long unused; unsigned long sig; } buf; // original reserves an extra dead slot below sig
    buf.sig = 0x080f0f06; // signature bytes 06 0f 0f 08
    tagSYMBOL *data = CiCreateUnmanagedEntryDataSymbol(sym, INIT_2);
    sym->cinfo->entryAddr = data;
    unsigned long addr = IMetaMakeGlobal((tagCILMETASCOPE *)tls_850->scope, data->name, (unsigned char *)&buf.sig, 4,
                                         (data->flags_3b & 0x1e0) == 0x80);
    data->flags_20 |= 0x200000;
    data->addrData = addr;
}
