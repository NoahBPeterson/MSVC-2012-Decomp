// build: /Zc:wchar_t-
// Other MSIL helpers: metadata, stack fixups and label tables.
#include "tuple.h"
#include "wvm_opcodes.h"
#include "context.h"

struct tagCORSIG;
struct tagLABELOFFSETLIST;
struct tagCILMETASCOPE;

// IMAGE_SECTION_HEADER.
struct SectionHeader {
    char name[8];
    unsigned virtualSize, rva, rawSize, rawOffset;
    char field_18[0xc];
    unsigned characteristics;
};
struct tagCILMETASCOPE {
    void *image, *header;
    SectionHeader *sections;
};
struct RvaMapEntry {
    void *relocations;
    unsigned rva, rawOffset, rawSize, virtualSize;
    char *name;
    unsigned characteristics;
    int field_1c;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct RVAMapStruct;
extern AccessControlled<RVAMapStruct *, ValidateNoWorkerWrite> g_103fa16c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103fa170;                                // the number of entries: one for each section
char *getmem(unsigned pool, unsigned size);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char *, unsigned, const char *);
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)

// @ 0x101fe370 forced counts entry=1000 bi@1.0=0:0:0 fill; speed off
void MSILInitRvaMapElem(tagCILMETASCOPE *scope)
{
    SectionHeader *sections = scope->sections;
    for (int i = 0; i < g_103fa170.value; ++i) {
        ((RvaMapEntry *)g_103fa16c.value)[i].rva = sections[i].rva;
        ((RvaMapEntry *)g_103fa16c.value)[i].rawOffset = sections[i].rawOffset;
        ((RvaMapEntry *)g_103fa16c.value)[i].rawSize = sections[i].rawSize;
        ((RvaMapEntry *)g_103fa16c.value)[i].virtualSize = sections[i].virtualSize;
        char *name = sections[i].name;
        unsigned size = strlen(name) + 1;
        RvaMapEntry *map = ((RvaMapEntry *)g_103fa16c.value);
        map[i].name = getmem(4, size);
        strcpy_s(((RvaMapEntry *)g_103fa16c.value)[i].name, size, name);
        ((RvaMapEntry *)g_103fa16c.value)[i].characteristics = sections[i].characteristics;
    }
}

typedef Tuple *(__fastcall *OperandReader)(tagCILMETASCOPE *, unsigned char **, unsigned *);
extern const OperandReader g_100211c8[];
extern const unsigned g_100217e0[225];
extern const unsigned g_10021758[33];
void assert(const unsigned short *, int);
tagLABELOFFSETLIST *MSILAddLabelOffset(tagLABELOFFSETLIST *, unsigned, tagFUNC *);

// @ 0x101fa440 forced frame align pad; swap 39
tagLABELOFFSETLIST *__fastcall MSILBuildLabelOffsetList(tagCILMETASCOPE *scope, tagFUNC *func,
                                                      unsigned char *p, unsigned count)
{
    tlsContext.noConsts = 1;
    unsigned offset = 0;
    tagLABELOFFSETLIST *labels = 0;
    while (count) {
        unsigned before = count;
        --count;
        unsigned op = *p++;
        if (op == 0xfe) {
            --count;
            op = *p++;
            if (op >= 0x21) {
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x7ee);
                __assume(0);
            }
            op = g_10021758[op];
        } else {
            op = g_100217e0[op];
        }
        if (op == 0x5bb) {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x7f4);
            __assume(0);
        }

        switch (op) {
        case 0x627: case 0x628: case 0x629: case 0x62a: case 0x62b:
        case 0x62c: case 0x62d: case 0x62e: case 0x62f: case 0x630:
        case 0x631: case 0x632: case 0x633: case 0x6ae: {
            int delta = *(int *)p;
            p += 4;
            count -= 4;
            labels = MSILAddLabelOffset(labels, offset + (before - count) + delta, func);
            break;
        }
        case 0x634: case 0x635: case 0x636: case 0x637: case 0x638:
        case 0x63a: case 0x63b: case 0x63c: case 0x63d: case 0x63e:
        case 0x63f: case 0x640: case 0x641: case 0x6af: {
            int delta = (signed char)*p++;
            --count;
            labels = MSILAddLabelOffset(labels, offset + (before - count) + delta, func);
            break;
        }
        case 0x66e: {
            unsigned n = *(unsigned *)p;
            count -= 4;
            p += 4;
            unsigned base = offset + (before - count) + 4 * n;
            for (; n; --n) {
                int delta = *(int *)p;
                count -= 4;
                p += 4;
                labels = MSILAddLabelOffset(labels, delta + base, func);
            }
            break;
        }
        default:
            if (g_100211c8[op - WVM_FIRSTWVM])
                g_100211c8[op - WVM_FIRSTWVM](scope, &p, &count);
            break;
        }
        offset += before - count;
    }
    tlsContext.noConsts = 0;
    return labels;
}
