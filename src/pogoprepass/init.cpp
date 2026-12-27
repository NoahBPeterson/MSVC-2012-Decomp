// One-time setup of the prepass.
#include "pgdstreams.h"

extern "C" {
    __declspec(dllimport) void *__stdcall PogoDbGetSimpleData();
    __declspec(dllimport) void *__stdcall PogoDbGetValueData();
}

struct tagPGDVALUEDATARECORD;

void __fastcall PogoPrepAllocNodeArray();

// @ 0x10218f30 forced frame align pad
void __fastcall PogoPrepInit()
{
    g_103fa258.counts = (char *)PogoDbGetSimpleData();
    g_103fa258.values = (tagPGDVALUEDATARECORD *)PogoDbGetValueData();
    PogoPrepAllocNodeArray();
}
