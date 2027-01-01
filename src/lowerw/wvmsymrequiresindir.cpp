// Whether a symbol is reached through an address because it is a managed value type.
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"
struct tagBLOCK;
struct tagPROBEINFO;
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmMbRequiresIndir;
unsigned char WvmTypeIsSmallMbEquivBase(TupleType, tagSYM *);
static __forceinline int IsManaged(TupleType type)
{
    unsigned base = type.bits >> 12 & 0x1f;
    return base == 6 || base == 7;
}
static __forceinline int NeedsAddress(tagSYM *sym, tagSYMBOL *symbol)
{
    if (sym != sym->owner_sym && !WvmTypeIsSmallMbEquivBase(sym->type, sym))
        return 1;
    if (!IsManaged(sym->type) && symbol && (symbol->bits & 0x1f) == 6)
        return 1;
    if (FWvmMbRequiresIndir.value && IsManaged(sym->owner_sym->type))
        return 1;
    return 0;
}
static __forceinline unsigned BaseOf(tagSYMBOL *symbol)
{
    unsigned base = symbol->bits & 0x1f;
    __assume(base <= 0x1e);
    return base;
}
static __forceinline int NeedsAddressFirst(tagSYM *sym, tagSYMBOL *symbol)
{
    if (sym != sym->owner_sym && !WvmTypeIsSmallMbEquivBase(sym->type, sym))
        return 1;
    if (!IsManaged(sym->type) && symbol && BaseOf(symbol) == 6)
        return 1;
    if (FWvmMbRequiresIndir.value && IsManaged(sym->owner_sym->type))
        return 1;
    return 0;
}
// @ 0x100ebd40 forced 0,4,5,7,8,9,10,11,15,16,17,18,19,32,33,1,2,3,20,21,22,23,14/6~,12,13~,24,25,26,27,28,29,30,31~
unsigned char WvmSymRequiresIndir(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->owner_sym->symbol;
    unsigned char kind = sym->kind;
    if ((kind == 4 || kind == 5 || kind == 3 || kind == 6) && !sym->def) {
        if (NeedsAddressFirst(sym, symbol))
            return 1;
        if (!sym->owner_sym->next && sym->flags & 0x80)
            return 1;
    }
    if (symbol && (sym->kind == 7 || sym->kind == 8)) {
        if (symbol->flags & 0x1000000) {
            if (symbol->field_3f & 0x20)
                return 1;
            if (sym->owner_sym != sym)
                return 1;
        } else if (NeedsAddress(sym, symbol))
            return 1;
    }
    return 0;
}
