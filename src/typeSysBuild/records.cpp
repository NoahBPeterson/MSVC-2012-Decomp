// Reading CodeView records and their variable-length fields.
#include "type_builder.h"
#include "pool.h"

extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)

struct lfEasy;
struct lfVftable;
unsigned short *MscUtf8Decode(unsigned char *, int);
__declspec(noreturn) void io_fatal(int, unsigned short *, unsigned short *);

namespace TypeSystem {

// @ 0x1019da00 forced 0,1,2,4,3
unsigned short *TRReader::ReadString()
{
    unsigned bytes = strlen(cursor);
    unsigned length = bytes + 1;
    unsigned short *text = MscUtf8Decode((unsigned char *)cursor, bytes);
    unsigned remaining = end - cursor;
    if (remaining < length)
        length = remaining;
    cursor += length;
    return text;
}

// @ 0x10130660 exact
int TRReader::IsAtEndOfFile()
{
    return cursor >= end;
}

// @ 0x10131fb0 exact
void TRReader::SkipString()
{
    cursor += strlen(cursor) + 1;
}

// A virtual base leaf ends in two encoded numeric offsets.
// @ 0x101acbd0 exact
void SkipVirtualBaseClassLeaf(TRReader *reader)
{
    reader->cursor += 12;
    reader->ReadUnsigned();
    reader->ReadUnsigned();
}

// @ 0x10190c50 exact
const char *Builder::GetString(const char *&cursor)
{
    const char *start = cursor;
    if (*start) {
        const char *end = start;
        do {
            ++end;
        } while (*end);
        cursor = end;
    }
    ++cursor;
    return start;
}

struct Tpi {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual int Close();
    virtual void slot9(); virtual void slot10(); virtual void slot11(); virtual void slot12();
    virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual int QueryRecord(unsigned, const unsigned short **);
};

struct Pdb {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10();
    virtual int Close();
};

class PdbTRP {
    char field_4[0x10];
    Pdb *pdb;
    Tpi *types;
public:
    void Delete();
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size);
    virtual const lfVftable *GetVftableRecord(unsigned id);
};

// @ 0x101302d0 forced 0,2/1
const lfEasy *PdbTRP::GetTypeRecord(unsigned id, int *size)
{
    const unsigned short *record = 0;
    if (!types->QueryRecord(id, &record))
        io_fatal(83, (unsigned short *)L"Unable to read from PDB", (unsigned short *)L"file");
    *size = *record;
    return (const lfEasy *)(record + 1);
}

// @ 0x101b42b0 exact
void PdbTRP::Delete()
{
    types->Close();
    types = 0;
    pdb->Close();
    pdb = 0;
}

// @ 0x1012fd50 exact
const lfVftable *PdbTRP::GetVftableRecord(unsigned id)
{
    int size;
    return (const lfVftable *)GetTypeRecord(id, &size);
}

// CodeView indices below 0x1000 denote primitive types.
struct TypeRecord {
    const lfEasy *record;
    int size;
};

class RecordProvider {
    char field_4[0x10];
protected:
    TypeRecord **records;
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size) = 0;
};

class ILTRP : public RecordProvider {
    char field_18[8];
    int hasIL;
    int hasPch;
    void **ilMap;
    void **pchMap;
    void *savedIL;
    void *savedPch;
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size);
    virtual void EndReadingVftableRecords();
};

// @ 0x10135d00 forced 0,1,2,4,3
void ILTRP::EndReadingVftableRecords()
{
    if (hasIL)
        *ilMap = savedIL;
    if (hasPch)
        *pchMap = savedPch;
}

class MergedTRP : public RecordProvider {
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size);
};

// @ 0x10131d90 exact
const lfEasy *ILTRP::GetTypeRecord(unsigned id, int *size)
{
    unsigned index = id - 0x1000;
    __assume(index < 0x80000000);                   // invented: reads `id` before the table, as the original does
    const TypeRecord &entry = (*records)[index];
    *size = entry.size;
    return entry.record;
}

// @ 0x101331c0 exact
const lfEasy *MergedTRP::GetTypeRecord(unsigned id, int *size)
{
    const TypeRecord &entry = (*records)[id - 0x1000];
    const lfEasy *record = entry.record;
    *size = entry.size;
    return record;
}

}

template<int Pool, class T> T *Allocate()
{
    char *storage = getmem(Pool, sizeof(T));
    if (storage)
        return new (storage) T;
    return 0;
}

// @ 0x101abe10 exact
template TypeSystem::ILTRP *Allocate<36, TypeSystem::ILTRP>();
// @ 0x101b2e40 exact
template TypeSystem::MergedTRP *Allocate<37, TypeSystem::MergedTRP>();
// @ 0x101b38d0 exact
template TypeSystem::PdbTRP *Allocate<37, TypeSystem::PdbTRP>();
