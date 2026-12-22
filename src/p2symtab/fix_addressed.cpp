class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil;
extern int g_103ea430;
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0[2];
    tagMOD *module;
    char field_c[0x14];
    unsigned flags;
    char field_24[16];
    unsigned char kind;
    char field_35[6];
    union {
        unsigned attributes;
        struct { unsigned short field_3b; unsigned char flags_3d, field_3e; };
    };
    unsigned char storageFlags;
    char field_40[0x1c];
    unsigned long aliasKey;
};
#pragma pack(pop)
tagSYMBOL *symlook(unsigned long, tagMOD *);

static __forceinline bool NeedsAddress(tagSYMBOL *s)
{
    if (s->kind == 1 && ((s->storageFlags & 0x20) || (s->flags & 0x400)))
        return true;
    if (s->kind == 4) {
        if (s->flags_3d & 1) {
            tagSYMBOL *alias = symlook(s->aliasKey, s->module);
            if (alias)
                alias->flags |= 0x2000;
        }
        if (s->flags & 0x200000)
            return true;
    } else if ((s->flags & 0x200000) && (s->flags & 0x1000000))
        return true;
    if (s->attributes & 0x200)
        return true;
    if (Ltcg.value && !Fcvtcil.value)
        return false;
    if (s->kind == 1 && (s->attributes & 0x1e0) != 0x80)
        return true;
    return s->kind == 4 && (s->attributes & 0x1e0) != 0x60;
}

// @ 0x10123280 open 79% layout: shrinkwrap off, spill k0x1e0 and reg k0x2000 edi recover the masks, but the two flag tests share one conditional jump.
void SsrFixAaAddressed(tagSYMBOL *s)
{
    if (s->flags & 0x2000)
        return;
    if (!g_103ea430 || ((s->kind == 1 || s->kind == 4) && NeedsAddress(s)))
        s->flags |= 0x2000;
}
