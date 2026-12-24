// build: /Zc:wchar_t-
// The back end's number for a calling convention of a metadata signature (imeta.obj).
#include "metadata.h"

enum CorCallingConvention {
    IMAGE_CEE_CS_CALLCONV_DEFAULT = 0,
    IMAGE_CEE_CS_CALLCONV_C = 1,
    IMAGE_CEE_CS_CALLCONV_STDCALL = 2,
    IMAGE_CEE_CS_CALLCONV_THISCALL = 3,
    IMAGE_CEE_CS_CALLCONV_FASTCALL = 4,
    IMAGE_CEE_CS_CALLCONV_VARARG = 5,
    IMAGE_CEE_CS_CALLCONV_FIELD = 6,
    IMAGE_CEE_CS_CALLCONV_LOCAL_SIG = 7,
    IMAGE_CEE_CS_CALLCONV_PROPERTY = 8,
    IMAGE_CEE_CS_CALLCONV_GENERICINST = 10
};

// @ 0x101ee7c0 exact
int sub_101ee7c0(int convention)
{
    switch (convention) {
    case IMAGE_CEE_CS_CALLCONV_DEFAULT:
    case IMAGE_CEE_CS_CALLCONV_GENERICINST:
        return 0xc;
    case IMAGE_CEE_CS_CALLCONV_VARARG:
        return 0x4c;
    case IMAGE_CEE_CS_CALLCONV_FIELD:
    case IMAGE_CEE_CS_CALLCONV_LOCAL_SIG:
    case IMAGE_CEE_CS_CALLCONV_PROPERTY:
        assert(IMETA_FILE, 0xc09);
        __assume(0);
    default:
        // A switch of its own: with all cases in one switch the compiler makes a jump table.
        switch (convention) {
        case IMAGE_CEE_CS_CALLCONV_C:
            return 0;
        case IMAGE_CEE_CS_CALLCONV_STDCALL:
            return 0x10;
        case IMAGE_CEE_CS_CALLCONV_THISCALL:
            return 0x14;
        case IMAGE_CEE_CS_CALLCONV_FASTCALL:
            return 4;
        default:
            assert(IMETA_FILE, 0xc18);
            __assume(0);
        }
    }
}
