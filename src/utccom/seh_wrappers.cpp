// SEH-wrapped COM methods of utccom.  These are thin wrappers that call through another
// interface, or a helper of the object reader, inside __try and return E_ABORT when ComExceptFilter
// reports an exception.  CC2::XCOFFObj::SzRefForIsym needs a whole-program build: link_name.cpp.
// build: /GS
#include <excpt.h>
#include <stddef.h>

struct _EXCEPTION_POINTERS;
int __fastcall ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
struct tagSYMBOL;
void __fastcall LtcgSkipContrib(unsigned long);
void __fastcall LtcgGetSymToken(tagSYMBOL *, unsigned __int64 *);
void *__fastcall LtcgGetNextCOFFSym(int, unsigned long *);
unsigned __int64 __fastcall CoffGetSymToken(void *);

struct ILinkDataRO { virtual void f(); };
struct ICOFFSymRO { virtual void f(); };

// The read-only symbol holds the read/write interface it delegates to at offset 4.
// SzFile is the eighth virtual of that interface (vtable slot 0x1c).
struct ICOFFSymRW {
    virtual long __stdcall QueryInterface();
    virtual long __stdcall AddRef();
    virtual long __stdcall Release();
    virtual long __stdcall CAuxSym();
    virtual long __stdcall ISection();
    virtual long __stdcall ISym(unsigned long *);
    virtual long __stdcall StorageClass();
    virtual long __stdcall SzFile(ILinkDataRO **);
    virtual long __stdcall f8();
    virtual long __stdcall f9();
    virtual long __stdcall f10();
    virtual long __stdcall f11();
    virtual long __stdcall f12();
    virtual long __stdcall f13();
    virtual long __stdcall f14();
    virtual long __stdcall f15();
    virtual long __stdcall FCOMSymbol(int *);   // slot 0x40
};

namespace CCOFF {
// The read-only table embeds a writer at offset 4.  Emitting the symbol table
// on that writer is its seventh virtual (vtable slot 0x18).
struct ISymTabWriter {
    virtual long __stdcall QueryInterface();
    virtual long __stdcall AddRef();
    virtual long __stdcall Release();
    virtual long __stdcall PbSym();
    virtual long __stdcall ISymNext();
    virtual long __stdcall NextCOFFSym(ICOFFSymRO *, unsigned long *);
    virtual long __stdcall EmitCOFFSymbolTable(unsigned char *, unsigned long);
};
struct XCOFFSymTabRW {
    virtual long __stdcall EmitCOFFSymbolTable(unsigned char *, unsigned long);
    virtual long __stdcall ISYMNextCOFFSymRW(ICOFFSymRW *, unsigned long *);
};
struct XCOFFSymTabRO {
    virtual long __stdcall EmitCOFFSymbolTable(unsigned char *, unsigned long);
    virtual long __stdcall ISYMNextCOFFSymRO(ICOFFSymRO *, unsigned long *);
    ISymTabWriter writer;
};
}

namespace CCOFFSym {
struct XCOFFSymRO {
    virtual long __stdcall FCOMSymbol(int *);
    virtual long __stdcall SzFile(ILinkDataRO **);
    ICOFFSymRW writable;
};
struct XCOFFSymRW {
    virtual long __stdcall SzFile(ILinkDataRO **);
};
}

// An auxiliary symbol record; which view applies depends on the symbol it follows.
#pragma pack(push, 1)
union AuxRecord {
    struct {
        unsigned char auxType;       // 0
        unsigned char tocid;         // 1
        unsigned long tokenDef;      // 2
    } token;
    struct {
        unsigned long tagIndex;      // 0
        unsigned short lineNo;       // 4
        unsigned short size;         // 6
        unsigned long newSymCrc;     // 8
    } sym;
};
#pragma pack(pop)
struct AuxEntry {
    char field_0[12];
    AuxRecord *record;               // 0xc
};

// Each COM interface is embedded in an owner that holds the backing record.
template<class Owner, class Interface>
inline Owner *owner(Interface *iface)
{
    return (Owner *)((char *)iface - offsetof(Owner, iface));
}

struct CCOFFAuxSym {
    struct XCOFFAuxSym {
        virtual long __stdcall Length(unsigned long *);
        virtual long __stdcall CLineNo(unsigned long *);
        virtual long __stdcall CRelocs(unsigned long *);
        virtual long __stdcall ImgAuxSym(unsigned char *);
        virtual long __stdcall AuxType(unsigned char *);
        virtual long __stdcall MiscLineNo(unsigned long *);
        virtual long __stdcall NewSymCrc(unsigned long *);
        virtual long __stdcall TkFile(unsigned long long *);
        virtual long __stdcall Tocid(unsigned char *);
        virtual long __stdcall TokenDef(unsigned long *);
    };
    AuxEntry *entry;
    unsigned field_4;
    XCOFFAuxSym iface;
};

