// Hands out the object handler of the compiler, made on the first request.
#include <new>
#include "staticvalue.h"
#include "utccom.h"

extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
#pragma function(memcmp)
#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void *__cdecl __identifier("??2@YAPAXI@Z")(unsigned);
void DllInitLtcg();
extern const _GUID g_1000164c, g_1000163c;
// @ 0x100f8280 forced 0,1,2,3,5,6,8,10,12,13,4,7,9,11
long __stdcall DllGetObjHandler(const _GUID *clsid, const _GUID *iid, void **out)
{
    static StaticValue<CC2 *> g_1030402c;
    if (memcmp(&g_1000164c, clsid, 16) && memcmp(&g_1000163c, clsid, 16))
        return 0x80040111;
    void *place = __identifier("??2@YAPAXI@Z")(sizeof(CC2));
    g_1030402c.value = place ? new (place) CC2 : 0;
    if (!g_1030402c.value)
        return 0x8007000e;
    if (!g_1030402c.value->ExternalQueryInterface(iid, out))
        return 0x80004002;
    DllInitLtcg();
    return 0;
}
