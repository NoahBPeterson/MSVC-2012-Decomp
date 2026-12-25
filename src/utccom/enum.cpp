// Enumeration helpers for external filenames.
namespace CEnumExternalFilenames {
struct EnumData {
    void *vtable;
    wchar_t *names;
    int field_14;
    int limit;
    int index;
    int field_8;
    int field_4;
    virtual void dummy();
};
struct IEnum {
    virtual long __stdcall Skip(unsigned long);
};
struct XEnumExternalFilenames2 : EnumData, IEnum {
    long __stdcall Skip(unsigned long);
};

// @ 0x10224b70 exact
long __stdcall XEnumExternalFilenames2::Skip(unsigned long n)
{
    XEnumExternalFilenames2 *self = this;
    while (n) {
        n--;
        if (self->index >= self->limit)
            break;
        self->index += 2;
        while (self->names[self->index])
            self->index++;
        self->index++;
    }
    return 0;
}
}