namespace CCOFF {
struct XEnumContrib {
    virtual long __stdcall Skip(unsigned long);
};
}

struct CPublicSym {
    struct XPublicSym {
        virtual long __stdcall TkFile(unsigned long long *);
    };
    tagSYMBOL *symbol;
    unsigned field_4;
    XPublicSym iface;
};

// The end of the original's __try body is never reached: no code leaves it, and the filter follows at once. What the
// source had there (an assertion, perhaps) is not known; __assume(0) gives the same bytes.
// @ 0x10224460 exact
long CCOFF::XCOFFSymTabRW::EmitCOFFSymbolTable(unsigned char *, unsigned long)
{
    __try {
        __assume(0);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224410 exact
long CCOFF::XCOFFSymTabRO::EmitCOFFSymbolTable(unsigned char *buffer, unsigned long size)
{
    __try {
        ISymTabWriter *p = &writer;
        return p->EmitCOFFSymbolTable(buffer, size);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// The end of the original's __try body is never reached: no code leaves it, and the filter follows at once. What the
// source had there (an assertion, perhaps) is not known; __assume(0) gives the same bytes.
// @ 0x10224640 exact
long CCOFFAuxSym::XCOFFAuxSym::Length(unsigned long *)
{
    __try {
        __assume(0);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x102244d0 exact
long CCOFFSym::XCOFFSymRO::FCOMSymbol(int *result)
{
    __try {
        ICOFFSymRW *p = &writable;
        return p->FCOMSymbol(result);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224560 exact
long CCOFF::XCOFFSymTabRO::ISYMNextCOFFSymRO(ICOFFSymRO *sym, unsigned long *pindex)
{
    __try {
        ISymTabWriter *p = &writer;
        return p->NextCOFFSym(sym, pindex);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x102245b0 exact
long CCOFF::XCOFFSymTabRW::ISYMNextCOFFSymRW(ICOFFSymRW *sym, unsigned long *pindex)
{
    __try {
        sym->ISym(pindex);
        LtcgGetNextCOFFSym(1, pindex);
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10224bd0 exact
long CCOFFSym::XCOFFSymRO::SzFile(ILinkDataRO **name)
{
    __try {
        ICOFFSymRW *p = &writable;
        return p->SzFile(name);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224b10 exact
long CCOFF::XEnumContrib::Skip(unsigned long count)
{
    __try {
        LtcgSkipContrib(count);
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10224db0 exact
long CPublicSym::XPublicSym::TkFile(unsigned long long *token)
{
    CPublicSym *self = owner<CPublicSym>(this);
    __try {
        LtcgGetSymToken(self->symbol, token);
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10224230 exact
long CCOFFAuxSym::XCOFFAuxSym::AuxType(unsigned char *out)
{
    CCOFFAuxSym *self = owner<CCOFFAuxSym>(this);
    __try {
        *out = self->entry->record->token.auxType;
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10224740 exact
long CCOFFAuxSym::XCOFFAuxSym::NewSymCrc(unsigned long *out)
{
    CCOFFAuxSym *self = owner<CCOFFAuxSym>(this);
    __try {
        *out = self->entry->record->sym.newSymCrc;
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10224e10 exact
long CCOFFAuxSym::XCOFFAuxSym::Tocid(unsigned char *out)
{
    CCOFFAuxSym *self = owner<CCOFFAuxSym>(this);
    __try {
        *out = self->entry->record->token.tocid;
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10224e80 exact
long CCOFFAuxSym::XCOFFAuxSym::TokenDef(unsigned long *out)
{
    CCOFFAuxSym *self = owner<CCOFFAuxSym>(this);
    __try {
        *out = self->entry->record->token.tokenDef;
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// @ 0x102246d0 exact
long CCOFFAuxSym::XCOFFAuxSym::MiscLineNo(unsigned long *out)
{
    CCOFFAuxSym *self = owner<CCOFFAuxSym>(this);
    __try {
        *out = self->entry->record->sym.lineNo;
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10224d40 exact
long CCOFFAuxSym::XCOFFAuxSym::TkFile(unsigned long long *token)
{
    CCOFFAuxSym *self = owner<CCOFFAuxSym>(this);
    __try {
        *token = CoffGetSymToken(self->entry);
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}
