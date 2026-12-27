// Marks an external entry and everything it calls as referenced.
struct tagMOD;
struct tagSYMBOL;
struct tagCALLEE {
    tagCALLEE *next;
    union {
        unsigned long key;
        tagSYMBOL *sym;
    };
    unsigned short field_8;
    unsigned char flags;
};
struct tagFUNCINFO { char field_0[0x14]; tagCALLEE *callees; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x2f];
    unsigned typeInfo;
    char field_3f[0x15];
    int field_54;
    tagFUNCINFO *info;
    char field_5c[0x36];
    tagSYMBOL *sub92;
    tagSYMBOL *sub96;
};
#pragma pack(pop)
extern __declspec(thread) tagMOD *tls_850;
int ModMarkSymAsReferenced(tagSYMBOL *sym, int flags);
void ModAddNotReadyList(tagSYMBOL *sym);
static __forceinline int MarkInModule(tagSYMBOL *s)
{
    return s && s->module == tls_850 && ModMarkSymAsReferenced(s, 0);
}

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> ModuleGeneratesCode;
void ModMarkSubsidiariesAsReferenced(tagSYMBOL *);
int InlCanInlineDllImport(tagSYMBOL *, int);
tagSYMBOL *symlook(unsigned long, tagMOD *);
int ModUpdateSsrFromCall(tagSYMBOL *, tagSYMBOL *);
void ModCheckReplacedSymtabReferences(tagSYMBOL *, unsigned short);
// @ 0x10115e80 forced 0,9,10,11,12,14,22,15,17,18,19,21,23,16,20/1,2,3,4,5,6,7,8,13; conv ?ModMarkSymAsReferenced@@YIHPAUtagSYMBOL@@H@Z dead=1; frame align on
void ModMarkExtEntryReferenced(tagSYMBOL *sym, int flags)
{
    ModuleGeneratesCode.value = 1;
    if (sym->field_54) {
        if (MarkInModule(sym->sub92))
            ModAddNotReadyList(sym->sub92);
        if (MarkInModule(sym->sub96))
            ModAddNotReadyList(sym->sub96);
    }
    if (sym->typeInfo & 0x8000)
        ModMarkSubsidiariesAsReferenced(sym);
    tagFUNCINFO *info = sym->info;
    if (!info)
        return;
    if ((sym->typeInfo & 0x400) && !InlCanInlineDllImport(sym, 0))
        return;
    for (tagCALLEE *c = info->callees; c; c = c->next) {
        tagSYMBOL *callee = (c->flags & 1) ? c->sym : symlook(c->key, sym->module);
        if (callee) {
            int changed = ModUpdateSsrFromCall(callee, sym);
            ModCheckReplacedSymtabReferences(callee, c->field_8);
            if (changed)
                ModMarkSubsidiariesAsReferenced(callee);
        }
    }
}
