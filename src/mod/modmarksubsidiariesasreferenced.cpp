// Marks the subsidiary symbols of a symbol as referenced when they belong to the current module.
struct tagMOD;
struct tagSYMBOL;
struct tagSUBS {
    tagSYMBOL *first;
    tagSYMBOL *sym;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x2f];
    unsigned typeInfo;
    char field_3f[0x15];
    tagSUBS *subs;
    char field_58[0x3a];
    tagSYMBOL *sub92;
    tagSYMBOL *sub96;
    tagSYMBOL *sub9a;
};
#pragma pack(pop)
extern __declspec(thread) tagMOD *tls_850;
int ModMarkSymAsReferenced(tagSYMBOL *sym, int flags);
void ModAddNotReadyList(tagSYMBOL *sym);
static __forceinline int MarkInModule(tagSYMBOL *s)
{
    return s && s->module == tls_850 && ModMarkSymAsReferenced(s, 0);
}

// @ 0x10116460 forced 0,22/1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21; conv ?ModMarkSymAsReferenced@@YIHPAUtagSYMBOL@@H@Z dead=1; frame align pad
void ModMarkSubsidiariesAsReferenced(tagSYMBOL *sym)
{
    if (!sym->subs)
        return;
    if (MarkInModule(sym->subs->sym))
        ModAddNotReadyList(sym->subs->sym);
    tagSYMBOL *s = sym->subs->first;
    if (!s)
        return;
    if (MarkInModule(s))
        ModAddNotReadyList(s);
    if (!(s->typeInfo & 0x8000))
        return;
    if (MarkInModule(s->sub92))
        ModAddNotReadyList(s->sub92);
    if (MarkInModule(s->sub96))
        ModAddNotReadyList(s->sub96);
    if (MarkInModule(s->sub9a))
        ModAddNotReadyList(s->sub9a);
}
