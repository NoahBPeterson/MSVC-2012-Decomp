// build: ltcg
// mod.obj: whether the new symbol is kept when it replaces an old definition.

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x1c];
    int field_1c;                  // ordering key
    unsigned flags_20;             // 0x20
    char field_24[0x34 - 0x24];
    unsigned char kind;            // 0x34: 1 or 4 matter here
    char field_35[0x3b - 0x35];
    unsigned flags_3b;             // 0x3b: bits 5..8 are a class
};
#pragma pack(pop)

// @ 0x10196480 layout
int __fastcall ModKeepNewDef(tagSYMBOL *newSym, tagSYMBOL *oldSym)
{
    unsigned char kind = newSym->kind;
    unsigned flags;
    if ((kind == 1 && ((flags = newSym->flags_3b) & 0x1e0) != 0x40) ||
        (kind == 4 && ((flags = newSym->flags_3b) & 0x1e0) == 0xa0)) {
        if ((newSym->flags_20 & 0x200000) && !(oldSym->flags_20 & 0x200000))
            return 1;
        if (oldSym->kind == 4 && (oldSym->flags_3b & 0x20000) && !(flags & 0x20000))
            return 1;
    }
    if (newSym->flags_20 & 0x20000) {
        if (newSym->field_1c > oldSym->field_1c)
            return 1;
        if (newSym->field_1c == oldSym->field_1c && !(oldSym->flags_20 & 0x20000))
            return 1;
    }
    return 0;
}
