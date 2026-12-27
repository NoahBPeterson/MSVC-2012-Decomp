// One-time setup of the prepass.
extern "C" {
    __declspec(dllimport) void *__stdcall PogoDbGetSimpleData();
    __declspec(dllimport) void *__stdcall PogoDbGetValueData();
}

struct tagPGDVALUEDATARECORD;
extern char *g_103fa258;
extern tagPGDVALUEDATARECORD *g_103fa25c;

void __fastcall PogoPrepAllocNodeArray();

// @ 0x10218f30 forced frame align pad
void __fastcall PogoPrepInit()
{
    g_103fa258 = (char *)PogoDbGetSimpleData();
    g_103fa25c = (tagPGDVALUEDATARECORD *)PogoDbGetValueData();
    PogoPrepAllocNodeArray();
}
