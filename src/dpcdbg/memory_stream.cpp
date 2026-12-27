// build: /O2
// The in-memory IStream that collects the bytes of the generated debug information.
struct IStream;
struct _GUID { unsigned long a, b, c; unsigned char d[8]; };
union _LARGE_INTEGER;
struct tagSTATSTG {
    char fill0[4];
    unsigned long type;            // +4
    unsigned long cbSizeLow;       // +8
    unsigned long cbSizeHigh;      // +c
    char rest[0x3c];
};
union _ULARGE_INTEGER {
    struct { unsigned long low, high; } part;
    unsigned __int64 QuadPart;
};

extern "C" void __cdecl memset(void *, int, unsigned);
extern "C" void __cdecl memcpy(void *, const void *, unsigned);
extern "C" const _GUID IID_IStream;
extern "C" const _GUID IID_IUnknown;
extern "C" long __fastcall IsEqualGUID(const _GUID &, const _GUID &);

struct CMemoryIStream {
    virtual long __stdcall QueryInterface(const _GUID &, void **);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall Read(void *, unsigned long, unsigned long *);
    virtual long __stdcall Write(const void *, unsigned long, unsigned long *);
    virtual long __stdcall Seek(_LARGE_INTEGER, unsigned long, _ULARGE_INTEGER *);
    virtual long __stdcall SetSize(_ULARGE_INTEGER);
    virtual long __stdcall CopyTo(IStream *, _ULARGE_INTEGER, _ULARGE_INTEGER *, _ULARGE_INTEGER *);
    virtual long __stdcall Commit(unsigned long);
    virtual long __stdcall Revert();
    virtual long __stdcall LockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long);
    virtual long __stdcall UnlockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long);
    virtual long __stdcall Stat(tagSTATSTG *, unsigned long);
    virtual long __stdcall Clone(IStream **);

    unsigned size;                 // +4: bytes in the buffer
    char *data;                    // +8: the buffer
    unsigned position;             // +c: bytes read so far
    unsigned refcount;             // +10
};

// @ 0x1023e140 exact
long __stdcall CMemoryIStream::Commit(unsigned long) { return 0; }

// @ 0x1023de90 exact
unsigned long __stdcall CMemoryIStream::AddRef() { return ++refcount; }

// @ 0x1023df20 exact
long __stdcall CMemoryIStream::Clone(IStream **out)
{
    *out = 0;
    return 0x80004001;             // E_NOTIMPL
}

// @ 0x10240330 exact
long __stdcall CMemoryIStream::Revert() { return 0x80004001; }

// The linker keeps one copy of these three and XObjHandler6::Init (com_stubs.cpp).
long CMemoryIStream::CopyTo(IStream *, _ULARGE_INTEGER, _ULARGE_INTEGER *, _ULARGE_INTEGER *) { return 0x80004001; }
long CMemoryIStream::LockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long) { return 0x80004001; }
long CMemoryIStream::UnlockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long) { return 0x80004001; }

// @ 0x102403f0 exact
long __stdcall CMemoryIStream::SetSize(_ULARGE_INTEGER) { return 0x80004001; }

// @ 0x10240520 exact
long __stdcall CMemoryIStream::Write(const void *, unsigned long, unsigned long *) { return 0x80004001; }

// @ 0x10240480 exact
long __stdcall CMemoryIStream::Stat(tagSTATSTG *st, unsigned long)
{
    memset(st, 0, 0x48);
    st->type = 2;                  // STGTY_STREAM
    st->cbSizeLow = size;
    st->cbSizeHigh = 0;
    return 0;
}

// @ 0x1023fb30 forced 0,1,3,2,4; speed off
long __stdcall CMemoryIStream::QueryInterface(const _GUID &riid, void **ppv)
{
    if (!IsEqualGUID(riid, IID_IStream) && !IsEqualGUID(riid, IID_IUnknown)) {
        *ppv = 0;
        return 0x80004002;         // E_NOINTERFACE
    }
    *ppv = this;
    AddRef();
    return 0;
}

// CMemoryIStream::Read (0x1023fb80) is in dpcdbg/memory_stream_read.cpp (built without /O2).
