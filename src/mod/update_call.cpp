#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned attributes;
    char field_3f[0x15];
    tagSYMBOL **descriptor;
    int field_58;
    unsigned flags_5c;
};
#pragma pack(pop)
tagSYMBOL *WvmLoGetFuncDescrSym(tagSYMBOL *, unsigned char);

// @ 0x10116260 forced 0,1,2,3,4,5,6,20,21/7,8,9,10,11,12,13,14,15,16,17,18,19; prio sym first; reg sym ebx; reg other edi; reg original esi; shrinkwrap off
int ModUpdateSsrFromCall(tagSYMBOL *sym, tagSYMBOL *callee)
{
    if (sym->kind != 4 || !(sym->attributes & 0x8000) ||
        callee->kind != 4 || !(callee->attributes & 0x8000) ||
        (callee->attributes & 0x20000) || (callee->flags & 0x200000) ||
        !(sym->flags & 0x200000))
        return 0;
    unsigned saved = 0;
    tagSYMBOL *other = sym->descriptor ? *sym->descriptor : 0;
    if (other && (other->attributes & 0x8000))
        saved = other->flags_5c & 0x20;
    unsigned original = sym->flags_5c;
    WvmLoGetFuncDescrSym(sym, 1);
    original &= 0x20;
    __assume(original <= 0x20);
    if (!original)
        sym->flags_5c &= ~0x20;
    if (other && (other->attributes & 0x8000) && !saved)
        other->flags_5c &= ~0x20;
    return 1;
}
