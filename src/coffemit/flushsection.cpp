// Writes a finished section and its relocations to the object file.
// @ 0x100f6340 forced 0,2,3,4,6,7,8,9,10,11,12,14,13,5,1
// build: ltcg
#include <stdio.h>
struct IfileState {
    char field_0[0x4d];
    unsigned char flags;
};
struct tagIFILE {
    int field_0;
    unsigned size;
    tagIFILE *rest;
    int field_c;
    IfileState *state;
};
struct tagCOFF_PHYSSECT {
    char field_0[0xc];
    tagIFILE *file;
    unsigned size;
    int relocCount;
    int lineCount;
    unsigned position;
    unsigned relocPosition;
    int field_24;
    unsigned short flags;
    unsigned short field_2a;
    int relocs;
};
struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *section;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct _iobuf;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6fa8;
extern AccessControlled<long, ValidateNoWorkerWrite> g_103e6fc0;
int Opaque(int, const void *, char *);
// Stand-in: the real one does not read the size when it writes to the file, and the link leaves it out.
__declspec(noinline) void IfileCopyToBufferOrFile(int toFile, tagIFILE *file, char *buffer, unsigned) { Opaque(toFile, file, buffer); }
struct tagCOFF_PHYSSECT;
unsigned long WriteReloc(tagCOFF_PHYSSECT *section, unsigned long count, char *buffer);
static __forceinline bool Written(tagIFILE *file) { return file->state && (file->state->flags & 2); }
static __forceinline unsigned Position(FILE *file, long base) { return ftell(file) - base; }
// A second caller, so that the link does not write FlushSection's arguments into the stand-in.
void IfileCopyToBuffer(tagIFILE *file, char *buffer, unsigned length)
{
    IfileCopyToBufferOrFile(0, file, buffer, length);
}
void FlushSection(tagCOFF_VIRTSECT *virt)
{
    tagCOFF_PHYSSECT *section = virt->section;
    unsigned size = section->file->size + (section->file->rest ? section->file->rest->size : 0);
    if (!Written(section->file))
        section->position = Position(((FILE *)g_103e6fa8.value), g_103e6fc0.value);
    else
        section->position = 0;
    section->size = size;
    section->relocCount = 0;
    section->lineCount = 0;
    tagIFILE *file = section->file;
    if (file && !Written(file))
        IfileCopyToBufferOrFile(1, file, 0, 0);
    if (section->relocs) {
        section->relocPosition = Position(((FILE *)g_103e6fa8.value), g_103e6fc0.value);
        WriteReloc(section, section->relocCount, 0);
    } else {
        section->relocPosition = 0;
    }
    section->flags |= 1;
}
