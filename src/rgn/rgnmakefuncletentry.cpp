// Makes the symbol under which a funclet is entered and puts it into the exception text section.
#include "fesymbol.h"
#include "func.h"
#include "context.h"
enum tagMEMPOOL { SymbolPool = 4 };
enum tagSSR_TYPE { SSR_FUNCTION = 4, SSR_LABEL = 14 };
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;
};
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" unsigned char _interlockedbittestandset(long volatile *, long);
#pragma intrinsic(_interlockedbittestandset)
#pragma function(memset)
int ssr_sizeof(tagSSR_TYPE);
char *getmem(unsigned, unsigned);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
char *pstrdup(const char *, tagMEMPOOL);
tagSYMBOL *extract_base_text_segm(tagSYMBOL *);
tagSYMBOL *build_ehtext_segm(tagSYMBOL *);
tagSYMBOL *get_assocseg(tagSYMBOL *, tagSYMBOL *, tagFUNC *);
void SsrSegmap(tagSYMBOL *, int);
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
// @ 0x101164f0 forced 0,2,3,5,8,9,10,11,13,1,4,12/6,7
tagSYMBOL *RgnMakeFuncletEntry(char *name, tagSYMBOL *base, int)
{
    int size = ssr_sizeof(SSR_LABEL);
    tagSYMBOL *sym;
    if (((tagSYMBOL * volatile&)tlsContext.freeSymbols[0xe])) {
        sym = ((tagSYMBOL * volatile&)tlsContext.freeSymbols[0xe]);
        ((tagSYMBOL * volatile&)tlsContext.freeSymbols[0xe]) = sym->next;
        memset(sym, 0, size);
    } else {
        sym = (tagSYMBOL *)getmem(4, size);
    }
    sym->kind = SSR_LABEL;
    sym->mod = tlsContext.module;
    if (tlsContext.module->flags & 2)
        sym->extra_char = getmem(4, 0x1d);
    sym->field_36 |= 0x20;
    sym->isEntry = 1;
    sym->kind = SSR_FUNCTION;
    SSSetKey(sym, newkey());
    sym->name = pstrdup(name, SymbolPool);
    sym->flags = 0;
    sym->type_3b_0 = 7;
    sym->storage_3b = 3;
    sym->isText = 1;
    _interlockedbittestandset((long *)&sym->uses, 5);
    sym->uses |= 2;
    if ((!PogoMasterFlag.value || (PogoMasterFlag.value == 2 && tlsContext.linkOrder)) && !tlsContext.managed) {
        tagSYMBOL *entry = tlsContext.func->sym;
        tagSYMBOL *segment = build_ehtext_segm(extract_base_text_segm(base));
        if (entry->flags & 0x20)
            segment = get_assocseg(entry, segment, tlsContext.func);
        sym->segment = segment;
    } else {
        sym->segment = base;
    }
    sym->isPlaced = 1;
    SsrSegmap(sym, 0);
    return sym;
}
