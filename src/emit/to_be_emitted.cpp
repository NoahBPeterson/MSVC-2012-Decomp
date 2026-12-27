// Marks a symbol as used and puts it on the list of those to write out; gives 0 when nothing is to be done.
#include <intrin.h>
#include "context.h"
struct tagSYMBOL;
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x14];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35;
    long usageFlags;
    char field_3a;
    union {
        long field_3b;
        struct {
            unsigned short field_3b_low;
            unsigned short field_3d;
            unsigned char field_3f_0 : 1;
            unsigned char linkage : 3;
        };
    };
    char field_40[0x1c];
    unsigned long weakName;
};
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, Ltcg;
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void InstantiateWeakEntry(tagSYMBOL *sym);
    static void AppendToModuleEmitList(tagSYMBOL *sym, tagMOD *mod);
    static int CanAddToEmitList(tagSYMBOL *sym);
};
char *getmem(unsigned, unsigned);
void consider_initializer(tagSYMBOL *, tagMOD *);
// Appends the symbol to the thread's list of symbols whose emission is deferred.
static __forceinline void Defer(tagSYMBOL *sym)
{
    tagSYMLIST *entry = (tagSYMLIST *)getmem(0, sizeof(tagSYMLIST));
    entry->next = 0;
    entry->sym = sym;
    if (tlsContext.lastDeferred)
        tlsContext.lastDeferred->next = entry;
    tlsContext.lastDeferred = entry;
    _ReadWriteBarrier();
    if (!tlsContext.firstDeferred)
        tlsContext.firstDeferred = entry;
}
static __forceinline int MarkWasUsed(tagSYMBOL *sym)
{
    return !_interlockedbittestandset(&sym->usageFlags, 0);
}
static __forceinline unsigned KindOf(tagSYMBOL *sym) { unsigned kind = sym->kind; __assume(kind <= 0x20); return kind; }
// @ 0x1011d690 forced 0,1,3,17,18,2~,4,5,6,7,8,9,10,12,11/13,14,15,16; frame align on; order 0 9 < 6
int to_be_emitted(tagSYMBOL *sym)
{
    int emitted = 1;
    int deferred = *(unsigned char *)&sym->usageFlags >> 5 & 1;
    if (NoCodeGenPass.value || KindOf(sym) == 1 && (sym->flags & 0x4000) || !MarkWasUsed(sym)) {
        emitted = 0;
    } else {
        if (KindOf(sym) == 1 && (sym->flags & 0x480))
            consider_initializer(sym, sym->module);
        if (!Ltcg.value)
            SymbolEmission::InstantiateWeakEntry(sym);
        if (!SymbolEmission::CanAddToEmitList(sym))
            emitted = 0;
        else if (!SymbolEmission::DeferSymbolEmission.value)
            SymbolEmission::AppendToModuleEmitList(sym, sym->module);
        else if (deferred)
            emitted = 0;
        else
            Defer(sym);
    }
    return emitted;
}
