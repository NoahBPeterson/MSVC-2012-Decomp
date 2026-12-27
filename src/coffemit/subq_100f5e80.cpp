// build: ltcg /GS /Zc:wchar_t-
// CoffTerm writes the object file: section data, symbol table, header, section headers, string table (coffemit.obj).
#include "coffemit.h"

struct _iobuf;
extern "C" __declspec(dllimport) int __cdecl fseek(_iobuf *, long, int);
extern "C" __declspec(dllimport) long __cdecl ftell(_iobuf *);
extern "C" __declspec(dllimport) unsigned __cdecl fwrite(const void *, unsigned, unsigned, _iobuf *);
extern "C" __declspec(dllimport) void __cdecl free(void *);
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
#pragma function(memcmp)

struct DATABUF {
    DATABUF *next;                 // 0: the buffers of a file form a ring
    char field_4[8];
    void *data;                    // 0xc
};
struct tagIFILE {
    DATABUF *last;                 // 0
};
struct PhysicalSection {           // tagCOFF_PHYSSECT with its size
    char field_0[0xc];
    tagIFILE *file;                // 0xc
    unsigned size;                 // 0x10
};

struct FileHeader {                // IMAGE_FILE_HEADER
    unsigned short Machine;
    unsigned short NumberOfSections;
    unsigned long TimeDateStamp;
    unsigned long PointerToSymbolTable;
    unsigned long NumberOfSymbols;
    unsigned short SizeOfOptionalHeader;
    unsigned short Characteristics;
};
struct ClassId {
    unsigned long data[4];
};
struct BigHeader {                 // ANON_OBJECT_HEADER_BIGOBJ
    unsigned short Sig1;           // 0
    unsigned short Sig2;           // 2
    unsigned short Version;        // 4
    unsigned short Machine;        // 6
    unsigned long TimeDateStamp;   // 8
    ClassId ClassID;               // 0xc
    unsigned long SizeOfData;      // 0x1c
    unsigned long Flags;           // 0x20
    unsigned long MetaDataSize;    // 0x24
    unsigned long MetaDataOffset;  // 0x28
    unsigned long NumberOfSections;        // 0x2c
    unsigned long PointerToSymbolTable;    // 0x30
    unsigned long NumberOfSymbols;         // 0x34
};

struct tagCOFF_SYM;
struct tagSTRINGTABLEITEM;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> ECoff, FWvmSafe;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e6fc4;        // number of sections that have room in the file
extern AccessControlled<long, ValidateNoWorkerWrite> g_103e6fc0;            // where the object starts in the file
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6fa8;         // the object file
extern AccessControlled<BTree<10, tagCOFF_PHYSSECT> *, ValidateNoWorkerWrite> g_103e6fe0;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;
extern AccessControlled<BTree<10, tagSTRINGTABLEITEM> *, ValidateNoWorkerWrite> g_103e6fcc;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103e6fd0;   // next offset in the string table
extern AccessControlled<tagIFILE *, ValidateNoWorkerWrite> g_103e6fc8;
extern AccessControlled<unsigned long (__fastcall *)(), ValidateNoWorkerWrite> g_103e6fbc;    // time stamp
extern AccessControlled<void (__fastcall *)(int, const unsigned short *, int), ValidateNoWorkerWrite> g_103e6fb8;    // error handler
extern int g_103e7760;
extern AccessControlled<unsigned short, ValidateNoWorkerWrite> g_103e6fa0;
extern const ClassId g_100015d4;

__declspec(noreturn) void __cdecl fatal(int, ...);
void CoffSetSectionTableSize(unsigned short);
void CoffCheckNumberOfSections(long);
void FlushSection(tagCOFF_VIRTSECT *);
void IfileWrite(tagIFILE *);
void SymbolWrite(tagCOFF_SYM *);
void SectionWrite(tagCOFF_PHYSSECT *);
void StringWrite(tagSTRINGTABLEITEM *);
void VisitItem(tagCOFF_SYM *);
void VisitItem(tagCOFF_PHYSSECT *);
void VisitItem(tagSTRINGTABLEITEM *);

template <int Pool, class T>
static __forceinline unsigned Limit(BTree<Pool, T> *tree)
{
    return tree->limit;
}

// The link sees that Walk does not read its argument (src/coffemit/walk.cpp).
template <int Pool, class T>
__declspec(noinline) void BTree<Pool, T>::Walk(void (*)(T *))
{
    Foreach(true);
    while (T *item = Foreach(false))
        VisitItem(item);
}

// Read as volatile, so that the link passes the tree in ecx instead of loading it inside Walk.
template <class T>
static __forceinline T *Loaded(T *&tree)
{
    return (T *volatile &)tree;
}

static __forceinline void Seek(long offset, int from)
{
    if (fseek(g_103e6fa8.value, offset, from))
        fatal(0x25, "");
}

