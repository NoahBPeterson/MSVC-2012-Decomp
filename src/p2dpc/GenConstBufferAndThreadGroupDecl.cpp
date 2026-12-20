// Emits the constant buffer and thread group declarations of an HLSL compute shader.
#include <map>
#include <vector>
#include "pool.h"

class Tuple;

typedef std::map<unsigned, unsigned, std::less<unsigned>,
                 UTCPoolAllocator<8, std::pair<unsigned, unsigned> > > BufferMap;

// Out-of-line compare, as in the original (not inlined).
template <>
bool BufferMap::const_iterator::operator!=(const BufferMap::const_iterator &) const;

struct EmitterOwner {
    char pad_00[0x10];
    unsigned field_10;                // 0x10
    unsigned field_14;                // 0x14
    unsigned field_18;                // 0x18
    char pad_1c[0x60];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *emitted; // 0x7c
    BufferMap *buffers;               // 0x80
};

extern char g_1001d61c[];
extern char g_1003dfd4[];
extern char g_1003da08[];
extern char g_10022018[];
extern char g_1003dacc[];
extern char g_1002d548[];
extern char g_1003dff4[];

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void Append(T v);
        void Format(const char *fmt, ...);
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
    void GenConstBufferAndThreadGroupDecl();
};

// @ 0x1022f010 open 75% frame: original has the link-decided and esp,-8 frame, keeps this in a stack slot, and leaves the loop unrotated (test at top, jmp back); this build rotates it and keeps this in ebx.
void HLSLEmitter::GenConstBufferAndThreadGroupDecl()
{
    int i = 0;
    BufferMap::const_iterator it = owner->buffers->begin();
    for (;;) {
        BufferMap::const_iterator end = owner->buffers->end();
        if (!(it != end))
            break;
        unsigned key = it->first;
        unsigned value = it->second;
        text.Format(g_1003dfd4, g_1001d61c, key, i);
        text.Append<char *>(g_1003da08);
        GenDefaultPrimType();
        text.Format(g_1003dacc, g_10022018, key, value);
        text.Append<char *>(g_1002d548);
        owner->emitted->push_back(current);
        text.NewLine();
        ++it;
        i++;
    }
    text.Format(g_1003dff4, owner->field_10, owner->field_14, owner->field_18);
    owner->emitted->push_back(current);
    text.NewLine();
}
