#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYMBOL;
struct EmitNode;
struct tagMOD {
    tagMOD *next;
    void *context;
    char field_8[0x10];
    EmitNode *emitHead, *emitTail;
    char field_20[0x374];
    unsigned flags_394, flags_398;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> CilToObjPass;
enum tagMEMPOOL { EmitPool = 40 };
void freemem(tagMEMPOOL);
char *add_default_libs();
void add_comment(int, char *);

// @ 0x100f4430 exact
void EmitResetEmitLists()
{
    for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
        tlsContext.moduleName = mod->context;
        mod->emitHead = 0;
        mod->emitTail = 0;
    }
    freemem(EmitPool);
}

// @ 0x101879e0 forced 0,1,2,3,5,4; shrinkwrap off
void obj_add_comments()
{
    if ((tlsContext.module->flags_394 & 0x40000) && !CilToObjPass.value)
        add_default_libs();
    if (tlsContext.module->flags_398 & 0x1c00)
        add_comment(10, "/INCREMENTAL:NO");
}

namespace DebugInfoClasses {
// Length and inline storage of the two growable buffers in dbg/subsections.cpp.
template<unsigned Capacity> struct SectionBuffer {
    void *data;
    unsigned length, size;
    bool ownsBuffer;
    unsigned char field_d[3];
    unsigned char storage[Capacity];
};
class V7DebugSSectionWriter {
    tagSYMBOL *section;
    SectionBuffer<4096> bytes;
    unsigned count;
    SectionBuffer<1024> relocations;
    unsigned relocationCount;
    unsigned lastSubsection;
public:
    void Reset(tagSYMBOL *);
};

// @ 0x101b24a0 exact
void V7DebugSSectionWriter::Reset(tagSYMBOL *sym)
{
    bytes.length = 0;
    count = 0;
    _ReadWriteBarrier(); // Keep the subsection reset after the first buffer's stores.
    lastSubsection = ~0u;
    relocations.length = 0;
    relocationCount = 0;
    section = sym;
}
}
