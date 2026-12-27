// build: /Zc:wchar_t-
// Laying out one section's data buffers before it is written (coffemit.obj).
#include "coffemit.h"
#include "context.h"
typedef struct _iobuf FILE;
extern "C" __declspec(dllimport) int __cdecl fseek(FILE *, long, int);
extern "C" __declspec(dllimport) unsigned __cdecl fread(void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) void __cdecl free(void *);
extern "C" void *__cdecl memset(void *, int, unsigned);

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    unsigned long offset;       // 0x18: for a segment, its size
    char field_1c[8];
    unsigned long index;        // 0x24: in the symbol table of the object file
    char field_28[0x25];
    unsigned char : 1;          // 0x4d
    unsigned char deferred : 1;
    unsigned char : 1;
    unsigned char hasBuffers : 1;
    unsigned char : 4;
};
#pragma pack(pop)

#pragma pack(push, 2)
struct _IMAGE_RELOCATION {
    unsigned long address;
    unsigned long symbolIndex;
    unsigned short type;
};
#pragma pack(pop)
struct tagCOFF_RELOC {
    unsigned used;              // 0x00
    unsigned capacity;          // 0x04
    tagCOFF_RELOC *next;        // 0x08: a ring
    _IMAGE_RELOCATION entries[1]; // 0x0c
};

struct SymNode {
    SymNode *next;
    tagSYMBOL *symbol;
};

struct DATABUF {
    DATABUF *next;              // 0x00: a ring; the file points to the last one
    unsigned size;              // 0x04
    int field_8;
    unsigned char *data;        // 0x0c
    tagCOFF_RELOC *relocations; // 0x10: the last block
    unsigned char hasSymbols : 1; // 0x14
    unsigned char alignCode : 1;
    unsigned char alignFlag2 : 1;
    unsigned char zeroFill : 1;
    unsigned char : 1;
    unsigned char needsChecksum : 1;
    unsigned char spilled : 1;  // its bytes are in the temporary file
    unsigned char : 1;
    char field_15[7];
    tagSYMBOL *symbol;          // 0x1c
    SymNode *symbols;           // 0x20
};

struct SpillRecord {
    long position;              // 0x00: in the temporary file
    unsigned size;              // 0x04
};
struct tagIFILE {
    DATABUF *tail;              // 0x00
    unsigned size;              // 0x04
    SpillRecord *spill;         // 0x08
    tagIFILE *next;             // 0x0c
    tagSYMBOL *section;         // 0x10
};

struct SymbolRecord {
    char name[8];
    unsigned long value;        // 0x08
};
struct tagCOFF_SYM {
    int kind;
    int section;
    tagSYMBOL *symbol;
    SymbolRecord *record;       // 0x0c
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e6fe8;     // bytes in all files
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6ff8;        // the temporary file
extern AccessControlled<void (__fastcall *)(int, const unsigned short *, int), ValidateNoWorkerWrite> g_103e6fb8;

void *p2malloc(unsigned);
void CoffUpdateChecksum(const unsigned char *, unsigned);
void CoffSpillIfilesToTmpFiles();
DATABUF *IfileAllocFixedBuf(unsigned long, int);
long MdmAlignFuncStartForHotPatch(long, tagSYMBOL *, int, int);

// @ 0x100f6680 forced 0,1,2,3,4,5,6,10,11,12,14,15,16,17,23,24,26,27,28,29,30,31,32,33,34,38,35,37,39,40,41,42,44,47,48,45,46,18,20,21,22,36,13,19,25/7,8,9,43; frame align on; conv ?MdmAlignFuncStartForHotPatch@@YIJJPAUtagSYMBOL@@HH@Z align; reg t575 cl; reg block edx; reg t580 edx; reg grown ebx; reg symbol ecx; reg prev#1 eax; corder prev < position < grown; order 16 3 < 2
void CoffProcessSection(tagCOFF_PHYSSECT *phys)
{
    tagIFILE *file = phys->file;
    if (!file)
        return;
    tagSYMBOL *section = file->section;
    if (section && section->deferred)
        return;
    DATABUF *prev = file->tail;
    if (!prev || !section || !section->hasBuffers)
        return;
    unsigned long offset = 0;
    unsigned char *contents = 0;
    if (file->spill) {
        unsigned size = file->spill->size;
        contents = (unsigned char *)p2malloc(size);
        if (!((FILE *)g_103e6ff8.value))
            g_103e6fb8.value(0xe, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x1082);
        fseek(((FILE *)g_103e6ff8.value), file->spill->position, 0);
        fread(contents, size, 1, ((FILE *)g_103e6ff8.value));
    }
    DATABUF *cur = file->tail;
    unsigned grown = 0;
    unsigned position = 0;
    if (cur) {
        DATABUF *last = cur;
        do {
            cur = cur->next;
            unsigned start = position;
            position += cur->spilled ? cur->size : 0;
            if (cur->hasSymbols) {
                if (cur->alignCode) {
                    long old = offset;
                    offset = MdmAlignFuncStartForHotPatch(old, section, cur->alignFlag2, cur->zeroFill);
                    int pad = offset - old;
                    if (pad > 0) {
                        DATABUF *fill = IfileAllocFixedBuf(pad, 0);
                        fill->size = pad;
                        if (cur->zeroFill)
                            memset(fill->data, 0, pad);
                        else
                            memset(fill->data, 0xcc, pad);
                        grown += pad;
                        fill->next = cur;
                        prev->next = fill;
                        if (cur->needsChecksum) {
                            int saved = tlsContext.makesChecksums;
                            tlsContext.makesChecksums = 1;
                            CoffUpdateChecksum(fill->data, pad);
                            tlsContext.makesChecksums = saved;
                        }
                    }
                    cur->alignCode = 0;
                }
                const unsigned char *data = cur->data;
                if (cur->spilled)
                    data = contents + start;
                if (cur->needsChecksum) {
                    int saved = tlsContext.makesChecksums;
                    tlsContext.makesChecksums = 1;
                    CoffUpdateChecksum(data, cur->size);
                    tlsContext.makesChecksums = saved;
                    cur->needsChecksum = 0;
                }
                tagCOFF_RELOC *relocations = cur->relocations;
                if (relocations) {
                    tagCOFF_RELOC *block = relocations;
                    do {
                        block = block->next;
                        unsigned count = block->used;
                        phys->relocations += count;
                        _IMAGE_RELOCATION *entry = &block->entries[count];
                        do {
                            --entry;
                            entry->address += offset;
                        } while (--count);
                    } while (block != relocations);
                }
                for (SymNode *node = cur->symbols; node; node = node->next) {
                    tagSYMBOL *symbol = node->symbol;
                    symbol->offset += offset;
                    if (symbol->index)
                        g_103e6fe4.value->Find(symbol->index)->record->value += offset;
                }
                cur->symbols = 0;
            }
            prev = cur;
            offset += cur->size;
        } while (cur != last);
    }
    if (contents)
        free(contents);
    file->size += grown;
    g_103e6fe8.value += grown;
    if (Ltcg.value) {
        if (g_103e6fe8.value > 0x8f0d180)
            CoffSpillIfilesToTmpFiles();
    }
    section->offset += grown;
}
