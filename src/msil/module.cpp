// build: ltcg /Ob1 /Oy /GS /Oi
// Read a managed image and construct the module's metadata and RVA maps.
#include <string.h>

typedef unsigned short Word;
typedef unsigned long Dword;
typedef void *Handle;
extern "C" {
__declspec(dllimport) Dword __stdcall GetFullPathNameW(const Word *, Dword, Word *, Word **);
__declspec(dllimport) Handle __stdcall CreateFileW(const Word *, Dword, Dword, void *, Dword, Dword, Handle);
__declspec(dllimport) Handle __stdcall CreateFileMappingW(Handle, void *, Dword, Dword, Dword, const Word *);
__declspec(dllimport) void *__stdcall MapViewOfFile(Handle, Dword, Dword, Dword, unsigned);
__declspec(dllimport) int __stdcall CloseHandle(Handle);
}
struct tagSYMBOL;
struct _IMAGE_NT_HEADERS64;
struct _IMAGE_SECTION_HEADER {
    char field_0[12];
    Dword rva;
    char field_10[24];
};
struct Image {
    char field_0[0x3c];
    Dword ntOffset;
};
struct tagCILMETASCOPE {
    Image *image;
    _IMAGE_NT_HEADERS64 *header;
    _IMAGE_SECTION_HEADER *sections;
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;
    char field_300[0x48];
    int language;
    char field_34c[0x3c];
    unsigned flags;
    char field_38c[8];
    unsigned : 12;
    unsigned debug : 1;
};
struct FileHeader {
    Word machine, sections;
    Dword field_4, field_8, field_c;
    Word optionalSize, flags;
};
struct Directory {
    Dword rva, size;
};
struct OptionalPrefix {
    Word magic;
    unsigned char major, minor;
    Dword codeSize, dataSize, bssSize, entry, codeBase;
};
template<class Size> struct ImageOptions {
    Size imageBase;
    Dword sectionAlign, fileAlign;
    Word osMajor, osMinor, imageMajor, imageMinor, subsystemMajor, subsystemMinor;
    Dword version, imageSize, headerSize, checksum;
    Word subsystem, dllFlags;
    Size stackReserve, stackCommit, heapReserve, heapCommit;
    Dword loaderFlags, dirCount;
    Directory dirs[16];
};
struct Header32 {
    Dword signature;
    FileHeader file;
    OptionalPrefix prefix;
    Dword dataBase;
    ImageOptions<Dword> options;
};
struct OptionalHeader64 {
    OptionalPrefix prefix;
    ImageOptions<unsigned __int64> options;
};
struct _IMAGE_NT_HEADERS64 {
    Dword signature;
    FileHeader file;
    OptionalHeader64 optional;
};

struct CliHeader {
    char field_0[8];
    Directory metadata;
    Dword flags, entry;
    char field_18[0x18];
    Directory fixups;
};
struct RelocBlock {
    Dword page, size;
};
struct Fixup {
    Dword rva;
    Word count, type;
};
struct Relocation {
    Relocation *next;
    Dword offset;
    int fixup;
};
struct RVAMapStruct {
    Relocation *head;
    Dword rva;
    char field_8[24];
};
extern RVAMapStruct *g_103fa16c;

template <class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct RVAMapElem;
extern AccessControlled<RVAMapElem *, ValidateNoWorkerWrite> g_103fa174;
void *MSILRvaToVa(tagCILMETASCOPE *, Dword);
int MSILRvaToSection(_IMAGE_SECTION_HEADER *, _IMAGE_NT_HEADERS64 *, void *, Dword, _IMAGE_SECTION_HEADER **);
void MSILInitRvaMapElem(tagCILMETASCOPE *);
void MSILAddRVA(Dword, int);
void IMetaExeReadInit(tagCILMETASCOPE *, Word *, void *, Dword);
char *getmem(unsigned, unsigned);
class ValidateNoWorkerWrite;
class ValidateNoWorkerWrite;
struct RVAMapElem;
extern AccessControlled<RVAMapElem *, ValidateNoWorkerWrite> g_103fa178;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103fa170;
extern AccessControlled<Dword, ValidateNoWorkerWrite> P2_Start_Key;
template <class T> class InterlockedCounter { public: T value; };
extern InterlockedCounter<Dword> Key;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILDebug, LongTypeIndex, FWvmSafe;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103fa160;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103fa164;
__declspec(noreturn) void assert(const Word *, int);
__declspec(noreturn) void io_fatal(int, Word *, Word *);

