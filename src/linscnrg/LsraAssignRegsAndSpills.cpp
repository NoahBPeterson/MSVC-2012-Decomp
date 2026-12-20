// Linear-scan allocator: after intervals are processed, insert stores, then reloads, then colour each interval.
struct tagFUNC;

struct tagLSRAINTERVAL {
    char pad_00[0x18];
    int field_18;           // +0x18
    char pad_1c[0xc];
    int field_28;           // +0x28
};

struct LSRANODE {
    char pad_00[0x34];
    LSRANODE *next;         // +0x34
    char pad_38[4];
    tagLSRAINTERVAL *info;         // +0x3c
};

extern __declspec(thread) LSRANODE *tls_ed48;

void __fastcall LsraInsertStores(tagLSRAINTERVAL *info);
void __fastcall LsraInsertReloads(tagLSRAINTERVAL *info);
void __fastcall LsraColorInterval(tagLSRAINTERVAL *info);

// @ 0x101474a0 layout
void __fastcall LsraAssignRegsAndSpills(tagFUNC *fn)
{
    LSRANODE *n;

    for (n = tls_ed48; n; n = n->next)
        if (n->info->field_18 == 0 && n->info->field_28 != 0)
            LsraInsertStores(n->info);
    for (n = tls_ed48; n; n = n->next)
        if (n->info->field_18 == 0 && n->info->field_28 != 0)
            LsraInsertReloads(n->info);
    for (n = tls_ed48; n; n = n->next)
        if (n->info->field_18 == 0)
            LsraColorInterval(n->info);
}
