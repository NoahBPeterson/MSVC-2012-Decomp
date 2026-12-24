// build: /GS
// The descriptors the front end passes as five constants, and the code buffer of a shader.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <string.h>

struct tagBV { void *head; signed char pool; };
enum tagMEMPOOL { Permanent };
struct ShaderState {
    char field_0[0x10];
    unsigned threads[3];                 // 0x10
    unsigned field_1c, field_20;
    char field_24[0x18];
    unsigned lastTag;                    // 0x3c
    unsigned writableCount;              // 0x40
    int field_44, field_48, field_4c;
    tagBV *intrinsicsUsed;               // 0x50
};
struct ptrInfo {
    int field_0, mode, field_8, unused, writable;
    unsigned size[3];
    unsigned sym;                        // 0x20, a tagSYM *; a pointer member here would change the frame
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>,
                 UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > TagMap;

ShaderState *sub_102342d0();
unsigned sub_10234380(Tuple *t, Tuple *src, Tuple **def);
tagSYM *sub_10234300(unsigned tag, TagMap *map);
tagSYM *sub_10230390();
tagBV *BvAllocPbv(tagMEMPOOL);
__declspec(noreturn) void assert(const unsigned short *file, int line);
#define FILE_NAME ((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp")

// @ 0x10236360 forced 0,1,2,3,4,5,6,9,11,13,15,12,8,10,7,14; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void sub_10236360(Tuple *t)
{
    unsigned args[5];
    ShaderState *state = sub_102342d0();
    unsigned n = 0;
    for (Tuple *src = t->src; src; src = src->next) {
        Tuple *def = 0;
        args[n++] = sub_10234380(t, src, &def);
        if (def)
            Tuple::Remove(def, 0);
    }
    if (n != 5)
        assert(FILE_NAME, 0x392);
    Tuple::Remove(t, 0);
    state->threads[0] = args[0];
    if (state->threads[0] < 1)
        assert(FILE_NAME, 0x397);
    state->threads[1] = args[1];
    if (state->threads[1] < 1)
        assert(FILE_NAME, 0x399);
    state->threads[2] = args[2];
    if (state->threads[2] < 1)
        assert(FILE_NAME, 0x39b);
    state->field_1c = args[3];
    state->field_20 = args[4];
    state->lastTag = 0;
    state->field_48 = 0;
    tagBV *used = BvAllocPbv(Permanent);
    used->pool = 0;
    state->intrinsicsUsed = used;
}

// The symbol that stands for a buffer: a new one when `define` is set, else the one made for that tag.
// @ 0x10236440 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; reg src edi; reg n ebx
tagSYM *sub_10236440(Tuple *t, int define, TagMap *map)
{
    unsigned args[5];
    ShaderState *state = sub_102342d0();
    unsigned n = 0;
    for (Tuple *src = t->src; src; ) {
        Tuple *next = src->next;
        Tuple *def = 0;
        args[n++] = sub_10234380(t, src, &def);
        if (def) {
            Tuple::Remove(def, 0);
            Tuple::ReplaceSrc(t, src, Tuple::MakeIntConst(src->type, args[n - 1]));
        }
        src = next;
    }
    if (n != 5)
        assert(FILE_NAME, 0x443);
    if (define) {
        ptrInfo info;
        info.field_0 = 0;
        info.writable = 0;
        if (args[0] == 0) {
            ++state->writableCount;
            info.mode = 0;
            info.writable = 1;
        } else
            info.mode = 1;
        info.unused = 0;
        info.size[0] = args[1];
        info.size[1] = args[2];
        info.size[2] = args[3];
        unsigned tag = args[4];
        if (tag > state->lastTag)
            state->lastTag = tag;
        tagSYM *sym = sub_10230390();
        info.sym = (unsigned)sym;
        ptrInfo *source = &info;     // the address makes it a /GS buffer, next to the pair
        map->insert(std::pair<unsigned, ptrInfo>(tag, *source));
        return sym;
    }
    return sub_10234300(args[4], map);
}

struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *section;                  // 0xc
    char field_10[8];
    long offset;                         // 0x18
};
struct DATABUF {
    int field_0;
    long used;                           // 0x4
    long size;                           // 0x8
    void Write(const char *data, unsigned size);
};
class ValidateNoWorkerWrite;
template<class T, class Validate> class AccessControlled {
public:
    T value;
};
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};
int to_be_emitted(tagSYMBOL *);
void coff_symbol(tagSYMBOL *);
DATABUF *CoffGetDataBuffer(tagSYMBOL *, int);
long MdmAlignFuncStartForHotPatch(long, tagSYMBOL *, int, int);

// Offsets are relative to the section while symbols are not placed yet, else they include its start.
static __forceinline long SectionStart(tagSYMBOL *section)
{
    return SymbolEmission::DeferSymbolEmission.value ? 0 : section->offset;
}
static __forceinline long FromSection(tagSYMBOL *section, long offset)
{
    return SymbolEmission::DeferSymbolEmission.value ? offset : section->offset + offset;
}

// Places a function of `size` bytes in its section and pads the buffer up to its start.
// @ 0x10236f60 forced reg start ebx; reg t188 eax; reg code esi
DATABUF *sub_10236f60(tagSYMBOL *sym, int size)
{
    to_be_emitted(sym);
    tagSYMBOL *section = sym->section;
    DATABUF *total = CoffGetDataBuffer(section, 0);
    long offset = SectionStart(section);
    if (!SymbolEmission::DeferSymbolEmission.value) {
        offset = MdmAlignFuncStartForHotPatch(offset, section, 1, 0);
        sym->offset = offset;
        coff_symbol(sym);
    }
    offset += size;
    if (!SymbolEmission::DeferSymbolEmission.value)
        offset -= section->offset;
    total->size = offset;
    long start = sym->offset;
    DATABUF *code = CoffGetDataBuffer(section, 1);
    if (start != FromSection(section, code->used)) {
        char padding[0x40];
        start -= FromSection(section, code->used);
        memset(padding, 0, start);
        code->Write(padding, start);
    }
    return code;
}
