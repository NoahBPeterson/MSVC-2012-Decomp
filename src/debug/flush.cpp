// Flush all debug output streams.
extern "C" __declspec(dllimport) void *__cdecl __iob_func(void);
extern "C" __declspec(dllimport) int __cdecl fflush(void *);

struct DbState {
    char pad[0x6e4];
    int flag;
};
extern __declspec(thread) DbState tls_8;             // debug state, TLS offset 8
extern __declspec(thread) void *tls_9878;           // debug stream
extern __declspec(thread) void *tls_6e8;            // secondary stream

void __fastcall dbflushbuffers(void);

// @ 0x101c0660 open schedule: with frame align pad every instruction is there; the original pops the argument of the first fflush before the second __iob_func call, ours pops both together
void __fastcall dbprint_flush(void)
{
    DbState *state = &tls_8;
    if (state && state->flag)
        dbflushbuffers();
    fflush((char *)__iob_func() + 0x20);
    fflush((char *)__iob_func() + 0x40);
    void *stream = tls_9878;
    if (stream)
        fflush(stream);
    stream = tls_6e8;
    if (stream)
        fflush(stream);
}
