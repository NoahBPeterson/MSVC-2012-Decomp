#include "buffer.h"

struct tagSYMBOL {
    char field_0[0x18];
    unsigned long offset;
};
struct DATABUF {
    char field_0[8];
    unsigned size;
};
DATABUF *CoffGetDataBuffer(tagSYMBOL *, int);
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<void (*)(tagSYMBOL *), ValidateNoWorkerWrite> obj_setcurrent;
extern AccessControlled<void (*)(const char *, unsigned), ValidateNoWorkerWrite> obj_mbyte;
extern const unsigned char g_100165a0[4];       // zero padding
namespace DebugInfoClasses { class V7DebugSSectionWriter; }
struct tagFUNC {
    char field_0[0x104];
    DebugInfoClasses::V7DebugSSectionWriter *first, *last;
};

namespace DebugInfoClasses {
template<int N>
class SymbolBuffer : public CPPCollectionClasses::Array<unsigned char, N, PoolAlloc0> {
public:
    __forceinline void AppendWord(unsigned short word)
    {
        const unsigned char *bytes = (const unsigned char *)&word;
        this->Append(bytes[0]);
        this->Append(bytes[1]);
    }
    void AppendDWord(unsigned long);
    unsigned &Count() { return this->count; }
};

// @ 0x10119cf0 exact
void SymbolBuffer<1024>::AppendDWord(unsigned long value)
{
    const unsigned short *words = (const unsigned short *)&value;
    AppendWord(words[0]);
    AppendWord(words[1]);
}

class V7DebugSSectionWriter {
    tagSYMBOL *section;
    SymbolBuffer<4096> bytes;
    SymbolBuffer<1024> relocations;
    unsigned lastSubsection;
    V7DebugSSectionWriter *next;
    void PadLastSubsection();
public:
    void WriteSubsection(int, const void *, unsigned);
    unsigned AppendWriterToDebugList(tagFUNC *);
};

// @ 0x1018c2d0 forced frame align pad
void V7DebugSSectionWriter::WriteSubsection(int kind, const void *data, unsigned size)
{
    if (!size)
        return;
    PadLastSubsection();
    obj_setcurrent.value(section);
    bytes.AppendDWord(kind);
    bytes.AppendDWord(size);
    obj_mbyte.value((const char *)bytes.data, bytes.Count());
    section->offset += bytes.Count();
    obj_mbyte.value((const char *)data, size);
    section->offset += size;
    unsigned padding = -size & 3;
    obj_mbyte.value((const char *)g_100165a0, padding);
    section->offset += padding;
}

// @ 0x10119850 forced 0,2,4,5,6,3,1; frame align pad
unsigned V7DebugSSectionWriter::AppendWriterToDebugList(tagFUNC *func)
{
    tagSYMBOL *sym = section;
    if (!sym)
        return 0;
    if (func->last)
        func->last->next = this;
    else
        func->first = this;
    func->last = this;
    SymbolBuffer<4096> &buffer = bytes;
    unsigned padding = -buffer.Count() & 3;
    static_cast<CPPCollectionClasses::GrowableBuffer<PoolAlloc0> &>(buffer).Append(g_100165a0, padding, 0);
    buffer.Count() += padding;
    DATABUF *buf = CoffGetDataBuffer(sym, 0);
    unsigned offset = buf->size;
    buf->size += bytes.Count();
    return offset;
}
}
