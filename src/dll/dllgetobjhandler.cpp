// Hands out the object handler of the compiler, made on the first request.
struct _GUID {
    unsigned long data[4];
};
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
#pragma function(memcmp)
#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void *__cdecl __identifier("??2@YAPAXI@Z")(unsigned);
void DllInitLtcg();
class CC2 {
    int refs, field_4, field_8, field_c;
    struct XObjFile2 { virtual long QueryInterface(); } objFile;
    struct XObjHandler6 { virtual long QueryInterface(); } objHandler;
    struct XEnumPublics { virtual long QueryInterface(); } enumPublics;
    struct XCOFFObj { virtual long QueryInterface(); } coffObj;
public:
    static __forceinline void *__cdecl operator new(unsigned size) { return __identifier("??2@YAPAXI@Z")(size); }
    __forceinline CC2() { refs = 0; field_c = 0; field_4 = 0; field_8 = 0; }
    int ExternalQueryInterface(const _GUID *, void **);
};
extern unsigned g_103fa9b4;
extern CC2 *g_1030402c;
extern const _GUID g_1000164c, g_1000163c;
// @ 0x100f8280 forced 0,1,2,3,5,6,8,10,12,13,4,7,9,11
long __stdcall DllGetObjHandler(const _GUID *clsid, const _GUID *iid, void **out)
{
    if (!(g_103fa9b4 & 1)) {
        g_103fa9b4 |= 1;
        g_1030402c = 0;
    }
    if (memcmp(&g_1000164c, clsid, 16) && memcmp(&g_1000163c, clsid, 16))
        return 0x80040111;
    g_1030402c = new CC2;
    if (!g_1030402c)
        return 0x8007000e;
    if (!g_1030402c->ExternalQueryInterface(iid, out))
        return 0x80004002;
    DllInitLtcg();
    return 0;
}