enum TyBaseType { IntegerType = 1 };
enum TyFEAlign { DefaultAlign };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType(TyBaseType type, Word size) { Init(type, size, DefaultAlign); }
};
// The thread block from the offset at which the link places this one variable.
struct ReaderState {
    char field_0[0xdca0 - 0x1a0];
    unsigned type;                                     // 0xdca0
    char field_dca4[0x20];
    unsigned field_dcc4;                                 // 0xdcc4
    char field_dcc8[0x129b0 - 0xdcc8];
    int enumerating;                                   // 0x129b0
};
extern __declspec(thread) ReaderState tls_1a0;
extern unsigned g_103e73cc;
int IMetaExtractLanguage(tagCILMETASCOPE *);
void IMetaEnumerateDefdMethods(tagCILMETASCOPE *, Dword, int);
void MSILCreateGlobalVars(tagMOD *);

// Not a function of the original: it stands in for the other modules, some of which take the address of these
// variables. The link then keeps a store to them before a later access through a pointer, as the original does.
void ShareState(void **out)
{
    out[0] = &LongTypeIndex;
    out[1] = &g_103fa178.value;
    out[2] = &g_103fa174.value;
    out[3] = &tls_1a0;
}

// @ 0x101fdc80 forced 0,1,2,5,6,7,9,11,12,13,15,16,17,18,19,20,4,21,22,23,24,25,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,26,14,10,8,3; frame align on; conv ?MSILRvaToSection@@YIHPAU_IMAGE_SECTION_HEADER@@PAU_IMAGE_NT_HEADERS64@@PAXKPAPAU1@@Z dead=2; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg t1108 ecx; reg t1118 edx; reg t1122 edx; prio bytes 70; prio fixup 57; conv ?IMetaEnumerateDefdMethods@@YIXPAUtagCILMETASCOPE@@KH@Z dead=2
void __fastcall MSILInit(tagMOD *mod, Word *filename, tagSYMBOL **syms, Word count)
{
    tagCILMETASCOPE *scope = &mod->scope;
    if (!P2_Start_Key.value)
        Key.value = P2_Start_Key.value = 100;
    g_103fa164.value = 0;
    g_103fa160.value = 0;
    LongTypeIndex.value = 1;
    mod->debug = MSILDebug.value;

    _IMAGE_SECTION_HEADER *section, *fixupSection;
    Word path[260], *part;
    if (!GetFullPathNameW(filename, 260, path, &part))
        assert((unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x1618);
    Handle file = CreateFileW(path, 0x80000000, 1, 0, 3, 0, 0);
    if (file == (Handle)-1)
        io_fatal(0x53, (unsigned short *)L"Unable to open file", filename);
    Handle mapping = CreateFileMappingW(file, 0, 2, 0, 0, 0);
    if (!mapping)
        assert((unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x1620);
    Image *image = (Image *)MapViewOfFile(mapping, 4, 0, 0, 0);
    if (!image)
        assert((unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x1623);
    scope->image = image;
    _IMAGE_NT_HEADERS64 *nt = (_IMAGE_NT_HEADERS64 *)((char *)image + image->ntOffset);
    scope->sections = (_IMAGE_SECTION_HEADER *)((char *)&nt->optional + nt->file.optionalSize);
    _IMAGE_NT_HEADERS64 expanded;
    if (nt->optional.prefix.magic == 0x10b) {
        Header32 *src = (Header32 *)nt;
        expanded.signature = src->signature;
        expanded.file = src->file;
        expanded.optional.prefix.magic = src->prefix.magic;
        expanded.optional.prefix.major = src->prefix.major;
        expanded.optional.prefix.minor = src->prefix.minor;
        expanded.optional.prefix.codeSize = src->prefix.codeSize;
        expanded.optional.prefix.dataSize = src->prefix.dataSize;
        expanded.optional.prefix.bssSize = src->prefix.bssSize;
        expanded.optional.prefix.entry = src->prefix.entry;
        expanded.optional.prefix.codeBase = src->prefix.codeBase;
        ImageOptions<unsigned __int64> &out = expanded.optional.options;
        ImageOptions<Dword> &in = src->options;
        out.imageBase = in.imageBase;
        out.sectionAlign = in.sectionAlign;
        out.fileAlign = in.fileAlign;
        out.osMajor = in.osMajor;
        out.osMinor = in.osMinor;
        out.imageMajor = in.imageMajor;
        out.imageMinor = in.imageMinor;
        out.subsystemMajor = in.subsystemMajor;
        out.subsystemMinor = in.subsystemMinor;
        out.version = in.version;
        out.imageSize = in.imageSize;
        out.headerSize = in.headerSize;
        out.checksum = in.checksum;
        out.dllFlags = in.dllFlags;
        out.stackReserve = in.stackReserve;
        out.stackCommit = in.stackCommit;
        out.heapReserve = in.heapReserve;
        out.heapCommit = in.heapCommit;
        out.loaderFlags = in.loaderFlags;
        out.dirCount = in.dirCount;
        memcpy(out.dirs, in.dirs, sizeof(out.dirs));
        nt = &expanded;
    }
    scope->header = nt;
    if (nt->optional.options.dirCount <= 14)
        assert((unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x1642);
    CliHeader *cli = (CliHeader *)MSILRvaToVa(scope, nt->optional.options.dirs[14].rva);
    if (!(cli->flags & 2) && nt->file.machine == 0x14c)
        mod->flags &= ~8;
    else {
        FWvmSafe.value = 0;
        mod->flags |= 8;
    }
    if (!(cli->flags & 1))
        assert((unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x1655);
    Dword entry = cli->entry;
    if (entry == 0xcccccccc)
        entry = 0;
    else if (entry)
        g_103fa160.value = entry;

    void *metadata = MSILRvaToVa(scope, cli->metadata.rva);
    if (!metadata)
        assert((unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x1660);
    g_103fa170.value = scope->header->file.sections;
    g_103fa16c = (RVAMapStruct *)getmem(4, g_103fa170.value * sizeof(RVAMapStruct));
    MSILInitRvaMapElem(scope);
    g_103fa178.value = 0;
    g_103fa174.value = 0;
    MSILAddRVA(cli->metadata.rva, 0);
    OptionalHeader64 *optional = &scope->header->optional;
    Directory *dir = optional->options.dirs;
    for (unsigned i = 0; i < optional->options.dirCount; ++i, ++dir)
        if (dir->size)
            MSILAddRVA(dir->rva, 0);
    IMetaExeReadInit(scope, path, metadata, cli->metadata.size);

    Dword rva = optional->options.dirs[5].rva;
    Dword remaining = optional->options.dirs[5].size;
    if (rva) {
        Word *p = (Word *)MSILRvaToVa(scope, rva);
        while (remaining) {
            RelocBlock *block = (RelocBlock *)p;
            Dword page = block->page;
            Dword bytes = block->size - sizeof(RelocBlock);
            p = (Word *)(block + 1);
            remaining -= sizeof(RelocBlock);
            int index = MSILRvaToSection(scope->sections, scope->header, scope, page, &section);
            Relocation *head = g_103fa16c[index].head;
            while (bytes) {
                unsigned item = *p++;
                bytes -= sizeof(Word);
                remaining -= sizeof(Word);
                unsigned type = item >> 12;
                __assume(type <= 0xf);        // true of the upper bits of a word; it keeps the shift
                unsigned offset = item & 0xfff;
                __assume(offset <= 0xfff);
                if (type == 3) {
                    Relocation *node = (Relocation *)getmem(8, sizeof(Relocation));
                    Dword place = offset - section->rva + page;
                    node->next = head;
                    node->offset = place;
                    head = node;
                }
            }
            g_103fa16c[index].head = head;
        }
    }

    Dword fixupRva = cli->fixups.rva;
    Dword left = cli->fixups.size;
    if (fixupRva) {
        Fixup *fixup = (Fixup *)MSILRvaToVa(scope, fixupRva);
        while (left) {
            Dword start = fixup->rva;
            unsigned entries = fixup->count;
            ++fixup;
            left -= sizeof(Fixup);
            int element = MSILRvaToSection(scope->sections, scope->header, scope, start, &fixupSection);
            Relocation *chain = g_103fa16c[element].head;
            for (unsigned i = 0; i < entries; ++i) {
                Relocation *added = (Relocation *)getmem(8, sizeof(Relocation));
                Dword target = 4 * i - fixupSection->rva + start;
                added->next = chain;
                added->offset = target;
                added->fixup = 1;
                chain = added;
            }
            g_103fa16c[element].head = chain;
        }
    }

    TupleType integer(IntegerType, 8);
    tls_1a0.type = integer.bits;
    tls_1a0.field_dcc4 = g_103e73cc;
    mod->language = IMetaExtractLanguage(scope);
    tls_1a0.enumerating = 1;
    IMetaEnumerateDefdMethods(scope, entry, count);
    MSILCreateGlobalVars(mod);
    tls_1a0.enumerating = 0;
    CloseHandle(mapping);
    CloseHandle(file);
    *syms = g_103fa164.value;
    scope->header = 0;
}
