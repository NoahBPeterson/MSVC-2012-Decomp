#pragma once

// The objects that the compiler hands to the linker for whole-program optimisation. The linker sees them as COM
// interfaces only. Each class holds one small member per interface, whose only content is its table of functions, and
// the functions find their object by the member's offset (OWNER below).
//
// The interfaces' own declarations are not public: the functions of the interface classes, their types and their order
// are those of the tables in the DLL.

#include <stddef.h>

struct _GUID {
    unsigned long data1;
    unsigned short data2, data3;
    unsigned char data4[8];
};
struct IUnknown;
struct __declspec(uuid("63c3815f-9ffa-48cd-8b2b-472e795fba94")) ICOFFAuxSym;
struct __declspec(uuid("a9470bb0-911f-11d1-a712-0060083e8c78")) ICOFFObj;
struct __declspec(uuid("cbdfd0d1-b21f-11d1-a71b-0060083e8c78")) ICOFFSymRO;
struct __declspec(uuid("b966f266-47c9-42ee-bf73-e8b006231883")) ICOFFSymRW;
struct __declspec(uuid("cbdfd0d0-b21f-11d1-a71b-0060083e8c78")) ICOFFSymTabRO;
struct __declspec(uuid("6d2c4950-b788-11d1-a71b-0060083e8c78")) ICOFFSymTabRW;
struct __declspec(uuid("083de150-b461-11d1-a71b-0060083e8c78")) IEnumAuxSym;
struct __declspec(uuid("33640ad0-b2c6-11d1-a71b-0060083e8c78")) IEnumCOFFSymRO;
struct __declspec(uuid("01b3c322-b2fc-11d1-a71b-0060083e8c78")) IEnumCOFFSymRW;
struct __declspec(uuid("6ec1c970-911f-11d1-a712-0060083e8c78")) IEnumContrib;
struct __declspec(uuid("f086c023-b794-43df-a99d-e25fad972db2")) IEnumExternalFilenames;
struct __declspec(uuid("47bfade0-1ca7-4b72-83db-018c5a316b54")) IEnumExternalFilenames2;
struct __declspec(uuid("3bfa6690-9113-11d1-a712-0060083e8c78")) IEnumPublics;
struct __declspec(uuid("0ce9b320-ae0f-11d1-a719-0060083e8c78")) ILinkDataRO;
struct __declspec(uuid("db97c491-ae41-11d1-a719-0060083e8c78")) ILinkDataRW;
struct __declspec(uuid("df2f6a78-24d1-4a62-b478-20f045764d1a")) ILinkError2;
struct __declspec(uuid("a461e470-911e-11d1-a712-0060083e8c78")) IObjectContrib;
struct __declspec(uuid("f50e9475-9cf9-4cb2-b082-a1b18461128e")) IObjFile2;
struct __declspec(uuid("0737f2d8-976c-4a67-a950-456cc5a65db4")) IObjHandler6;
struct __declspec(uuid("18851ad0-910f-11d1-a712-0060083e8c78")) IPublicSym;

struct tagMOD;
struct tagSYMBOL;
struct tagCOFF_PHYSSECT;
struct tagCOFF_SYM;

// Freed objects of each class, kept for the next one.
struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];
enum RecycledClass {
    RecycledCOFF, RecycledObjectContrib, RecycledCOFFSym, RecycledCOFFAuxSym, RecycledPublicSym,
    RecycledEnumExternalFilenames, RecycledLinkData, RecycledLinkError
};
extern "C" __declspec(dllimport) void *__cdecl malloc(unsigned);
__forceinline void *NewRecycled(RecycledClass kind, unsigned size)
{
    tagRECYCLEDATA &cache = RecycleData[kind];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(size);
}
// `new (InPlace) T` for the places where the original has the allocation expanded in place. The functions
// T::operator new are in com_interfaces.cpp.
enum InPlaceTag { InPlace };

enum __MIDL___MIDL_itf_objint_0000_0000_0001;       // what kind of symbol a public one is
enum __MIDL___MIDL_itf_objint_0000_0000_0002 { IlObject = 0, MsilModule = 2 };
enum __MIDL___MIDL_itf_objint_0000_0000_0004;       // what kind of file an external name is
enum __MIDL___MIDL_itf_objint_0000_0022_0001 { kMessage = 2, kWarning, kError, kFatal };
typedef __MIDL___MIDL_itf_objint_0000_0000_0001 PublicSymKind;
typedef __MIDL___MIDL_itf_objint_0000_0000_0002 FileKind;
typedef __MIDL___MIDL_itf_objint_0000_0000_0004 FilenameKind;
typedef __MIDL___MIDL_itf_objint_0000_0022_0001 ErrorKind;

