// Runs the initialisers of thread-local variables when a thread starts.

typedef void (__cdecl *TlsInit)();

// The table starts with an empty entry. This image has no such initialisers, so the end follows at once.
extern "C" TlsInit g_10001020[];
extern "C" TlsInit g_10001024[];

// @ 0x101b556a exact
extern "C" int __stdcall __dyn_tls_init(void *module, unsigned long reason, void *reserved)
{
    if (reason == 2) {
        for (TlsInit *init = g_10001020 + 1; init != g_10001024; ++init) {
            if (*init)
                (*init)();
        }
    }
    return 1;
}
