// @ 0x10116db0 forced 0,1,2,3,4,5,9,10,12,13,14,16,6,7,8/11,15; frame align on; reg _pool esi; reg __tls_index eax; order 6 12 < 4; order 6 14 < 6
// UWAllocateUnwindSym: makes the unwind-data symbol of a region, registers it and
// builds its pdata record (unwindmd.obj).
struct tagFUNC;
struct tagSYMBOL;
struct tagSYMTAB;
struct tagMOD;
struct tagUWLIST;
struct tagFUNCLOC;
struct tagWRAPLST;
struct tagSEGDSCR;
struct initil;
class Tuple;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };

struct tagWRAPRGN {
    tagSYMBOL *sym;                  // 0x00
    tagSYMBOL *unwindSym;            // 0x04
    tagSEGDSCR *segment;             // 0x08
    int id;                          // 0x0c
    tagWRAPRGN *parent;              // 0x10
    tagWRAPLST *children;            // 0x14
    tagSYMBOL *field_18;             // 0x18
    tagFUNCLOC *start;               // 0x1c
    tagFUNCLOC *end;                 // 0x20
    long saved;                      // 0x24
    long mask;                       // 0x28
    unsigned char version : 3;       // 0x2c
    unsigned char handlerFlags : 5;
    unsigned char prologSize;        // 0x2d
    unsigned char slots;             // 0x2e
    unsigned char frameRegister : 4;  // 0x2f
    unsigned char frameOffset : 4;
    int field_30;                    // 0x30
    tagUWLIST *codes;                // 0x34
    unsigned short *flatCodes;       // 0x38
    Tuple *early[4];                 // 0x3c
    unsigned char earlyCount;        // 0x4c
    char field_4d[3];
    int handlerSize;                 // 0x50
    int hasFinally;                  // 0x54
    unsigned char flags;             // 0x58
};

struct tagFUNC {
    tagSYMBOL *sym;                  // 0x00
    char field_4[0x28];
    void *frame;                     // 0x2c
    char field_30[0x1c];
    int field_4c;
    char field_50[0xc];
    unsigned char flags;             // 0x5c
    char field_5d[0xb];
    void *cookie;                    // 0x68
};

#pragma pack(push, 1)
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;                      // 0x04
    int field_8;
    tagSYMBOL *segment;              // 0x0c
    char field_10[0x18];
    int field_28;                    // 0x28
    char field_2c[0x2a];
    tagSYMBOL *field_56;             // 0x56
};
#pragma pack(pop)

struct tagSYMTAB { int field_0; };
extern tagSYMTAB Symtab0;
extern AccessControlled<int, ValidateNoWorkerWrite> UseOldHandlers;
extern const char g_1001b4a8[], g_1001b4b0[];

struct tagMOD {
    char field_0[0x396];
    unsigned char flags;             // 0x396
};

// The thread state; only the fields this function touches.
struct ThreadState {
    char pad_0[0x850];
    tagMOD *mod;                     // 0x850
    char pad_854[0xdcd0 - 0x854];
    tagFUNC *func;                   // 0xdcd0
    char pad_dcd4[0xf704 - 0xdcd4];
    tagSYMTAB *field_f704;           // 0xf704
    char pad_f708[0x123f4 - 0xf708];
    int field_123f4;                 // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

// The same state as seen from its member at offset 8.
struct ThreadState8 {
    char pad_8[0xf6fc];
    tagSYMTAB *symtab;               // 0xf704 of the state
};
extern __declspec(thread) ThreadState8 tls_8;


class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void AssociateInitSymbol(tagSYMBOL *);
};

enum tagMEMPOOL { POOL_0, POOL_4 = 4 };

tagSYMBOL *__fastcall newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short,
                                         tagMEMPOOL, int, unsigned long, unsigned char, int, int);
void __fastcall RgnMdMakeSymName(tagSYMBOL *, const char *, const char *, int);
void __fastcall SsrChangeAlignment(tagSYMBOL *, unsigned char);
enum PutSymFlags { PUT_NONE, PUT_DEFAULT, PUT_2 };
tagSYMBOL *__fastcall putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
void __fastcall UWBuildPDataRecord(tagFUNC *, tagWRAPRGN *);

// The symbol table that new unwind symbols go into.
static __forceinline tagSYMTAB *TargetSymtab()
{
    if (SymbolEmission::DeferSymbolEmission.value)
        return &Symtab0;
    ThreadState8 *state = &tls_8;
    __assume(state != 0);
    return state->symtab;
}

static __forceinline unsigned char Log2(unsigned value)
{
    unsigned bits = 0;
    while (value >>= 1)
        bits++;
    return bits;
}

void __fastcall UWAllocateUnwindSym(tagFUNC *func, tagWRAPRGN *rgn, int index, tagWRAPRGN *parent)
{
    int extra = 0;
    if (rgn->version != 2)
        rgn->version = 1;

    const char *prefix = parent ? g_1001b4a8 : g_1001b4b0;
    if (parent == 0) {
        if (!UseOldHandlers.value && (tls_0.mod->flags & 1) && func->cookie && !tls_0.field_123f4) {
            extra = (rgn->handlerSize == 0) ? 1 : 0;
            extra++;
            if (func->flags & 1)
                extra += 2;
        }
    }

    tagMEMPOOL pool = SymbolEmission::DeferSymbolEmission.value ? POOL_4 : POOL_0;
    tagSYMTAB *tab = TargetSymtab();
    tagSYMBOL *sym = newnametabwithname(0, tab, 6,
                                      (((rgn->slots + 1) / 2 + rgn->handlerSize + extra) * 4) + 4,
                                      4, pool,
                                      4, 0x80, 0, 0, 0);
    RgnMdMakeSymName(sym, prefix, func->sym->name, index);
    SsrChangeAlignment(sym, Log2(4));
    sym->segment = tls_0.func->sym->segment->field_56;
    SymbolEmission::AssociateInitSymbol(sym);
    putsym(TargetSymtab(), sym, PUT_2);
    rgn->unwindSym = sym;
    UWBuildPDataRecord(func, rgn);
}
