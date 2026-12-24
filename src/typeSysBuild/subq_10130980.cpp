// build: ltcg
// @ 0x10130980 forced 0,8,1,2,3,4,5,6,39,40,41,42,44,45,46,48,13,14,19,20,35,15,16,17,18,29,30,31,25,9,21,22,27,36,37,10,11,12,49,50,51,47,7,43,26,28/38,34,23,32,33,24; counts entry=1000 bi@5.0=0:0:0 L12#1=1000/0 fill; speed off
// TypeSystem::WalkFieldList<TIMappingVisitor> from typeSysBuild.obj: copies the subrecords of a CodeView field list, and
// of the lists it goes on in, to the end of the visitor's buffer, and has the type indices of each copy mapped.
// The reader's functions are the bodies of records.cpp: the whole-program build sees what registers they leave alone.
struct lfFieldList;
#pragma pack(push, 1)
struct lfPointer {
    unsigned short leaf;
    unsigned long type;
    unsigned pointerKind : 5, mode : 3, flags : 5, size : 6, rest : 13;     // +6
    unsigned long containingClass;                                          // +a
    unsigned short memberPointerKind;                                       // +e
};
#pragma pack(pop)
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma function(memcpy)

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
    __forceinline int IsAtEndOfFile() { return cursor >= end; }
    void SkipString();
    __forceinline void SkipPadding()
    {
        if (!IsAtEndOfFile()) {
            unsigned char leaf = *cursor;
            if (leaf >= 0xf0 && leaf <= 0xff)
            {   // leaf - 0xf0 in two steps with assertions between: written at once, the build takes 0xf0 from the cursor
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

class TIMappingVisitor {
public:
    int field_0;
    char *start;                // +4: the record being built
    char *end;                  // +8: where it goes on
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
    if (visitor.end == visitor.start) {
        *(unsigned short *)visitor.start = 0x1203;
        visitor.end = visitor.start + 2;
    }
    reader.cursor = (const char *)list + 2;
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
        unsigned length = reader.cursor - (const char *)record;
        if (record->leaf == 0x1510)
            continue;
        lfEasy *copy = (lfEasy *)visitor.end;
        memcpy(copy, record, length);
        WalkDependenciesOfTypeRecord(copy, visitor);
        switch (copy->leaf) { // what the merged records leave out
        case 0x1002: {
            lfPointer *pointer = (lfPointer *)copy;
            if (pointer->mode == 3 || pointer->mode == 2) {
                pointer->size = 0;
                pointer->memberPointerKind = 0;
            }
            break;
        }
        case 0x1504:
        case 0x1505:
            copy->attrs = 0;
            break;
        case 0x1506:
            copy->attrs = 0;
            break;
        }
        visitor.end += length;
    }
}

template void WalkFieldList(const lfFieldList *, int, TRP *, TIMappingVisitor &);

} // namespace TypeSystem
