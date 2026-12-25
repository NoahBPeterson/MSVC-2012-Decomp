// Drops one reference to the stream and frees it with the last one.
struct CMemoryIStream {
    virtual long __stdcall QueryInterface(const void *, void **);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    unsigned size;                 // +4: bytes in the buffer
    char *data;                    // +8: the buffer
    unsigned position;             // +c: bytes read so far
    unsigned refcount;             // +10

};
extern const unsigned short g_1003ec80[];
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
// The global operator delete through its import; its own declaration cannot be repeated as dllimport (C2375).
#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);
// @ 0x102402f0 exact
unsigned long __stdcall CMemoryIStream::Release()
{
    if (!refcount)
        assert(g_1003ec80, 0x310);
    unsigned long count = --refcount;
    if (!count) {
        __identifier("??3@YAXPAX@Z")(this);
        count = 0;
    }
    return count;
}
