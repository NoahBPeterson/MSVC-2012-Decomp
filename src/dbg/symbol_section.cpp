// build: ltcg /Ob1 /EHs-c-
#include "buffer.h"
struct tagFUNC;
struct tagSYMBOL;
struct tagMOD {
    char field_0[0x2e8];
    tagSYMBOL *debugSection;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    tagSYMBOL *segment;
    char field_10[0x10];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[0x16];
    unsigned char storage;
    char field_4c[0x12];
    tagSYMBOL *associated;
    unsigned char selection;
    tagSYMBOL *debugSection;
};
#pragma pack(pop)
struct DebugState {
    char field_0[0x6e4];
    int active;
};
struct ThreadState {
    char field_0[8];
    DebugState state;
    char field_6f0[0xdccc - 0x6f0];
    tagFUNC *func;
};
__declspec(thread) ThreadState tls_0;
tagSYMBOL *new_assocseg(tagSYMBOL *, tagSYMBOL *, int);
template<int Pool, class T, class Arg> T *Allocate(Arg);
namespace DebugInfoClasses {
using CPPCollectionClasses::Buffer;
template<int N> class SymbolBuffer : public Buffer<N, PoolAlloc0> {
public:
    unsigned count;
};
class DebugSSectionWriter {
protected:
    tagSYMBOL *section;
    SymbolBuffer<4096> bytes;
    Buffer<1024, PoolAlloc0> relocations;
    unsigned relocationCount;
public:
    unsigned long EmitSection();
};
class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned lastSubsection;
    void PadLastSubsection();
public:
    void db_signature();
    unsigned AppendWriterToDebugList(tagFUNC *);
    __forceinline ~V7DebugSSectionWriter()
    {
        if (relocations.ownsBuffer && relocations.data)
            ((PooledMemoryAllocatorFreelist *)relocations.data)[-1].used = 0;
        if (bytes.ownsBuffer && bytes.data)
            ((PooledMemoryAllocatorFreelist *)bytes.data)[-1].used = 0;
    }
    static void operator delete(void *) {}
    __forceinline void Finish() {
        PadLastSubsection();
        EmitSection();
        delete this;
    }
};
}

// @ 0x100ffae0 open 92% schedule: frame align pad, shrinkwrap off, reg t249 eax and layout 0,1,2,3,4,5,7,9,15,8,10,11,12,14,6,13 leave the store of arg before lea ecx at +59 instead of after.
extern "C" tagSYMBOL *DbgGetDebugSSectionForSymbol(tagSYMBOL *sym, int)
{
    typedef DebugInfoClasses::V7DebugSSectionWriter Writer;
    tagSYMBOL *segment = sym->kind == 9 ? sym : sym->segment;
    if ((!(sym->flags & 0x20) && (!segment || segment->storage != 7)) ||
        (sym->flags & 0x20000000))
        return sym->module->debugSection;
    if (segment->selection == 5)
        segment = segment->associated;
    if (segment->debugSection)
        return segment->debugSection;
    tagSYMBOL *section = new_assocseg(segment, sym->module->debugSection, 5);
    tagSYMBOL *arg = section;
    segment->debugSection = section;
    Writer *writer = Allocate<0, Writer, tagSYMBOL *&>(arg);
    __assume(writer != 0);
    writer->db_signature();
    DebugState *state = &tls_0.state;
    if (state && state->active)
        writer->AppendWriterToDebugList(tls_0.func);
    else
        writer->Finish();
    return section;
}
