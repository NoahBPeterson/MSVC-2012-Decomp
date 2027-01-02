// Machine-dependent alignment decisions.

// @ 0x10047e90 forced 0,3,5,6,4,1,2
long __fastcall align_base(long size, long mode, long align)
{
    if (mode == 2) {
        if (align > 1)
            return (size + 1) & ~1;
    } else if (mode == 1) {
        return size;
    }
    return (size + align - 1) & ~(align - 1);
}

// @ 0x10197f60 forced 0,3,7,10,4,5,6,8,9,1,2
int __fastcall MdmSizeBasedAlignment(int size, int align)
{
    int result = align;
    if (size >= 0x40) {
        if (align < 0x10)
            result = 0x10;
    } else if (size < 8) {
        if (align < 4 && size >= 2)
            result = 4;
    } else {
        if (align < 8)
            result = 8;
    }
    return result;
}

struct tagSYMBOL;
#pragma pack(push, 1)
struct AlignState {
    char pad_0[0x18];
    int field_18;
    char pad_1c[0x43 - 0x1c];
    int field_43;
};
#pragma pack(pop)
int __fastcall MdmDataAlignment(tagSYMBOL *);

struct SymbolAlign {
    char pad_0[0xc];
    AlignState *state;
    char pad_10[0x18 - 0x10];
    int field_18;
    int field_1c;
};

// @ 0x10196790 forced 0,2,1
void __fastcall allocate(tagSYMBOL *sym)
{
    SymbolAlign *s = (SymbolAlign *)sym;
    int align = MdmDataAlignment(sym);
    AlignState *st = s->state;
    if (align > st->field_43)
        st->field_43 = align;
    int off = st->field_18;
    off = (off + align - 1) & ~(align - 1);
    s->field_18 = off;
    st->field_18 = s->field_1c + off;
}
