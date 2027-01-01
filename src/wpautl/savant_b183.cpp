// build: ltcg
// Whether a symbol is to be written to the object file (emit.obj).
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
#include <intrin.h>
#include "context.h"
#include "fesymbol.h"

struct tagSYMBOL;
struct s_realt;



// The symbol tuple behind a user variable: its type at +0 and a flag byte at +0xb.

struct tagMOD;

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
    return _interlockedbittestandset((long *)&sym->usageFlags, 0) == 0;
}
void CgMarkInstantiateAndPropagate(tagSYMBOL *sym, int propagate);
Tuple *WpaGenConstGlobAssume(Tuple *instr, Tuple *value, TupleType type);

struct tagSYMLIST {
    tagSYMLIST *next;         // 0x00
    tagSYMBOL *symbol;         // 0x04
};

// The members of the symbol that are read here, each with what the original does with it.
static __forceinline unsigned Kind(const tagSYMBOL *sym) { unsigned k = sym->kind; __assume(k <= 0xff); return k; }
static __forceinline unsigned Storage(const tagSYMBOL *sym) { return (sym->field_3f >> 1) & 7; }
static __forceinline unsigned IsWeak(const tagSYMBOL *sym) { unsigned v = sym->field_3d & 1; __assume(v <= 1); return v; }
static __forceinline unsigned NeedsInstantiate(const tagSYMBOL *sym) { unsigned v = (sym->attributes >> 15) & 1; __assume(v <= 1); return v; }

// The kind is read anew for each test: kept in a local, c2 skips the last three tests for kind 1, which the original does
// not.
// @ 0x1011d450 forced 0,1,3,4,7,8,12,15,16,17,18,19,26,27,2~,5,6,13,14~,9,24,25,20,22,23,21/10,11; reg _secondary$1 edi; reg _sym$1 esi; frame align pad; reg t377 ecx
int __fastcall to_be_emitted(tagSYMBOL *sym, int secondary)
{
    if (NoCodeGenPass.value)
        return 0;
    if (Kind(sym) == 1 && (sym->flags_20 & 0x4000))
        return 0;
    if (_interlockedbittestandset((long *)&sym->usageFlags, 0))
        return 0;
    if (Kind(sym) == 1 && (sym->flags_20 & 0x480))
        consider_initializer(sym, sym->module);
    if (!Ltcg.value && Kind(sym) == 4 && IsWeak(sym)) {
        tagSYMBOL *found = symlook(sym->field_5c, sym->module);
        SSMarkWasUsed(found);
        if (NeedsInstantiate(found))
            CgMarkInstantiateAndPropagate(found, 0);
    }
    if (Kind(sym) == 1) {
        unsigned storage = Storage(sym);
        if (storage == 1 || storage == 3)
            return 0;
    }
    if (Kind(sym) == 0xb || Kind(sym) == 7 || Kind(sym) == 8)
        return 0;
    if (SymbolEmission::DeferSymbolEmission.value) {
        if (secondary)
            return 0;
        tagSYMLIST *entry = (tagSYMLIST *)getmem(0, sizeof(tagSYMLIST));
        entry->next = 0;
        entry->symbol = sym;
        if (tlsContext.lastDeferred)
            tlsContext.lastDeferred->next = entry;
        tlsContext.lastDeferred = entry;
        if (!tlsContext.firstDeferred)
            tlsContext.firstDeferred = entry;
    } else {
        SymbolEmission::AppendToModuleEmitList(sym, sym->module);
    }
    return 1;
}
