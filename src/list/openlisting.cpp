// The listing file of a module, opened when the first line for it is printed.
// build: /Zc:wchar_t-
#include <stdio.h>

struct tagMOD {
    char pad_0[0x2d4];
    wchar_t *listingName;                       // +0x2d4
};

extern tagMOD *g_103e7f50;                      // the module whose listing is open
extern FILE *g_103e7f54;                        // its file

wchar_t *__NMSG_TEXT(unsigned);
void io_fatal(int, wchar_t *, wchar_t *);

// @ 0x101ce7e0 exact
FILE *sub_101ce7e0(tagMOD *module)
{
    if (g_103e7f50 != module) {
        if (g_103e7f54)
            fclose(g_103e7f54);
        g_103e7f54 = 0;
        g_103e7f50 = module;
        if (_wfopen_s(&g_103e7f54, module->listingName, L"at"))
            io_fatal(0x53, __NMSG_TEXT(0xd2), module->listingName);
    }
    return g_103e7f54;
}
