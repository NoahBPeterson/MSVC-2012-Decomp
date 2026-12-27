// build: /Ob1
// A section's in-memory file is backed by a ring of buffers.
#define GLOBAL_WRAPPERS         // in place of access.h: this file has the constructor as a function
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    AccessControlled() : value(0) {}
};
#include "coffemit.h"
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" __declspec(dllimport) void __cdecl free(void *);

struct FileBuffer {
    FileBuffer *next;
    unsigned long used;
    int field_8;
    char *data;
};

struct tagIFILE {
    FileBuffer *first;
    unsigned long size;
    FileBuffer *current;
};

void IfilePutNbytes(const char *, unsigned, int);

// @ 0x100ec980 exact
template AccessControlled<char, ValidateNoWorkerWrite>::AccessControlled();

extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e6fe8;
void CoffSpillIfilesToTmpFiles();

// @ 0x1011cb60 forced 0,2,1; speed on
void IFileUpdateCurUsed(tagIFILE *file, unsigned bytes)
{
    file->size += bytes;
    g_103e6fe8.value += bytes;
    if (!Ltcg.value)
        return;
    if (g_103e6fe8.value > 150000000)
        CoffSpillIfilesToTmpFiles();
}

// @ 0x10119820 forced 0,1,5,2,3,4
void CoffSmallMemcpy(char *dest, const char *src, unsigned bytes)
{
    if (bytes > 8)
        memcpy(dest, src, bytes);
    else
        while (bytes--)
            *dest++ = *src++;
}

// @ 0x10100a80 exact
void CoffWriteMbyte(const char *data, unsigned length)
{
    IfilePutNbytes(data, length, 0);
}

// @ 0x1011cb90 forced 0,2,3,1
unsigned long IfileSize(tagIFILE *file)
{
    return file->size + (file->current ? file->current->used : 0);
}

// @ 0x100f65b0 exact
void IfileDeleteBuffers(tagIFILE *file)
{
    FileBuffer *buffer = file->first;
    if (buffer) {
        FileBuffer *start = buffer;
        do {
            buffer = buffer->next;
            free(buffer->data);
        } while (buffer != start);
    }
}

// @ 0x100f6590 exact
void CoffDeleteSection(tagCOFF_VIRTSECT *section)
{
    if (section->physical && section->physical->file)
        IfileDeleteBuffers(section->physical->file);
}
