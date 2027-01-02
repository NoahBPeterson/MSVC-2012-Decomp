// build: /Zc:wchar_t-
#include "module.h"
#include "context.h"
// The warning level of a module: bits 7 to 9 of its flags.
static __forceinline unsigned WarningLevelOf(const tagMOD *module)
{
    return (module->flags >> 7) & 7;
}
int GetWarnLevel(int);
__declspec(noreturn) void assert(const unsigned short *, int);

enum WarningLevel { Default = 0, Always = 5, Disabled = 13, Enabled = 14 };

// @ 0x100fa4e0 forced 0,1,2,3,13,14,9,11,12,10,7/4,5,6,8
int WillEmitWarning(unsigned level, int code)
{
    int setting = GetWarnLevel(code);
    switch (setting) {
    case Default:
        if (tlsContext.module->flags & 0x400)
            return 1;
        break;
    case 1: case 2: case 3: case 4:
        level = setting;
        break;
    case Disabled:
        return 0;
    default:
        // Keep the sign check so negative settings go directly to the assertion.
        if (setting > 0 && (setting == Always || setting == Enabled))
            return 1;
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0xa0);
    }
    return WarningLevelOf(tlsContext.module) >= level && level != 6;
}

// @ 0x101aaad0 forced 0,1,2,5,6,13,14,15,16,17,20,27,18,19,25,3,4,21,23/7,8,9,10,26,24,11,12,22
short MergeInlineeWarning(short caller, short inlinee)
{
    short level = !caller ? WarningLevelOf(tlsContext.module) ? (short)WarningLevelOf(tlsContext.module) : Disabled : caller;
    switch (level) {
    case 1: case 2: case 3: case 4:
        switch (inlinee) {
        case Default: case Enabled:
            return caller;
        case 1: case 2: case 3: case 4:
            if (level > inlinee)
                return caller;
            return inlinee;
        case Always: return Always;
        case Disabled: return Disabled;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x181);
        }
    case Always:
        if (inlinee == Disabled)
            return Disabled;
        return Always;
    case Disabled:
        return Disabled;
    case Enabled:
        return inlinee;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x18e);
    }
}
