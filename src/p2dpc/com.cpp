// build: /O2
// COM reference counting for the DPC include handlers, from p2dpc.obj.
#include "fleet/p2dpc_s018.h"

enum _D3D_INCLUDE_TYPE;
struct _GUID;
struct IntrinsicsIncludeHandler {
    virtual long __stdcall Open(_D3D_INCLUDE_TYPE, const char *, const void *, const void **, unsigned *);
    virtual long __stdcall Close(const void *);
    virtual long __stdcall QueryInterface(_GUID &, void **);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

// @ 0x1022acb0 exact
unsigned long __stdcall IntrinsicsIncludeHandler::AddRef() { return 2; }

// @ 0x102365f0 exact
unsigned long __stdcall IntrinsicsIncludeHandler::Release() { return 1; }

// Nothing to close and no other interface. The linker keeps one copy of these and of CMemoryIStream::Commit and SetSize.
long IntrinsicsIncludeHandler::Close(const void *) { return 0; }
long IntrinsicsIncludeHandler::QueryInterface(_GUID &, void **) { return 0x80004001; }
