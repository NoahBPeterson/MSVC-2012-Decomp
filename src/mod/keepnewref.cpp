// build: ltcg
// mod.obj: whether the new symbol is kept when it replaces an old one in a reference.

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                // 0x20
    char field_24[0x34 - 0x24];
    unsigned char kind;            // 0x34: 4 native
    char field_35[0x3d - 0x35];
    unsigned short flags3d;        // 0x3d
};
#pragma pack(pop)

// A stand-in with the callee's meaning (the original is in mod/references.cpp); the whole-program link then knows
// it leaves edx alone, and the caller keeps the old symbol there across the call. noinline keeps it a call.
__declspec(noinline) int ModNewSymHasMoreMetaInfo(tagSYMBOL *oldSym, tagSYMBOL *newSym)
{
    return (newSym->flags & 0x200000) && !(oldSym->flags & 0x200000);
}

// The new symbol is kept when it has more meta-information, or when a native symbol changes in bit 0 of flags3d.
// @ 0x100f4570 forced 0,2,3,5,6,1,4
int ModKeepNewRef(tagSYMBOL *oldSym, tagSYMBOL *newSym)
{
    if (ModNewSymHasMoreMetaInfo(newSym, oldSym))
        return 1;
    if (oldSym->kind == 4) {
        int oldBit = oldSym->flags3d & 1;
        int newBit = newSym->flags3d & 1;
        if (oldBit != newBit)
            return oldBit == 0;
    }
    return 0;
}
