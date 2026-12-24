// build: /GS
// reader.obj, wpabu.obj and imeta.obj: front-end helpers, reconstructed one by one.
// The original objects were built with buffer security checks (IMetaIsConstructor
// has the cookie), so the whole file does.
// Types are declared as these functions see them; src/include has the full layouts.

struct tagSYMTAB;
struct tagSYMBOL;
struct tagSYM;
struct tagFUNC;
struct tagNODE;

enum tagMEMPOOL { MEMPOOL_0 = 0 };
enum TyBaseType { TBT_6 = 6 };   // the base type the reader gives a string block
enum TyFEAlign { TFA_DEFAULT = 0 };

class Tuple;

class TupleType {
    unsigned bits;
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    friend Tuple *RdrStrParam(tagFUNC *, Tuple *, unsigned long, tagNODE *);
};

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;                                   // +0
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    int field_14;                                   // +0x14
    Tuple *prev;                                    // +0x18
    void *block;                                    // +0x1c
    unsigned short line;                            // +0x20
    unsigned short field_22;                        // +0x22
    union { tagSYM *sym; int field_24; };            // +0x24
    int field_28;                                   // +0x28
    int field_2c;                                   // +0x2c
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34
    int field_38;                                   // +0x38
    int field_3c;                                   // +0x3c
    int field_40;                                   // +0x40
    int field_44;                                   // +0x44
    unsigned short intrinNum;                       // +0x48
    unsigned short field_4a;                         // +0x4a

    static Tuple *MakeUserAddr(tagSYMBOL *symbol);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t, InsertFn fn, Tuple *extra);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *InsertAfterLeaf(Tuple *instr, Tuple *after, Tuple *leaf);
    static void InsertListAfter(Tuple *where, Tuple *list);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a,
                            Tuple *b, unsigned int n, unsigned char cc);
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3f];
    unsigned char storageFlags;                     // +0x3f
};
#pragma pack(pop)

struct tagSYM {
    int field_0;                                    // +0
    tagSYMBOL *symbol;                              // +4
    char field_8[0x28];
    unsigned char field_30;                         // +0x30
};

struct tagFUNC {
    tagSYMBOL *symbol;                              // +0
    char field_4[0x14];
    tagSYMTAB *symbols;                             // +0x18
};

struct tagNODE {
    char field_0[0xc];
    unsigned short field_c;                         // +0xc
    char field_e[0x22];
    unsigned char field_30;                         // +0x30
};

tagSYMBOL *newnametab(tagSYMTAB *tab, unsigned a, unsigned long b, unsigned short c,
                     tagMEMPOOL pool, int d, unsigned long e, unsigned char f);

extern TupleType g_103ea4b0;

Tuple *RdrStrParam(tagFUNC *func, Tuple *t, unsigned long size, tagNODE *node);
extern __declspec(thread) int tls_123f4;

int WpaBUInstrHasNoAlivePtrResults(Tuple *t);
int WpaTupIsWvmNoAliasIntrinsicCall(Tuple *t, int a);

// Says whether an intrinsic call is one with no aliasing results: some intrinsics
// never alias, some unless the instruction still has an alive pointer result.
// @ 0x100cf840 forced 0,23,24,1,2~,9,17,18,20,3,4,5,6,10,7,8~,11,21,19/12,13,14,15,16~,22; ftail L15#1 off
// The tests stand in the order of the original, which has the switch of its source expanded by the
// profile: the frequent numbers first, so no switch gives this order. `break` goes to the last test.
int WpaTupIsNoAliasIntrinsicCall(Tuple *t, int a)
{
    if (t->kind != 0x12)
        return 0;
    int num = t->intrinNum;
    do {
        if (num <= 0xad) {
            if (num >= 0xac)
                break;
            if (num >= 0xa3) {
                if (num <= 0xa4)
                    break;
                if (num == 0xa7 || num == 0xa5 || num == 0xaa)
                    return 1;
                if (num == 0xa6)
                    break;
            }
        } else if (num >= 0x34b) {
            if (num <= 0x34c)
                break;
            if (num == 0x34d)
                return 1;
            if (num == 0x34e)
                break;
            if (num == 0x34f)
                return 1;
            if (num == 0x35b)
                break;
        }
        if (tls_123f4 && WpaTupIsWvmNoAliasIntrinsicCall(t, a))
            return 1;
        return 0;
    } while (0);
    return a != 1 || WpaBUInstrHasNoAlivePtrResults(t);
}

// ---- imeta.obj ----

struct tagCILMETASCOPE;
struct MetaImport;

struct MetaImportVtable {
    void *slot_0[30];
    int (__stdcall *getMethodProps)(MetaImport *self, unsigned token, void *owner, unsigned short *name,
                                    unsigned long capacity, unsigned long *length, int flags,
                                    int signature, int size);                     // +0x78
    int (__stdcall *getMemberRefProps)(MetaImport *self, unsigned token, void *ptk, unsigned short *name,
                                       unsigned long capacity, unsigned long *length);  // +0x7c
    void *slot_20[35];
    int (__stdcall *getMethodSpecProps)(MetaImport *self, unsigned token, unsigned *out,
                                        void *signature, void *size);             // +0x10c
};

struct MetaImport {
    MetaImportVtable *vtable;                           // +0
};

struct tagCILMETASCOPE {
    char field_0[0x18];
    MetaImport *p18;                                    // +0x18
};

extern int g_103f9990;
extern const unsigned short *g_1001a874;
__declspec(noreturn) void __cdecl fatal(int, ...);
extern "C" int __cdecl wcscmp(const unsigned short *, const unsigned short *);
#pragma intrinsic(wcscmp)
