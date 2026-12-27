// @ 0x100f63f0 forced 0,4,5,6,8,9,11,12,15,16,18,14,7,10/1,2,3,13,17; reg _buf$1 ebx; prio _buf$1 first
// Copies an Ifile's buffers to a caller buffer or to the COFF file; spills a current
// buffer through p2malloc/the temporary file first.
#include <stdio.h>

extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" __declspec(dllimport) unsigned __cdecl fread(void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) unsigned __cdecl fwrite(const void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) int __cdecl fseek(FILE *, long, int);
extern "C" __declspec(dllimport) void __cdecl free(void *);

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct _iobuf;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6fa8;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6ff8;
extern AccessControlled<void (__fastcall *)(int, const unsigned short *, int), ValidateNoWorkerWrite> g_103e6fb8;
void *__fastcall p2malloc(unsigned);

struct FileBuffer {
    FileBuffer *next;                              // 0x00
    unsigned long used;                            // 0x04
    int field_8;                                   // 0x08
    char *data;                                    // 0x0c
    int field_10;                                  // 0x10
    unsigned char : 6;                             // 0x14
    unsigned char spilled : 1;                     // the data is in the temporary file
    unsigned char : 1;
};

// The part of an Ifile that was written to the temporary file.
struct SpilledPart {
    long position;                                 // 0x00
    unsigned long size;                            // 0x04
};

struct tagIFILE {
    FileBuffer *last;                              // 0x00, a ring
    unsigned long size;                            // 0x04
    SpilledPart *spilled;                          // 0x08
};

void __fastcall IfileCopyToBufferOrFile(int toFile, tagIFILE *file, char *buf, unsigned)
{
    char *read = 0;
    if (file->spilled) {
        unsigned size = file->spilled->size;
        read = (char *)p2malloc(size);
        if (!((FILE *)g_103e6ff8.value))
            g_103e6fb8.value(14, (const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xe18);
        fseek(((FILE *)g_103e6ff8.value), file->spilled->position, 0);
        fread(read, size, 1, ((FILE *)g_103e6ff8.value));
    }
    FileBuffer *b = file->last;
    unsigned offset = 0;
    if (b) {
        FileBuffer *last = b;
        do {
            b = b->next;
            unsigned start = offset;
            offset += b->spilled ? b->used : 0;
            char *data = b->data;
            if (b->spilled)
                data = read + start;
            if (toFile) {
                if (fwrite(data, b->used, 1, ((FILE *)g_103e6fa8.value)) != 1)
                    g_103e6fb8.value(14, (const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xe2c);
            } else {
                memcpy(buf, data, b->used);
                buf += b->used;
            }
        } while (b != last);
    }
    if (read)
        free(read);
}
