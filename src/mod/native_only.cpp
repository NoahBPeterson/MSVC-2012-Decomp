struct tagMOD { char field_0[0x398]; unsigned flags; };
extern __declspec(thread) tagMOD *tls_850;
struct Descriptor {
    void *entry;
    char field_4[16];
    signed char kind;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x17];
    unsigned attributes;
    char field_3f[0x15];
    Descriptor *descriptor;
    int field_58;
    volatile unsigned flags_5c; // The flag is extracted from a full word load.
    char field_60[0x32];
    int field_92;
};
#pragma pack(pop)
int is_entrypoint_helper(tagSYMBOL *, int);

// @ 0x101abda0 forced 0,13,14/1,2,3,4,5,6,7,8,9,10,11,12
int ModManagedGlobalDefIsNativeOnly(tagSYMBOL *s)
{
    unsigned flags = tls_850->flags;
    if (!(flags & 2) || (flags & 1) || !(s->attributes & 0x8000) ||
        (s->attributes & 0x1e0) != 0xa0)
        return 0;
    if (s->descriptor && s->descriptor->kind >= 0 && s->descriptor->kind <= 5)
        return 0;
    if ((s->attributes & 0x400) ||
        ((s->flags & 12) == 12 && is_entrypoint_helper(s, 0)))
        return 0;
    if (s->field_92 || s->descriptor->entry)
        return 0;
    unsigned high = s->flags_5c >> 16;
    return ~high & 1;
}