// What every interface starts with.
#define IUNKNOWN_METHODS                                                        \
    virtual long __stdcall QueryInterface(const _GUID &, void **);             \
    virtual unsigned long __stdcall AddRef();                                  \
    virtual unsigned long __stdcall Release();

// The object that an interface's function belongs to.
#define OWNER(type, member) ((type *)((char *)this - offsetof(type, member)))

// Which interfaces a class has, and where: ExternalQueryInterface looks here. The first is the one that stands for the
// object itself (IUnknown).
struct tagINTERFACEENTRY {
    const _GUID *iid;
    unsigned offset;
};
extern const tagINTERFACEENTRY _CC2_interfaceEntries[], _CCOFF_interfaceEntries[], _CCOFFSym_interfaceEntries[],
    _CCOFFAuxSym_interfaceEntries[], _CObjectContrib_interfaceEntries[], _CPublicSym_interfaceEntries[],
    _CLinkData_interfaceEntries[], _CEnumExternalFilenames_interfaceEntries[], _CLinkError_interfaceEntries[];

struct ILinkDataRO {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetDataPointer(unsigned char **, int *) = 0;
};

// The object files of the program, from the linker's side: IObjHandler6 takes them in and starts the code generation,
// IObjFile2 stands for one of them, ICOFFObj for the object made of them all.
struct CCOFF;
struct CC2 {
    tagMOD *module;                     // the one read last
    CCOFF *coff;
    IObjFile2 *file2;                   // the interface handed out for every object
    long references;

    struct XObjFile2 {
        IUNKNOWN_METHODS
        virtual long __stdcall Characteristics(unsigned long *);
        virtual long __stdcall CloseCache(int);
        virtual long __stdcall EnumPublics(IEnumPublics **, unsigned __int64);
        virtual long __stdcall FNative(int *);
        virtual long __stdcall Machine(unsigned short *);
        virtual long __stdcall PbDirectives(ILinkDataRO **);
        virtual long __stdcall EnumExternalFilenames(IEnumExternalFilenames **);
        virtual long __stdcall CContrib(unsigned long *);
    } file;

    // Two functions are called Init. The compiler puts functions of one name side by side in the table, unless they come
    // from different classes: the second one belongs to a later version of the interface.
    struct __declspec(novtable) ObjHandlerBase {
        IUNKNOWN_METHODS
        virtual long __stdcall CodeGen(int, unsigned short **, ILinkDataRO *, ILinkDataRO **) = 0;
        virtual long __stdcall Init(IUnknown *, int, int, unsigned short **) = 0;
        virtual long __stdcall IObjFileForFile(unsigned short *, unsigned short, unsigned long, unsigned long,
                                               unsigned __int64, FileKind, IObjFile2 **) = 0;
        virtual long __stdcall OnCtrlC() = 0;
        virtual long __stdcall LoadPchObject(unsigned short *, unsigned long, unsigned long) = 0;
        virtual long __stdcall CodeGen2(int, unsigned short **, ILinkDataRO *, ILinkDataRO *, ILinkDataRO **) = 0;
    };
    struct XObjHandler6 : ObjHandlerBase {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual unsigned long __stdcall Release();
        virtual long __stdcall CodeGen(int, unsigned short **, ILinkDataRO *, ILinkDataRO **);
        virtual long __stdcall Init(IUnknown *, int, int, unsigned short **);
        virtual long __stdcall IObjFileForFile(unsigned short *, unsigned short, unsigned long, unsigned long,
                                               unsigned __int64, FileKind, IObjFile2 **);
        virtual long __stdcall OnCtrlC();
        virtual long __stdcall LoadPchObject(unsigned short *, unsigned long, unsigned long);
        virtual long __stdcall CodeGen2(int, unsigned short **, ILinkDataRO *, ILinkDataRO *, ILinkDataRO **);
        virtual long __stdcall RequestPchSymbol(unsigned short *, unsigned long, unsigned long, FileKind,
                                                ILinkDataRO **);
        virtual long __stdcall Init(IUnknown *, int, int, int, unsigned short **);
        virtual long __stdcall IObjFileForFile2(unsigned short *, unsigned short, unsigned long, unsigned long,
                                                unsigned __int64, FileKind, IObjFile2 **, unsigned long *);
        virtual long __stdcall CodeGen3(int, unsigned short **, ILinkDataRO *, ILinkDataRO *, ILinkDataRO **,
                                        ILinkDataRO **);
        virtual long __stdcall CodeGenCore(int, unsigned short **, ILinkDataRO *, ILinkDataRO **, ILinkDataRO **);
    } handler;

