// Emits HLSL #include directives for the DPC math helpers referenced by the current module.
#include "pool.h"
#include <vector>

class Tuple;
struct tagBV;
struct tagSBVNEXTPOS {
    unsigned __int64 word;
};

struct callStubInfo {
    char pad_00[0x50];
    tagBV *mathIncludes; // 0x50
};

struct MathIncludeEntry {
    char *name;         // 0x00
    char pad_04[0x14];
};

struct DPCState {
    char pad_00[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *emittedTuples; // 0x7c
};

extern MathIncludeEntry g_102e7684[];
callStubInfo *__fastcall sub_102342d0();
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void __thiscall Append(T v);
        void __thiscall NewLine();
    };

    char pad_00[0x0c];
    Tuple *current;     // 0x0c
    char pad_10[0x04];
    DPCState *state;    // 0x14
    TextBuffer text;    // 0x18
};

class HLSLEmitter : public DPCCodeEmitter {
private:
    void GenMathIncludes();
};

// @ 0x10230d50 open 79% frame: whole body; original uses and esp,-8/sub esp,0xc and saves edi in prologue, whereas stock /O1 emits push ecx;push ecx for tagSBVNEXTPOS and shrink-wraps push edi
void HLSLEmitter::GenMathIncludes()
{
    tagSBVNEXTPOS pos;
    callStubInfo *info = sub_102342d0();
    unsigned long idx = SbvNextEx(info->mathIncludes, &pos);
    while (idx != (unsigned long)-1) {
        text.Append<char *>((char *)"#include\"");
        text.Append<char *>((char *)"__dpc_");
        text.Append<char *>(g_102e7684[(unsigned short)idx].name);
        text.Append<char *>((char *)".hlsl\"");
        state->emittedTuples->push_back(current);
        text.NewLine();
        idx = SbvNextEx(0, &pos);
    }
}
