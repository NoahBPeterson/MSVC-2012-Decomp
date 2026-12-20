// Emits one interface method declaration for an interlocked operation.
#include "pool.h"
#include <vector>

class Tuple;
struct tagMathEntry {
    char *name;       // 0x00
    char pad_04[0x14];
};
struct EmitterOwner {
    char pad_00[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *emitted; // 0x7c
};

extern tagMathEntry g_102e7684[];
extern char g_1003e010[];
extern char g_1003e018[];
extern char g_1002bb2c[];
extern char g_1003e01c[];
extern char g_1003e024[];
extern char g_1003e030[];
extern char g_1003e038[];
extern char g_1003e044[];

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void Append(T v);
        void NewLine();
    };

    char pad_00[0x0c];
    Tuple *current;                  // 0x0c
    char pad_10[0x04];
    EmitterOwner *owner;             // 0x14
    TextBuffer text;                 // 0x18
protected:
    void GenDefaultPrimType();
};

class HLSLEmitter : public DPCCodeEmitter {
private:
    void GenInterlockedMethodForInterface(unsigned short id);
};

// @ 0x102305f0 exact
void HLSLEmitter::GenInterlockedMethodForInterface(unsigned short id)
{
    text.Append<char *>(g_1003e010);
    text.Append<char *>(g_102e7684[id].name);
    text.Append<char *>(g_1003e018);
    text.Append<char *>(g_1002bb2c);
    GenDefaultPrimType();
    text.Append<char *>(g_1003e01c);
    if (id == 0x96f) {
        GenDefaultPrimType();
        text.Append<char *>(g_1003e024);
    }
    if (id == 0xb7e || id == 0xb80)
        text.Append<char *>(g_1003e030);
    else
        GenDefaultPrimType();
    text.Append<char *>(g_1003e038);
    if (id == 0xb7e || id == 0xb80)
        text.Append<char *>(g_1003e030);
    else
        GenDefaultPrimType();
    text.Append<char *>(g_1003e044);
    owner->emitted->push_back(current);
    text.NewLine();
}