    struct XEnumPublics {
        IUNKNOWN_METHODS
        virtual long __stdcall Next(unsigned long, IPublicSym **, unsigned long *);
        virtual long __stdcall Skip(unsigned long);
        virtual long __stdcall Reset();
        virtual long __stdcall Clone(IEnumPublics **);
    } publics;

    struct XCOFFObj {
        IUNKNOWN_METHODS
        virtual long __stdcall BeginOptCaching();
        virtual long __stdcall CContrib(unsigned long *);
        virtual long __stdcall Close(int);
        virtual long __stdcall COFFTimeStamp(unsigned long *);
        virtual long __stdcall CSymbols(unsigned long *);
        virtual long __stdcall EndOptCaching();
        virtual long __stdcall EnumContrib(IEnumContrib **);
        virtual long __stdcall GetContribForISec(unsigned long, IObjectContrib **);
        virtual long __stdcall FImportObj(int *);
        virtual long __stdcall GetStringTable(ILinkDataRO **);
        virtual long __stdcall GetSymbolTableRO(ICOFFSymTabRO **);
        virtual long __stdcall GetSymbolTableRW(ICOFFSymTabRW **);
        virtual long __stdcall ObjtkFromSzSymbol(ILinkDataRO *, unsigned __int64 *);
        virtual long __stdcall TimeStamp(unsigned long *);
        virtual long __stdcall SzRefForIsym(unsigned __int64, ILinkDataRO **);
    } object;

    __forceinline CC2() { module = 0; references = 0; coff = 0; file2 = 0; }
    ~CC2();
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned long ExternalRelease();
};

// The sections and symbols of the object that the code generation makes.
struct CCOFF {
    long references;

    struct XEnumContrib {
        IUNKNOWN_METHODS
        virtual long __stdcall Next(unsigned long, IObjectContrib **, unsigned long *);
        virtual long __stdcall Skip(unsigned long);
        virtual long __stdcall Reset();
        virtual long __stdcall Clone(IEnumContrib **);
    } contributions;

    struct XEnumCOFFSymRO {
        IUNKNOWN_METHODS
        virtual long __stdcall Next(unsigned long, ICOFFSymRO **, unsigned long *);
        virtual long __stdcall Skip(unsigned long);
        virtual long __stdcall Reset();
        virtual long __stdcall Clone(IEnumCOFFSymRO **);
    } symbolsRO;

    struct XEnumCOFFSymRW {
        IUNKNOWN_METHODS
        virtual long __stdcall Next(unsigned long, ICOFFSymRW **, unsigned long *);
        virtual long __stdcall Skip(unsigned long);
        virtual long __stdcall Reset();
        virtual long __stdcall Clone(IEnumCOFFSymRW **);
    } symbolsRW;

    struct XCOFFSymTabRO {
        IUNKNOWN_METHODS
        virtual long __stdcall CSymbols(unsigned long *);
        virtual long __stdcall GetCOFFSymRO(unsigned long, ICOFFSymRO **);
        virtual long __stdcall ISYMNextCOFFSymRO(ICOFFSymRO *, unsigned long *);
        virtual long __stdcall EmitCOFFSymbolTable(unsigned char *, unsigned long);
        virtual long __stdcall EnumCOFFSymRO(IEnumCOFFSymRO **);
    } tableRO;

    struct XCOFFSymTabRW {
        IUNKNOWN_METHODS
        virtual long __stdcall CSymbols(unsigned long *);
        virtual long __stdcall GetCOFFSymRW(unsigned long, ICOFFSymRW **);
        virtual long __stdcall ISYMNextCOFFSymRW(ICOFFSymRW *, unsigned long *);
        virtual long __stdcall EmitCOFFSymbolTable(unsigned char *, unsigned long);
        virtual long __stdcall EnumCOFFSymRW(IEnumCOFFSymRW **);
    } tableRW;

    __forceinline CCOFF() { references = 1; }
    static void *operator new(unsigned);
    static void operator delete(void *);
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned long ExternalRelease();
};

// One symbol.
struct CCOFFSym {
    tagCOFF_SYM *record;
    unsigned long index;
    int field_8;
    long references;

    struct XEnumAuxSym {
        IUNKNOWN_METHODS
        virtual long __stdcall Next(unsigned long, ICOFFAuxSym **, unsigned long *);
        virtual long __stdcall Skip(unsigned long);
        virtual long __stdcall Reset();
        virtual long __stdcall Clone(IEnumAuxSym **);
    } auxSyms;

