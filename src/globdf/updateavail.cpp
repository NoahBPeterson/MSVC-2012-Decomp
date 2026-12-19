// globdf.obj: updating availability data-flow sets.

struct tagBV;
void __fastcall SbvAnd(tagBV *a, tagBV *b);
void __fastcall SbvCalcDataFlow(tagBV *a, tagBV *b, tagBV *c, tagBV *d, unsigned char *e);

struct tagBLOCK {
    char pad_0[8];
    void *field_8;                // 0x8
    char pad_c[0xc];              // 0xc..0x17
    int field_18;                 // 0x18
    char pad_1c[0x28];            // 0x1c..0x43
    void *field_44;               // 0x44
    void *field_48;               // 0x48
    char pad_4c[4];               // 0x4c
    void *field_50;               // 0x50
    void *field_54;               // 0x54
};

struct AvailList {
    char pad_0[4];
    AvailList *next;              // 4
    void *field_8;                // 8
};

// @ 0x1018dd60 exact
template <bool B>
void GdfUpdateAvail(tagBLOCK *block, unsigned char *changed)
{
    AvailList *p = (AvailList *)block->field_8;
    if (p && !(block->field_18 & 0x100000)) {
        for (; p; p = p->next)
            SbvAnd((tagBV *)block->field_50, *(tagBV **)((char *)p->field_8 + 0x54));
    }
    SbvCalcDataFlow((tagBV *)block->field_54, (tagBV *)block->field_44,
                    (tagBV *)block->field_50, (tagBV *)block->field_48, changed);
}

template void GdfUpdateAvail<true>(tagBLOCK *, unsigned char *);
