// build: ltcg /GS /EHs-c-
// fpmodel.obj, p2symtab.obj and dbg.obj: the floating-point model checks, the initializer list and file hashes.

struct initil;
struct tagSYMBOL;
struct tagSYMINIT;

struct tagMOD {
    char field_0[0x28];
    initil *initlist;       // 0x28: the initializers of the module
    char field_2c[0x2e8 - 0x2c];
    tagSYMBOL *field_2e8;    // 0x2e8
    char field_2ec[0x398 - 0x2ec];
    unsigned flags_398;     // 0x398
};

// What a symbol's field at 0xc points to: a symbol whose byte at 0x4c is its kind.
struct tagSYMINIT {
    char field_0[0x4c];
    unsigned char field_4c;  // 0x4c
};

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;        // 0x00
    char *name;             // 0x04
    tagMOD *module;         // 0x08
    tagSYMINIT *field_c;    // 0x0c
    char field_10[0x10];
    unsigned flags;         // 0x20
    char field_24[4];
    unsigned hash;          // 0x28
    char field_2c[8];
    unsigned char field_34; // 0x34
    char field_35[2];
    initil *initializer;    // 0x37
    unsigned long flags_3b; // 0x3b
};
#pragma pack(pop)

// An initializer record; only its link is read here.
struct initil {
    int kind;               // 0x00
    initil *subrecord;      // 0x04
    initil *next;           // 0x08
};

struct tagFUNC {
    tagSYMBOL *symbol;      // 0x00
    char field_4[0x1c];
    unsigned flags_20;      // 0x20
    char field_24[0xc0];
    unsigned flags_e4;      // 0xe4
};

class Tuple;

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagMOD *tls_850;
extern const unsigned short g_10018870[];
extern tagMOD *g_103f33b4;

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

void free_init(initil *init);
void SsrAddInitializerSyms(tagSYMBOL *sym);
__declspec(noreturn) void __fastcall assert(const unsigned short *expr, int line);