    struct XCOFFSymRO {
        IUNKNOWN_METHODS
        virtual long __stdcall CAuxSym(unsigned char *);
        virtual long __stdcall ISection(int *);
        virtual long __stdcall ISym(unsigned long *);
        virtual long __stdcall StorageClass(unsigned char *);
        virtual long __stdcall SzFile(ILinkDataRO **);
        virtual long __stdcall SzName(ILinkDataRO **);
        virtual long __stdcall TkFile(unsigned __int64 *);
        virtual long __stdcall Type(unsigned short *);
        virtual long __stdcall Value(unsigned long *);
        virtual long __stdcall EnumAuxSym(IEnumAuxSym **);
        virtual long __stdcall FCOMSymbol(int *);
    } symbolRO;

    struct XCOFFSymRW {
        IUNKNOWN_METHODS
        virtual long __stdcall CAuxSym(unsigned char *);
        virtual long __stdcall ISection(int *);
        virtual long __stdcall ISym(unsigned long *);
        virtual long __stdcall StorageClass(unsigned char *);
        virtual long __stdcall SzFile(ILinkDataRO **);
        virtual long __stdcall SzName(ILinkDataRO **);
        virtual long __stdcall TkFile(unsigned __int64 *);
        virtual long __stdcall Type(unsigned short *);
        virtual long __stdcall Value(unsigned long *);
        virtual long __stdcall EnumAuxSym(IEnumAuxSym **);
        virtual long __stdcall SetISection(int);
        virtual long __stdcall SetType(unsigned short);
        virtual long __stdcall SetValue(unsigned long);
        virtual long __stdcall FCOMSymbol(int *);
    } symbolRW;

    __forceinline CCOFFSym() { references = 0; field_8 = 0; }
    static void *operator new(unsigned);
    static __forceinline void *operator new(unsigned size, InPlaceTag) { return NewRecycled(RecycledCOFFSym, size); }
    static void operator delete(void *);
    int ExternalQueryInterface(const _GUID *, void **);
};

// A symbol's further records in the symbol table.
struct CCOFFAuxSym {
    tagCOFF_SYM *record;
    long references;

    struct XCOFFAuxSym {
        IUNKNOWN_METHODS
        virtual long __stdcall TkFile(unsigned __int64 *);
        virtual long __stdcall Length(unsigned long *);
        virtual long __stdcall CLineNo(unsigned long *);
        virtual long __stdcall CRelocs(unsigned long *);
        virtual long __stdcall ImgAuxSym(unsigned char *);
        virtual long __stdcall CheckSum(unsigned long *);
        virtual long __stdcall ISection(int *);
        virtual long __stdcall SelType(unsigned char *);
        virtual long __stdcall TagIndex(unsigned long *);
        virtual long __stdcall MiscLineNo(unsigned long *);
        virtual long __stdcall MiscSize(unsigned long *);
        virtual long __stdcall MiscTotalSize(unsigned long *);
        virtual long __stdcall FcnPLineNo(unsigned long *);
        virtual long __stdcall FcnPNextFcn(unsigned long *);
        virtual long __stdcall AryDim(unsigned long *, unsigned long);
        virtual long __stdcall NewSymCrc(unsigned long *);
        virtual long __stdcall AuxType(unsigned char *);
        virtual long __stdcall Tocid(unsigned char *);
        virtual long __stdcall TokenDef(unsigned long *);
    } aux;

    __forceinline CCOFFAuxSym() { references = 0; }
    static __forceinline void *operator new(unsigned size, InPlaceTag) { return NewRecycled(RecycledCOFFAuxSym, size); }
    int ExternalQueryInterface(const _GUID *, void **);
};

// One section.
struct CObjectContrib {
    tagCOFF_PHYSSECT *section;
    long references;

    struct XObjectContrib {
        IUNKNOWN_METHODS
        virtual long __stdcall CbContents(unsigned long *);
        virtual long __stdcall Characteristics(unsigned long *);
        virtual long __stdcall CLineNo(unsigned long *);
        virtual long __stdcall CRelocs(unsigned long *);
        virtual long __stdcall ISection(unsigned long *);
        virtual long __stdcall PbContents(unsigned char *, unsigned long, unsigned long *);
        virtual long __stdcall PbContentsRO(ILinkDataRO **);
        virtual long __stdcall PbContentsRW(ILinkDataRW **);
        virtual long __stdcall RgLineNo(ILinkDataRO **);
        virtual long __stdcall RgRelocs(ILinkDataRO **);
        virtual long __stdcall RgRelocsEx(unsigned char *, unsigned long);
        virtual long __stdcall SzSectionName(ILinkDataRO **);
        virtual long __stdcall TkFile(unsigned __int64 *);
        virtual long __stdcall VirtualAddress(unsigned long *);
    } contribution;