static __forceinline unsigned short Word(unsigned value) { return (unsigned short)value; }

// @ 0x100f5e80 forced 0,1,2,4,17,5,6,7,10,12,13,14,15,16~,8,9,18,20,21,23,24,25,26,28,29,35,36,38,39,41,42,43,44,45,47,48,50,53,11,19,22,27,30,31,32,34,37,40,33/3,46,49,51,52; frame align on; spill k1; reg _offset$1 eax; reg _headerSize$1 ecx; copyprop L8#3 off; cse L67#1 off; reg _metaDataOffset$1#1 ecx
void CoffTerm()
{
    FileHeader header;
    BigHeader big;
    unsigned long metaDataOffset = 0;
    unsigned long metaDataSize = 0;

    if (!g_103e6fc4.value)
        CoffSetSectionTableSize((unsigned short)metaDataOffset);
    long headerSize = ECoff.value ? sizeof(BigHeader) : sizeof(FileHeader);
    long offset = g_103e6fc4.value * 40;
    offset += headerSize;
    __assume(offset != 1);    // keeps the order of the two additions
    offset += g_103e6fc0.value;
    Seek(offset, 0);

    g_103e6fdc->Foreach(true);
    while (tagCOFF_VIRTSECT *section = g_103e6fdc->Foreach(false)) {
        if ((section->flags_14 & 1) && !(section->flags_14 & 4)) {
            int isMetaData = 0;
            if ((section->flags & 0x200) && !memcmp(section->name, ".cormeta", 9)) {
                isMetaData = 1;
                metaDataOffset = ftell(g_103e6fa8.value);
            }
            FlushSection(section);
            if (isMetaData)
                metaDataSize = ((PhysicalSection *)section->physical)->size;
            if (section->physical) {
                tagIFILE *file = section->physical->file;
                if (file) {
                    DATABUF *buffer = file->last;
                    if (buffer) {
                        DATABUF *last = buffer;
                        do {
                            buffer = buffer->next;
                            free(buffer->data);
                        } while (buffer != last);
                    }
                }
            }
        }
    }

    if (ECoff.value)
        big.Machine = g_103e6fa0.value;
    else
        header.Machine = g_103e6fa0.value;
    if (ECoff.value)
        big.NumberOfSections = g_103e6fe0.value->limit;
    else
        header.NumberOfSections = Word(Limit(g_103e6fe0.value));
    CoffCheckNumberOfSections(ECoff.value ? big.NumberOfSections : header.NumberOfSections);
    if (ECoff.value)
        big.TimeDateStamp = g_103e6fbc.value();
    else
        header.TimeDateStamp = g_103e6fbc.value();
    if (ECoff.value) {
        big.Sig1 = 0;
        big.Sig2 = 0xffff;
        big.Version = 2;
        big.ClassID = g_100015d4;
        big.SizeOfData = 0;
        int flags = g_103e7760;
        // The __assume lines keep the link from adding the parts in another order.
        unsigned bits = (unsigned char)flags >> 1 & 1;
        bits |= (flags & 8) && flags >= 0 ? 8 : 0;
        __assume(bits < 16);
        bits |= ((unsigned char)flags & 1) * 2;
        __assume(bits < 16);
        bits |= FWvmSafe.value ? 4 : 0;
        big.Flags = bits;
        big.MetaDataOffset = metaDataOffset;
        big.MetaDataSize = metaDataSize;
    } else {
        header.SizeOfOptionalHeader = 0;
        header.Characteristics = 0;
    }
    if (ECoff.value)
        big.NumberOfSymbols = g_103e6fe4.value->limit;
    else
        header.NumberOfSymbols = g_103e6fe4.value->limit;
    long start = g_103e6fc0.value;
    if (ECoff.value)
        big.PointerToSymbolTable = ftell(g_103e6fa8.value) - start;
    else
        header.PointerToSymbolTable = ftell(g_103e6fa8.value) - start;

    g_103e6fd0.value = 4;
    Loaded(g_103e6fe4.value)->Walk(SymbolWrite);
    Seek(g_103e6fc0.value, 0);
    unsigned size = ECoff.value ? sizeof(BigHeader) : sizeof(FileHeader);
    if (fwrite(ECoff.value ? (void *)&big : (void *)&header, size, 1, g_103e6fa8.value) != 1)
        g_103e6fb8.value(14, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x2ec);
    ftell(g_103e6fa8.value);
    Loaded(g_103e6fe0.value)->Walk(SectionWrite);
    Seek(0, 2);
    if (fwrite(&g_103e6fd0.value, 4, 1, g_103e6fa8.value) != 1)
        g_103e6fb8.value(14, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x2fd);
    Loaded(g_103e6fcc.value)->Walk(StringWrite);
    if (g_103e6fc8.value) {
        Seek(0, 2);
        IfileWrite(g_103e6fc8.value);
    }
}
