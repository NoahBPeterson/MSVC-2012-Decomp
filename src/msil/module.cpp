// build: /GS /Oi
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
struct _IMAGE_NT_HEADERS64 {
    Dword signature;
    FileHeader file;
    OptionalPrefix prefix;
    ImageOptions<unsigned __int64> options;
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
extern int g_103fa170;
extern unsigned g_103fa174, g_103fa178;
void *MSILRvaToVa(tagCILMETASCOPE *, Dword);
int MSILRvaToSection(_IMAGE_SECTION_HEADER *, _IMAGE_NT_HEADERS64 *, void *, Dword, _IMAGE_SECTION_HEADER **);
void MSILInitRvaMapElem(tagCILMETASCOPE *);
void MSILAddRVA(Dword, int);
void IMetaExeReadInit(tagCILMETASCOPE *, Word *, void *, Dword);
char *getmem(unsigned, unsigned);
extern Dword P2_Start_Key, Key;
extern int MSILDebug, LongTypeIndex, FWvmSafe;
extern Dword g_103fa160;
extern tagSYMBOL *g_103fa164;
extern Word g_1003be00[], g_1003be84[];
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
extern __declspec(thread) unsigned tls_dca0, tls_dcc4;
extern __declspec(thread) int tls_129b0;
extern unsigned g_103e73cc;
int IMetaExtractLanguage(tagCILMETASCOPE *);
void IMetaEnumerateDefdMethods(tagCILMETASCOPE *, Dword, int);
void MSILCreateGlobalVars(tagMOD *);

// @ 0x101fdc80 open 89% frame: alignment, assertion tails and section iterator spills differ
void __fastcall MSILInit(tagMOD *mod, Word *filename, tagSYMBOL **syms, Word count)
{
    tagCILMETASCOPE *scope = &mod->scope;
    if (!P2_Start_Key)
        Key = P2_Start_Key = 100;
    g_103fa164 = 0;
    g_103fa160 = 0;
    LongTypeIndex = 1;
    mod->debug = MSILDebug;

    Word path[260], *part;
    if (!GetFullPathNameW(filename, 260, path, &part))
        assert(g_1003be00, 0x1618);
    Handle file = CreateFileW(path, 0x80000000, 1, 0, 3, 0, 0);
    if (file == (Handle)-1)
        io_fatal(0x53, g_1003be84, filename);
    Handle mapping = CreateFileMappingW(file, 0, 2, 0, 0, 0);
    if (!mapping)
        assert(g_1003be00, 0x1620);
    Image *image = (Image *)MapViewOfFile(mapping, 4, 0, 0, 0);
    if (!image)
        assert(g_1003be00, 0x1623);
    scope->image = image;
    _IMAGE_NT_HEADERS64 *nt = (_IMAGE_NT_HEADERS64 *)((char *)image + image->ntOffset);
    scope->sections = (_IMAGE_SECTION_HEADER *)((char *)&nt->prefix + nt->file.optionalSize);
    _IMAGE_NT_HEADERS64 expanded;
    if (nt->prefix.magic == 0x10b) {
        Header32 *src = (Header32 *)nt;
        expanded.signature = src->signature;
        expanded.file = src->file;
        expanded.prefix.magic = src->prefix.magic;
        expanded.prefix.major = src->prefix.major;
        expanded.prefix.minor = src->prefix.minor;
        expanded.prefix.codeSize = src->prefix.codeSize;
        expanded.prefix.dataSize = src->prefix.dataSize;
        expanded.prefix.bssSize = src->prefix.bssSize;
        expanded.prefix.entry = src->prefix.entry;
        expanded.prefix.codeBase = src->prefix.codeBase;
        ImageOptions<unsigned __int64> &out = expanded.options;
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
    if (nt->options.dirCount <= 14)
        assert(g_1003be00, 0x1642);
    CliHeader *cli = (CliHeader *)MSILRvaToVa(scope, nt->options.dirs[14].rva);
    if (!(cli->flags & 2) && nt->file.machine == 0x14c)
        mod->flags &= ~8;
    else {
        FWvmSafe = 0;
        mod->flags |= 8;
    }
    if (!(cli->flags & 1))
        assert(g_1003be00, 0x1655);
    Dword entry = cli->entry;
    if (entry == 0xcccccccc)
        entry = 0;
    else if (entry)
        g_103fa160 = entry;

    void *metadata = MSILRvaToVa(scope, cli->metadata.rva);
    if (!metadata)
        assert(g_1003be00, 0x1660);
    g_103fa170 = scope->header->file.sections;
    g_103fa16c = (RVAMapStruct *)getmem(4, g_103fa170 * sizeof(RVAMapStruct));
    MSILInitRvaMapElem(scope);
    g_103fa178 = 0;
    g_103fa174 = 0;
    MSILAddRVA(cli->metadata.rva, 0);
    ImageOptions<unsigned __int64> &options = scope->header->options;
    Directory *dir = options.dirs;
    for (unsigned i = 0; i < options.dirCount; ++i, ++dir)
        if (dir->size)
            MSILAddRVA(dir->rva, 0);
    IMetaExeReadInit(scope, path, metadata, cli->metadata.size);

    Dword rva = options.dirs[5].rva;
    Dword remaining = options.dirs[5].size;
    if (rva) {
        Word *p = (Word *)MSILRvaToVa(scope, rva);
        while (remaining) {
            RelocBlock *block = (RelocBlock *)p;
            Dword page = block->page;
            Dword bytes = block->size - sizeof(RelocBlock);
            p = (Word *)(block + 1);
            remaining -= sizeof(RelocBlock);
            _IMAGE_SECTION_HEADER *section;
            int index = MSILRvaToSection(scope->sections, scope->header, scope, page, &section);
            Relocation *head = g_103fa16c[index].head;
            while (bytes) {
                unsigned item = *p++;
                unsigned offset = item & 0xfff;
                bytes -= sizeof(Word);
                remaining -= sizeof(Word);
                if ((item >> 12) == 3) {
                    Relocation *node = (Relocation *)getmem(8, sizeof(Relocation));
                    node->next = head;
                    node->offset = page + offset - section->rva;
                    head = node;
                }
            }
            g_103fa16c[index].head = head;
        }
    }

    rva = cli->fixups.rva;
    remaining = cli->fixups.size;
    if (rva) {
        Fixup *p = (Fixup *)MSILRvaToVa(scope, rva);
        while (remaining) {
            unsigned entries = p->count;
            Dword start = p->rva;
            ++p;
            remaining -= sizeof(Fixup);
            _IMAGE_SECTION_HEADER *section;
            int index = MSILRvaToSection(scope->sections, scope->header, scope, start, &section);
            Relocation *head = g_103fa16c[index].head;
            for (unsigned i = 0; i < entries; ++i) {
                Relocation *node = (Relocation *)getmem(8, sizeof(Relocation));
                node->next = head;
                node->offset = start + 4 * i - section->rva;
                node->fixup = 1;
                head = node;
            }
            g_103fa16c[index].head = head;
        }
    }

    TupleType integer(IntegerType, 8);
    tls_dca0 = integer.bits;
    tls_dcc4 = g_103e73cc;
    mod->language = IMetaExtractLanguage(scope);
    tls_129b0 = 1;
    IMetaEnumerateDefdMethods(scope, entry, count);
    MSILCreateGlobalVars(mod);
    tls_129b0 = 0;
    CloseHandle(mapping);
    CloseHandle(file);
    *syms = g_103fa164;
    scope->header = 0;
}
