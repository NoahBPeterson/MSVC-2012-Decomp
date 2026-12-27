// Makes the symbol under which a funclet is entered and puts it into the exception text section.
enum tagMEMPOOL { SymbolPool = 4 };
enum tagSSR_TYPE { SSR_FUNCTION = 4, SSR_LABEL = 14 };
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;
    char *name;
    tagMOD *mod;
    tagSYMBOL *segment;
    char field_10[0x10];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    unsigned char field_35;
    unsigned char field_36;
    char field_37[4];
    unsigned type : 5;
    unsigned storage : 4;
    unsigned field_3c : 5;
    unsigned isText : 1;
    unsigned isEntry : 1;
    unsigned field_3d : 4;
    unsigned isPlaced : 1;
    unsigned field_3e : 11;
    char field_3f[0x15];
    char *extra;
    char field_58[4];
    long uses;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *sym;
};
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
extern __declspec(thread) tagSYMBOL *volatile tls_3f4;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) int tls_107dc;
extern __declspec(thread) int tls_123f4;
// @ 0x101164f0 forced 0,2,3,5,8,9,10,11,13,1,4,12/6,7
tagSYMBOL *RgnMakeFuncletEntry(char *name, tagSYMBOL *base, int)
{
    int size = ssr_sizeof(SSR_LABEL);
    tagSYMBOL *sym;
    if (tls_3f4) {
        sym = tls_3f4;
        tls_3f4 = sym->next;
        memset(sym, 0, size);
    } else {
        sym = (tagSYMBOL *)getmem(4, size);
    }
    sym->kind = SSR_LABEL;
    sym->mod = tls_850;
    if (tls_850->flags & 2)
        sym->extra = getmem(4, 0x1d);
    sym->field_36 |= 0x20;
    sym->isEntry = 1;
    sym->kind = SSR_FUNCTION;
    SSSetKey(sym, newkey());
    sym->name = pstrdup(name, SymbolPool);
    sym->flags = 0;
    sym->type = 7;
    sym->storage = 3;
    sym->isText = 1;
    _interlockedbittestandset(&sym->uses, 5);
    sym->uses |= 2;
    if ((!PogoMasterFlag.value || (PogoMasterFlag.value == 2 && tls_107dc)) && !tls_123f4) {
        tagSYMBOL *entry = tls_dccc->sym;
        tagSYMBOL *segment = build_ehtext_segm(extract_base_text_segm(base));
        if (entry->flags & 0x20)
            segment = get_assocseg(entry, segment, tls_dccc);
        sym->segment = segment;
    } else {
        sym->segment = base;
    }
    sym->isPlaced = 1;
    SsrSegmap(sym, 0);
    return sym;
}
