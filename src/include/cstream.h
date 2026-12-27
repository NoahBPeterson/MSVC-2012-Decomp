#pragma once

struct _GUID;
struct IStream;
struct tagSTATSTG;
union _LARGE_INTEGER {
    struct {
        unsigned long LowPart;
        long HighPart;
    };
    __int64 QuadPart;
};
union _ULARGE_INTEGER {
    struct {
        unsigned long LowPart;
        unsigned long HighPart;
    };
    unsigned __int64 QuadPart;
};

extern void *(__cdecl *g_103fc9c8)(unsigned);     // the import of operator new

// The stream that the metadata of a /clr module is saved to: an IStream that hands every write to a function and does
// hardly anything else.
class CStream {
public:
    unsigned long (__fastcall *write)(unsigned char *, unsigned long);
    unsigned long references;
    unsigned long length;               // what was written so far

    static void *operator new(unsigned size) throw() { return g_103fc9c8(size); }
    CStream() : references(1) {}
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
};
