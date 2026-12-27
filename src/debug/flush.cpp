// Flush all debug output streams.
#include "context.h"
extern "C" __declspec(dllimport) void *__cdecl __iob_func(void);
extern "C" __declspec(dllimport) int __cdecl fflush(void *);

void __fastcall dbflushbuffers(void);

// @ 0x101c0660 forced frame align pad+callee
void __fastcall dbprint_flush(void)
{
    CContext *state = &tlsContext;
    if (state && state->tls_6ec)
        dbflushbuffers();
    fflush((char *)__iob_func() + 0x20);
    fflush((char *)__iob_func() + 0x40);
    void *stream = ((void *&)tlsContext.tls_9878);
    if (stream)
        fflush(stream);
    stream = tlsContext.tls_6e8;
    if (stream)
        fflush(stream);
}