    __forceinline CObjectContrib() { references = 0; }
    static void *operator new(unsigned);
    static __forceinline void *operator new(unsigned size, InPlaceTag) { return NewRecycled(RecycledObjectContrib, size); }
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CPublicSym {
    tagSYMBOL *symbol;
    long references;

    struct XPublicSym {
        IUNKNOWN_METHODS
        virtual long __stdcall FComdat(int *, unsigned char *);
        virtual long __stdcall ISym(unsigned __int64 *);
        virtual long __stdcall TkFile(unsigned __int64 *);
        virtual long __stdcall SzName(ILinkDataRO **);
        virtual long __stdcall SymType(PublicSymKind *);
        virtual long __stdcall SzNameDefaultSym(ILinkDataRO **);
    } publicSym;

    __forceinline CPublicSym() { symbol = 0; references = 0; }
    static void *operator new(unsigned);
    static void operator delete(void *);
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned long ExternalRelease();
};

// A piece of memory: a name, a list of tokens, the contents of a section.
struct CLinkData {
    unsigned char *data;
    int size;
    int ownsData;                       // the destructor frees it
    int mode;
    long references;

    struct XLinkDataRO {
        IUNKNOWN_METHODS
        virtual long __stdcall GetDataPointer(unsigned char **, int *);
    } dataRO;

    struct XLinkDataRW {
        IUNKNOWN_METHODS
        virtual long __stdcall GetDataPointer(unsigned char **, int *);
    } dataRW;

    __forceinline CLinkData() { references = 0; data = 0; ownsData = 0; mode = 0; }
    ~CLinkData();
    static void *operator new(unsigned);
    static __forceinline void *operator new(unsigned size, InPlaceTag) { return NewRecycled(RecycledLinkData, size); }
    static void operator delete(void *);
    void *AllocBuffer(int);
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned long ExternalRelease();
};

// The files that the program reads besides the objects, one name after the other in one buffer.
struct CEnumExternalFilenames {
    unsigned short *buffer;
    int ownsBuffer;                     // the destructor frees it
    int length;
    int position;
    long references;

    struct XEnumExternalFilenames {
        IUNKNOWN_METHODS
        virtual long __stdcall Next(unsigned long, unsigned short **, unsigned long *);
        virtual long __stdcall Skip(unsigned long);
        virtual long __stdcall Reset();
        virtual long __stdcall Clone(IEnumExternalFilenames **);
    } names;

    struct XEnumExternalFilenames2 {
        IUNKNOWN_METHODS
        virtual long __stdcall Next(unsigned long, FilenameKind *, unsigned short **, unsigned long *);
        virtual long __stdcall Skip(unsigned long);
        virtual long __stdcall Reset();
        virtual long __stdcall Clone(IEnumExternalFilenames **);
    } names2;

    __forceinline CEnumExternalFilenames() { ownsBuffer = 0; buffer = 0; position = 0; length = 0; references = 0; }
    ~CEnumExternalFilenames();
    static void *operator new(unsigned);
    static void operator delete(void *);
    void *AllocBuffer(int);
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned long ExternalRelease();
};

// An error of the compiler that the linker prints.
struct CLinkError {
    ErrorKind kind;
    unsigned __int64 address, size;
    unsigned short *text;
    int field_1c;
    int valid;                          // Set has been called
    long references;

    struct XLinkError2 {
        IUNKNOWN_METHODS
        virtual long __stdcall ErrorType(ErrorKind *);
        virtual long __stdcall Objtk1(unsigned __int64 *);
        virtual long __stdcall Objtk2(unsigned __int64 *);
        virtual long __stdcall Sz(unsigned short **);
        virtual long __stdcall DwInfo(unsigned long *);
    } error;

    __forceinline CLinkError() { references = 0; valid = 0; text = 0; }
    static void *operator new(unsigned);
    static void operator delete(void *);
    void Set(ErrorKind, unsigned __int64, unsigned __int64, unsigned short *, unsigned long);
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned long ExternalRelease();
};
#undef IUNKNOWN_METHODS

// In a file built with `// build: ltcg` the link changes how a function takes its arguments when it sees every call.
// The functions of an interface are called from outside, which it only knows when the interface's table is in the file:
// `template void EmitTables<T>(void *);` puts it there.
#ifndef __PLACEMENT_NEW_INLINE              // as in the compiler's own <new>
#define __PLACEMENT_NEW_INLINE
inline void *__cdecl operator new(unsigned, void *place) { return place; }
inline void __cdecl operator delete(void *, void *) { }
#endif
template<class T> void EmitTables(void *place) { ::new (place) T; }
