// Decrements the COM reference count of a CStream and frees it at zero.
#include <new>

class CStream {
public:
    virtual void QueryInterfaceStub();
    int pad_04;
    unsigned long refCount; // 0x08

    virtual unsigned long __stdcall Release();
};

// @ 0x101b3e10 open 86% other: whole body; original calls __imp_??3@YAXPAX@Z in a cold block while predefined operator delete emits a direct call (dllimport redeclaration is C2375)
unsigned long __stdcall CStream::Release()
{
    unsigned long ref = --refCount;
    if (ref == 0)
        delete this;
    return ref;
}
