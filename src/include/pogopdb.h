// Types and state shared by the pogopdb functions. Offsets are read off the code of 17.00.61030.
#include "context.h"
#include "access.h"
#pragma once

struct PogoDbState;
struct InlineData;
extern "C" __declspec(dllimport) void * __stdcall PogoDbReadDataSetEx(void *ds, void *db);
extern AccessControlled<int *, ValidateNoWorkerWrite> g_103fa254;

struct tagPGDSIMPLEPROBERECORD;
struct tagPGDSIMPLECOUNTRECORD;
extern "C" __declspec(dllimport) tagPGDSIMPLEPROBERECORD * __stdcall PogoDbReadSimpleProbeEx(tagPGDSIMPLEPROBERECORD *probe, tagPGDSIMPLECOUNTRECORD **count, void *db, void *value);

struct tagPGDVALUEPROBERECORD;
union tagPGDVALUECOUNTRECORD;
extern "C" __declspec(dllimport) tagPGDVALUEPROBERECORD * __stdcall PogoDbReadValueProbeEx(tagPGDVALUEPROBERECORD *probe, tagPGDVALUECOUNTRECORD **count, void *db, void *value);

// The per-thread Pogo database state.
struct PogoDbState {
    char field_0[0x14];
    unsigned short flags;           // +0x14
    char field_16[0x12];
    void *field_28;                 // +0x28
};

// The Pogo database header.
struct ProfileSummary {
    char field_0[0x10];
    unsigned int flags;             // +0x10
};
extern AccessControlled<ProfileSummary *, ValidateNoWorkerWrite> g_103fa244;

struct InlineData {
    unsigned int flags;
    void *field_4;                  // +4
};

// A symbol table entry.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char field_34;
    char field_35[6];
    unsigned int field_3b;
};
#pragma pack(pop)

extern AccessControlled<unsigned *, ValidateNoWorkerWrite> g_103fa24c;
tagSYMBOL * __fastcall PogoCgMapPogoSymIdToSsr(unsigned long id);

// A global that only validated code may write.
class ValidateNoWorkerWrite {};
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoPGDName;

extern "C" __declspec(dllimport) int __stdcall PogoDbGetLastError();
extern "C" __declspec(dllimport) const char * __stdcall PogoDbGetErrorText(int err);
void __declspec(noreturn) __cdecl fatal(int code, ...);
