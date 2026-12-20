// XObjHandler6::IObjFileForFile2 (utccom.obj): forwards to slot 5, then reports the owner's flags.
struct IObjFile2;
enum __MIDL___MIDL_itf_objint_0000_0000_0002 { ObjFileKind0 };

// The object this handler is embedded in; its pointer sits 0x14 bytes before the interface.
struct ObjFileOwner {
    char field_0[0x394];
    union {
        unsigned long flags394;
        struct { unsigned short field_394; unsigned char flags396, flags397; };
    };
    unsigned long flags398;
};

struct CC2 {
    struct XObjHandler6 {
        virtual long __stdcall IObjFileForFile2(unsigned short *, unsigned short, unsigned long, unsigned long,
            unsigned long long, __MIDL___MIDL_itf_objint_0000_0000_0002, IObjFile2 **, unsigned long *);
    };
};

// @ 0x100f7c00 open 100% layout: profile moves the three rare or/and blocks after the ret
long __stdcall CC2::XObjHandler6::IObjFileForFile2(unsigned short *name, unsigned short a, unsigned long b,
    unsigned long c, unsigned long long d, __MIDL___MIDL_itf_objint_0000_0000_0002 kind, IObjFile2 **file,
    unsigned long *flags)
{
    void **vt = *(void ***)this;
    long rc = ((long (__stdcall *)(void *, unsigned short *, unsigned short, unsigned long, unsigned long,
        unsigned long long, __MIDL___MIDL_itf_objint_0000_0000_0002, IObjFile2 **))vt[5])(this, name, a, b, c, d, kind, file);
    if (rc == 0) {
        if (!(((ObjFileOwner *)((void **)this)[-5])->flags398 & 0x4000))
            *flags &= ~1UL;
        else
            *flags |= 1;
        if (((ObjFileOwner *)((void **)this)[-5])->flags396 & 1)
            *flags |= 2;
        else
            *flags &= ~2UL;
        if (!(((ObjFileOwner *)((void **)this)[-5])->flags394 & 0x20000))
            *flags &= ~4UL;
        else
            *flags |= 4;
    }
    return 0;
}
