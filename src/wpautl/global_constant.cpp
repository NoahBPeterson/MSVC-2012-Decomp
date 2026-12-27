// build: ltcg /Ob1
#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe, Ltcg;

#pragma pack(push, 1)
struct Section {
    char field_0[0x4c];
    unsigned char kind;
    char field_4d[5];
    unsigned flags;
};
struct tagSYMBOL {
    char field_0[0xc];
    Section *section;
    char field_10[0x10];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind, field_35, flags_36;
    char field_37[4];
    unsigned attributes;
};
#pragma pack(pop)

// Expose the preserved symbol argument across the two queries to LTCG.
unsigned char FeSymIsReadOnly(tagSYMBOL *sym)
{
    Section *section = sym->section;
    if (!section || (section->flags & 0x80000000))
        return 0;
    unsigned char kind = section->kind;
    return kind == 0 || kind == 4 || kind == 0x1b || kind == 0x20 ||
           kind == 0x1f || kind == 5 || kind == 0x23;
}
int SsrIsInConst(tagSYMBOL *);

// @ 0x10156220 forced 0,1,2,3,4,11,12,5,6,7,8,9,10
int WpaSymbolCanBeGlobConst(tagSYMBOL *sym)
{
    if (!tlsContext.optimizing || FWvmSafe.value || sym->kind != 1 || !Ltcg.value ||
        (sym->attributes & 0x1e0) == 0x40 || (sym->flags & 0x2000) ||
        !(sym->flags & 0x80) || FeSymIsReadOnly(sym) || SsrIsInConst(sym) ||
        !(sym->flags_36 & 0x20))
        return 0;
    return 1;
}
