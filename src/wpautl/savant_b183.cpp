// build: ltcg
// Whether a symbol is to be written to the object file (emit.obj).
#include <intrin.h>

struct tagSYMBOL;
struct s_realt;

class TupleType {
public:
    unsigned bits;                                  // 0x00
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    char field_d[3];                                // 0x0d
    TupleType type;                                 // 0x10
    char field_14[0x10];                            // 0x14
    union {
        int field_24;                               // 0x24
        struct tagSYM *sym;
    };
    char field_28[8];                              // 0x28
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *MakeUserVar(tagSYMBOL *sym);
    static Tuple *MakeUserAddr(tagSYMBOL *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeFloatConst(TupleType type, s_realt *r);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static void InsertAfter(Tuple *where, Tuple *t);
};

// The symbol tuple behind a user variable: its type at +0 and a flag byte at +0xb.
struct tagSYM {
    TupleType type;                                 // 0x00
    char field_4[7];                                // 0x04
    unsigned char field_b;                          // 0x0b
};

struct tagMOD;

// The symbol table entry at the offsets these functions read. Packed: the fields do not
// follow natural alignment.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];            // 0x00
    tagMOD *module;            // 0x08
    char field_c[0x14];        // 0x0c
    unsigned field_20;         // 0x20
    char field_24[0x10];       // 0x24
    unsigned char kind;        // 0x34
    char field_35;             // 0x35
    long usageFlags;           // 0x36: bit 0 = was used
    char field_3a;             // 0x3a
    union {
        unsigned attributes;   // 0x3b
        struct {
            unsigned short field_3b;
            unsigned short field_3d;   // 0x3d
        };
    };
    unsigned char field_3f;    // 0x3f
    char field_40[0x18];       // 0x40
    struct SymFlags *field_58; // 0x58
    unsigned long weakName;    // 0x5c

    __forceinline unsigned Kind() const { unsigned k = kind; __assume(k <= 0xff); return k; }
    __forceinline unsigned Storage() const { return (field_3f >> 1) & 7; }
    __forceinline unsigned IsWeak() const { unsigned v = field_3d & 1; __assume(v <= 1); return v; }
    __forceinline unsigned NeedsInstantiate() const { unsigned v = (attributes >> 15) & 1; __assume(v <= 1); return v; }
};
#pragma pack(pop)

// What tagSYMBOL+0x58 points at: the symbol's WPA flags. Only the list at +0x2c is needed.
struct SymFlags {
    char field_0[0x2c];
    struct ConstGlobEntry *entries;   // 0x2c
};

// One entry of that list, 0x18 bytes: a symbol and how its initial value is written.
struct ConstGlobEntry {
    tagSYMBOL *sym;            // 0x00
    char field_4[4];           // 0x04
    unsigned char how;         // 0x08: 0 skip, 1 int, 2 float, 3+ address
    char field_9[3];           // 0x09
    unsigned field_c;          // 0x0c
    union {
        __int64 intValue;      // 0x10
        tagSYMBOL *addr;       // 0x10
        s_realt *real;         // 0x10
    } value;
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;              // 0x1c
};
struct tagGRAPH {
    tagBLOCK *first;           // 0x00
};
struct tagFUNC {
    tagSYMBOL *symbol;         // 0x00
    void *field_4;             // 0x04
    tagGRAPH *graph;           // 0x08
};

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void AppendToModuleEmitList(tagSYMBOL *, tagMOD *);
};

char *getmem(unsigned pool, unsigned size);
void consider_initializer(tagSYMBOL *sym, tagMOD *mod);
tagSYMBOL *symlook(unsigned long name, tagMOD *mod);
// Its body tells the link that it leaves ecx alone.
__declspec(noinline) unsigned long SSMarkWasUsed(tagSYMBOL *sym)
{
    return _interlockedbittestandset(&sym->usageFlags, 0) == 0;
}
void CgMarkInstantiateAndPropagate(tagSYMBOL *sym, int propagate);
Tuple *WpaGenConstGlobAssume(Tuple *instr, Tuple *value, TupleType type);

struct tagSYMLISTE {
    tagSYMLISTE *next;         // 0x00
    tagSYMBOL *symbol;         // 0x04
};
struct EmitTls {
    char pad_0[0xdbd8 - 0x80];
    tagSYMLISTE *deferredHead;  // 0xdbd8
    tagSYMLISTE *deferredTail;  // 0xdbdc
};
// This file's own link puts the thread variables from 0x80 on.
extern __declspec(thread) EmitTls tls_80;

// The kind is read anew for each test: kept in a local, c2 skips the last three tests for kind 1, which the original does
// not.
// @ 0x1011d450 forced 0,1,3,4,7,8,12,15,16,17,18,19,26,27,2~,5,6,13,14~,9,24,25,20,22,23,21/10,11; reg _secondary$1 edi; reg _sym$1 esi; frame align pad; reg t377 ecx
int __fastcall to_be_emitted(tagSYMBOL *sym, int secondary)
{
    if (NoCodeGenPass.value)
        return 0;
    if (sym->Kind() == 1 && (sym->field_20 & 0x4000))
        return 0;
    if (_interlockedbittestandset(&sym->usageFlags, 0))
        return 0;
    if (sym->Kind() == 1 && (sym->field_20 & 0x480))
        consider_initializer(sym, sym->module);
    if (!Ltcg.value && sym->Kind() == 4 && sym->IsWeak()) {
        tagSYMBOL *found = symlook(sym->weakName, sym->module);
        SSMarkWasUsed(found);
        if (found->NeedsInstantiate())
            CgMarkInstantiateAndPropagate(found, 0);
    }
    if (sym->Kind() == 1) {
        unsigned storage = sym->Storage();
        if (storage == 1 || storage == 3)
            return 0;
    }
    if (sym->Kind() == 0xb || sym->Kind() == 7 || sym->Kind() == 8)
        return 0;
    if (SymbolEmission::DeferSymbolEmission.value) {
        if (secondary)
            return 0;
        tagSYMLISTE *entry = (tagSYMLISTE *)getmem(0, sizeof(tagSYMLISTE));
        entry->next = 0;
        entry->symbol = sym;
        if (tls_80.deferredTail)
            tls_80.deferredTail->next = entry;
        tls_80.deferredTail = entry;
        if (!tls_80.deferredHead)
            tls_80.deferredHead = entry;
    } else {
        SymbolEmission::AppendToModuleEmitList(sym, sym->module);
    }
    return 1;
}
