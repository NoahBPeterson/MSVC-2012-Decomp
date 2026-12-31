// Emits an HLSL dword offset expression for a memory resource access.
#include "tuple.h"
class Tuple;

extern TupleType g_103fa598;

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void __thiscall Append(T v);
        void __cdecl Format(const char *fmt, ...);
    };

    char pad_00[0x18];
    TextBuffer text;    // 0x18
    char pad_19[0xcf];
    int isDwordIndexed; // 0xe8

protected:
    void GenReinterpreter(TupleType type);
    void GenVarUse(Tuple *t, int a, int b, int c);
    void GenDwordOffset(Tuple *t, unsigned int off);
};

// @ 0x1022fa50 forced frame align pad
void DPCCodeEmitter::GenDwordOffset(Tuple *t, unsigned int off)
{
    if (off)
        text.Append<char *>((char *)"(");
    if (!isDwordIndexed)
        text.Append<char *>((char *)"(");
    GenReinterpreter(g_103fa598);
    text.Append<char *>((char *)"(");
    GenVarUse(t, 1, 0, 0);
    text.Append<char *>((char *)")");
    if (!isDwordIndexed)
        text.Append<char *>((char *)">>2)");
    if (off)
        text.Format(" + %d)", off);
}
