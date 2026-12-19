// Emits an assignment fetching a compute thread or group ID component.
#include "pool.h"
#include <vector>

struct SrcPair {
    int pad_00;
    void *second; // 0x04
};

class Tuple {
public:
    char pad_00[0x30];
    SrcPair *srcs; // 0x30
};

struct DPCState {
    char pad_00[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *emittedTuples; // 0x7c
};

extern char g_1003dad8[];
int __fastcall sub_10234380(Tuple *t, void *src, Tuple **outDef);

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

protected:
    void GenLvalue(Tuple *t);
    void GenGetPhysicalId(Tuple *t);
};

// @ 0x102302e0 open 87% frame: whole body; every instruction matches except a dead extra push ecx and leave epilogue in the original
void DPCCodeEmitter::GenGetPhysicalId(Tuple *t)
{
    void *first = t->srcs;
    void *second = t->srcs->second;
    int idKind = sub_10234380(t, first, 0);
    int comp = sub_10234380(t, second, 0);
    GenLvalue(t);
    text.Append<char *>((char *)"=");
    switch (idKind) {
    case 0:
        text.Append<char *>((char *)"Gid");
        break;
    case 1:
        text.Append<char *>((char *)"GTid");
        break;
    default:
        text.Append<char *>((char *)"DTid");
        break;
    }
    text.Append<char *>((char *)".");
    text.Append<char>(g_1003dad8[comp]);
    text.Append<char *>((char *)";");
    state->emittedTuples->push_back(current);
    text.NewLine();
}
