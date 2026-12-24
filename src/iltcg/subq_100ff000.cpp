// LTCG object-file IL import (iltcg.obj): map the object a /GL module came from and walk its sections;
// the ".cil$" ones hold the IL. 2005: MSVC-2005-Decomp/c2/iltcg.c IltcgInit.
// build: ltcg /EHs-c-

struct tagMOD;
struct tagOBJMAPLIST;

namespace objf {
class Section;
class ObjectCode;
class SectionEnum;
}

template<class T> class RefPtr {
    T *p;
    void Release();
public:
    RefPtr() : p(0) {}
    ~RefPtr() { Release(); }
    T *operator->() const { return p; }
    T **operator&() { return &p; }
};

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> g_fLowMemForFileMapping;
extern AccessControlled<int, ValidateNoWorkerWrite> g_fRetryOnFileMapFailure;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> ILMapThreshold;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> AllocationGranularity;

namespace objf {
class Section {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
};
class ObjectCode {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual int GetSectionCount();                  // 0x2c
    virtual void slot12();
    virtual void GetSectionEnum(SectionEnum **);    // 0x34
    static __declspec(dllimport) bool __cdecl FCreateFromBytesW(
        RefPtr<ObjectCode> &, unsigned long, unsigned char *, unsigned long,
        const unsigned short *, const unsigned short *, unsigned long, unsigned long);
};
class SectionEnum {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void Next();                            // 0x08
    virtual void Current(Section **);               // 0x0c
};
}

struct tagOBJMAPLIST {
    char field_0[0x4c];
    unsigned sizes[8], offsets[8];
};

struct ModuleEntry {
    int value;                                      // +0
    int field_4;
    int field_8;
};
struct tagMOD {
    char field_0[0x230];
    int base;                                       // 0x230
    int offsets[7];                                 // 0x234
    char field_250[0x10];
    ModuleEntry entries[8];                         // 0x260
};
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;                                 // 0x850
};
__declspec(thread) ThreadState tls_0;

void *LtcgMapFile(unsigned short *, unsigned long, unsigned long, unsigned *, int);
tagOBJMAPLIST *LtcgNewObj(tagMOD *);
unsigned long UtcCOMGetCilObjHeaderSize(char *);
void IltcgProcessSection(RefPtr<objf::Section> &, tagOBJMAPLIST *, unsigned char *);
extern "C" __declspec(dllimport) void *__stdcall CreateFileW(const unsigned short *, unsigned long,
                                                           unsigned long, void *, unsigned long,
                                                           unsigned long, void *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(void *, unsigned long *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

// name: the file; start, size: where the module's object stands in it. The whole file is mapped when it is small enough,
// and the part from the allocation boundary before `start` otherwise, or when mapping the whole of it failed.
// @ 0x100ff000 forced 0,2,8,9,10,12,15,17,19,20,21,23,24,25,26,1,16,18,22/3,4,5,6,7,11,13,14; reg name ecx; reg _size$1 eax
void IltcgInit(unsigned short *name, unsigned long start, unsigned long size)
{
    RefPtr<objf::ObjectCode> code;
    RefPtr<objf::Section> section;
    int whole = 1;

    if (g_fLowMemForFileMapping.value) {
        whole = 0;
    } else if (start) {
        unsigned fileSize = 0;
        void *file = CreateFileW(name, 0x80000000, 1, 0, 3, 0, 0);
        if (file != (void *)-1) {
            unsigned long high;
            unsigned low = GetFileSize(file, &high);
            if (low != -1)
                fileSize = low;
            CloseHandle(file);
        }
        if (ILMapThreshold.value / 2 < fileSize)
            whole = 0;
    }

    unsigned skipped = size;        // from the start of the mapped part to the object; the first value is never used
    unsigned mappedSize;
    unsigned char *map;
    for (;;) {
        if (whole) {
            g_fRetryOnFileMapFailure.value = 1;
            map = (unsigned char *)LtcgMapFile(name, 0, 0, &mappedSize, 0);
            g_fRetryOnFileMapFailure.value = 0;
        } else {
            skipped = start % AllocationGranularity.value;
            map = (unsigned char *)LtcgMapFile(name, start - skipped, size + skipped, &mappedSize, 0);
        }
        if (map || !whole)
            break;
        whole = 0;
    }

    unsigned headerSize = UtcCOMGetCilObjHeaderSize((char *)map + (whole ? start : skipped));
    size -= headerSize;
    tagOBJMAPLIST *object = LtcgNewObj(tls_0.module);
    objf::ObjectCode::FCreateFromBytesW(code, 0xc13, map, mappedSize, name, 0, headerSize + (whole ? start : skipped),
                                        size);
    int count = code->GetSectionCount();
    objf::SectionEnum *sections;
    code->GetSectionEnum(&sections);
    for (int i = 0; i < count; i++) {
        sections->Next();
        sections->Current(&section);
        unsigned unmapped;          // what stands in the file before the mapped part
        if (whole)
            unmapped = 0;
        else
            unmapped = start - skipped;
        IltcgProcessSection(section, object, map - unmapped);
    }
    sections->slot0();
    if (whole) {
        tagMOD *module = tls_0.module;
        module->offsets[0] = module->entries[0].value - module->base;
        module->offsets[1] = module->entries[1].value - module->base;
        module->offsets[2] = module->entries[2].value - module->base;
        module->offsets[3] = module->entries[3].value - module->base;
        module->offsets[4] = module->entries[4].value - module->base;
        module->offsets[5] = module->entries[5].value - module->base;
        module->offsets[6] = module->entries[6].value - module->base;
    }
}
