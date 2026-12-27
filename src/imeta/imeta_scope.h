// Shared declarations for the imeta.obj functions.
#pragma once

struct tagCILMETASCOPE;
struct tagCORSIG;
struct _GUID;
enum CorElementType;

typedef void (__stdcall *ReleaseFn)(void *);

// A COM-style interface used by the metadata scopes. The first two slots are
// unknown; the third is Release.
struct IMetaUnknown {
    virtual void __stdcall slot0() = 0;
    virtual void __stdcall slot1() = 0;
    virtual void __stdcall Release() = 0;
};

// The scope keeps several interface pointers at fixed offsets.
struct tagCILMETASCOPE {
    void *field_0, *field_4, *field_8, *field_c, *field_10, *field_14;
    IMetaUnknown *field_18, *field_1c, *field_20, *field_24, *field_28;
    unsigned char field_2c[0x100];
};

extern "C" {
char *getmem(unsigned pool, unsigned size);              // memallo.obj
void __fastcall assert(const wchar_t *file, int line);   // 0x101c01d0
void __fastcall fatal(int code);
void __declspec(dllimport) __stdcall CoUninitialize(void);
void __declspec(dllimport) __stdcall CoCreateInstance(
    const _GUID &clsid, void *outer, unsigned context,
    const _GUID &iid, void **out);
}

