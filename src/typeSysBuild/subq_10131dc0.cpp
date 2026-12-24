// build: ltcg
// @ 0x10131dc0 forced 0,1,2,3,5,6,7,8,9,11,12,13,17,28,29,30,31,32,19,20,22,24,25,18,26,27,14,15,16,33,10,21,23/4
// TypeSystem::WalkFieldList<TIDependencyVisitor> from typeSysBuild.obj: walks the
// subrecords of a CodeView field list, skipping the ones that carry no type index
// and handing every type-bearing record to the dependency walker.
struct lfFieldList;
struct lfEasy {
    unsigned short leaf;   // +0
    unsigned short attrs;  // +2
    unsigned long field_4; // +4
};

namespace TypeSystem {

class TRReader {
public:
    const char *start;
    const char *end;
    const char *cursor;
    __forceinline bool IsAtEndOfFile()
    {   // two returns: written as one, the test of the loop in WalkFieldList is copied to its end
        if (cursor >= end)
            return true;
        return false;
    }
    void SkipString();
    __forceinline void SkipPadding()
    {
        if (!IsAtEndOfFile()) {
            unsigned char leaf = *cursor;
            if (leaf >= 0xf0 && leaf <= 0xff) {
                // leaf - 0xf0 in two steps with assertions between: written at once, the build takes 0xf0 from the cursor
                int length = leaf - 0x100;
                __assume(cursor != 0);
                length += 0x10;
                __assume(cursor != 0);
                cursor += length;
            }
        }
    }
    unsigned __int64 ReadUnsigned();
};

class TRP;
class TransitiveClosure;

class TIDependencyVisitor {
public:
    unsigned long field_0;      // +0
    TransitiveClosure *field_4;  // +4
};

class TRP {
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size) = 0;
    virtual void Begin() = 0;
    virtual void slot_8() = 0;
    virtual void End() = 0;
    int field_4;
    void *indices;
    int field_c;
};

template<typename T, typename V> void WalkDependenciesOfTypeRecord(T *, V &);
void SkipVirtualBaseClassLeaf(TRReader *);

extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)

__declspec(noinline) unsigned __int64 TRReader::ReadUnsigned()
{
    const char *p = cursor;
    unsigned short leaf = *(const unsigned short *)p;
    if (leaf < 0x8000) {
        cursor = p + 2;
        return (int)leaf;
    }
    switch (leaf) {
    case 0x8000:
        cursor = p + 3;
        return p[2];
    case 0x8001:
        cursor = p + 4;
        return *(const short *)(p + 2);
    case 0x8002:
        cursor = p + 4;
        return (int)*(const unsigned short *)(p + 2);
    case 0x8003:
        cursor = p + 6;
        return *(const int *)(p + 2);
    case 0x8004:
        cursor = p + 6;
        return *(const unsigned *)(p + 2);
    case 0x8009:
        cursor = p + 10;
        return *(const __int64 *)(p + 2);
    case 0x800a:
        cursor = p + 10;
        return *(const unsigned __int64 *)(p + 2);
    default:
        __assume(0);
    }
}

__declspec(noinline) void TRReader::SkipString()
{
    cursor += strlen(cursor) + 1;
}

__declspec(noinline) void SkipVirtualBaseClassLeaf(TRReader *reader)
{
    reader->cursor += 12;
    reader->ReadUnsigned();
    reader->ReadUnsigned();
}

template<class _Visitor>
void WalkFieldList(const lfFieldList *list, int size, TRP *trp, _Visitor &visitor)
{
    TRReader reader;
    reader.start = (const char *)list;
    reader.end = (const char *)list + size;
    reader.cursor = (const char *)list + 2;
    visitor.field_0 += 2;
    while (!reader.IsAtEndOfFile()) {
        const lfEasy *record = (const lfEasy *)reader.cursor;
        if (record->leaf == 0x1404) { // index into the next field list
            int nextSize;
            const lfFieldList *next = (const lfFieldList *)trp->GetTypeRecord(record->field_4, &nextSize);
            WalkFieldList(next, nextSize, trp, visitor);
            reader.cursor += 8;
            continue;
        }
        int leaf = record->leaf;
        unsigned access;
        if (leaf > 0x150e) { // records that end in a name
            switch (leaf) {
            case 0x150f: // method
                reader.cursor += 8;
                reader.SkipString();
                break;
            case 0x1510: // nested type: name only, no dependency
                reader.cursor += 8 + strlen(reader.cursor + 8) + 1;
                break;
            default: // one method
                access = ((const lfEasy *)reader.cursor)->attrs;
                reader.cursor += 8;
                switch ((access >> 2) & 7) { // introducing virtual: a table offset
                case 4:
                case 6:
                    reader.cursor += 4;
                }
                {
                    unsigned length = strlen(reader.cursor) + 1;
                    __assume(length != 0); // keeps the length a value of its own
                    reader.cursor += length;
                }
                break;
            }
        } else if (leaf == 0x150e) { // static member
            reader.cursor += 8;
            reader.SkipString();
        } else if (leaf == 0x1400) { // base class
            reader.cursor += 8;
            reader.ReadUnsigned();
        } else if (leaf <= 0x1402) { // virtual base class
            SkipVirtualBaseClassLeaf(&reader);
        } else {
            reader.cursor += 8;
            if (leaf != 0x1409) { // vfunctable has no name
                reader.ReadUnsigned();
                reader.SkipString();
            }
        }
        reader.SkipPadding();
        if (record->leaf == 0x1510)
            continue;
        WalkDependenciesOfTypeRecord(record, visitor);
        visitor.field_0 += (unsigned long)(reader.cursor - (const char *)record);
    }
}

template void WalkFieldList(const lfFieldList *, int, TRP *, TIDependencyVisitor &);

} // namespace TypeSystem
