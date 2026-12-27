// The listing file of a module, opened when the first line for it is printed.
// build: /Zc:wchar_t-
#include <stdio.h>

struct tagMOD {
    char pad_0[0x2d4];
    wchar_t *listingName;                       // +0x2d4
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> g_103e7f50;                      // the module whose listing is open
struct _iobuf;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e7f54;                        // its file

wchar_t *__NMSG_TEXT(unsigned);
void io_fatal(int, wchar_t *, wchar_t *);

// @ 0x101ce7e0 exact
FILE *sub_101ce7e0(tagMOD *module)
{
    if (g_103e7f50.value != module) {
        if (((FILE *)g_103e7f54.value))
            fclose(((FILE *)g_103e7f54.value));
        g_103e7f54.value = 0;
        g_103e7f50.value = module;
        if (_wfopen_s(&((FILE *)g_103e7f54.value), module->listingName, L"at"))
            io_fatal(0x53, __NMSG_TEXT(0xd2), module->listingName);
    }
    return ((FILE *)g_103e7f54.value);
}
