// build: /GS /Zc:wchar_t-
struct HINSTANCE__;
extern "C" {
__declspec(dllimport) HINSTANCE__ *__stdcall LoadLibraryExW(const unsigned short *, void *, unsigned long);
__declspec(dllimport) void *__stdcall FindResourceW(HINSTANCE__ *, const unsigned short *, const unsigned short *);
__declspec(dllimport) void *__stdcall LoadResource(HINSTANCE__ *, void *);
}
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<HINSTANCE__ *, ValidateNoWorkerWrite> UIHandle;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> CluiPath;
HINSTANCE__ *LoadCLUI(unsigned short *, unsigned);
void __cdecl print(const unsigned short *, ...);
__declspec(noreturn) void ExitP2(int);
__declspec(noreturn) void assert(const unsigned short *, int);
unsigned short *pwcsdup(const unsigned short *, int);
extern unsigned short g_100163bc[];

// @ 0x100f7a50 forced 0,1,2,11,12,13,16,18/3,4,5,8,6,7,9,10,14,17,15
unsigned short *get_message(const unsigned short *text)
{
    unsigned short buffer[384];
    unsigned short *out = buffer;
    while (*text) {
        if (*text == '\\') {
            if (buffer + 384 <= out)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\get_err.c", 0x97);
            ++text;
            if (*text == 'n')
                *out++ = '\n';
            else if (*text == 't')
                *out++ = '\t';
            else
                *out++ = '\\';
        }
        if (buffer + 384 <= out)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\get_err.c", 0xa1);
        *out++ = *text++;
    }
    *out = 0;
    return pwcsdup(buffer, 8);
}

// @ 0x100f79c0 forced 0,1,3,9,10,11,12,5,6,7,4/2~,8; frame align pad; conv ?LoadCLUI@@YIPAUHINSTANCE__@@PAGI@Z dead=0,1; counts entry=1000 fill; speed off
unsigned short *get_msg(int id, int)
{
    if (!UIHandle.value) {
        if (CluiPath.value)
            UIHandle.value = LoadLibraryExW(CluiPath.value, 0, 2);
        if (!UIHandle.value)
            UIHandle.value = LoadCLUI(0, 0);
        if (!UIHandle.value) {
            print(L"fatal error C1510: Cannot load language resource clui.dll.\n");
            ExitP2(0);
        }
    }
    // RT_STRING resources group sixteen length-prefixed strings per block.
    void *block = FindResourceW(UIHandle.value, (const unsigned short *)(unsigned short)((id >> 4) + 1),
                                (const unsigned short *)6);
    unsigned short *entry = (unsigned short *)LoadResource(UIHandle.value, block);
    if (entry) {
        for (int skip = id % 16; skip; --skip)
            entry += *entry + 1;
        if (*entry)
            return get_message(entry + 1);
    }
    return g_100163bc;
}
