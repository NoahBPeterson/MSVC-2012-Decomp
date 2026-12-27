// SEH-wrapped COM methods of utccom.  These are thin wrappers that call through another
// interface, or a helper of the object reader, inside __try and return E_ABORT when ComExceptFilter
// reports an exception.  CC2::XCOFFObj::SzRefForIsym needs a whole-program build: link_name.cpp.
// build: /GS
#include <excpt.h>
#include <stddef.h>
#include "coffobject.h"
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int __fastcall ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
void __fastcall LtcgSkipContrib(unsigned long);
void __fastcall LtcgGetSymToken(tagSYMBOL *, unsigned __int64 *);
void *__fastcall LtcgGetNextCOFFSym(int, unsigned long *);
unsigned __int64 __fastcall CoffGetSymToken(void *);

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
        XCOFFSymTabRW *p = &OWNER(CCOFF, tableRO)->tableRW;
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

// The linker keeps one copy of these three and Length.
long CCOFFAuxSym::XCOFFAuxSym::CLineNo(unsigned long *)
{
    __try {
        __assume(0);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

long CCOFFAuxSym::XCOFFAuxSym::CRelocs(unsigned long *)
{
    __try {
        __assume(0);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

long CCOFFAuxSym::XCOFFAuxSym::ImgAuxSym(unsigned char *)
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
        XCOFFSymRW *p = &OWNER(CCOFFSym, symbolRO)->symbolRW;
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
        XCOFFSymTabRW *p = &OWNER(CCOFF, tableRO)->tableRW;
        return p->ISYMNextCOFFSymRW((ICOFFSymRW *)sym, pindex);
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
        ((CCOFFSym::XCOFFSymRW *)sym)->ISym(pindex);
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
        XCOFFSymRW *p = &OWNER(CCOFFSym, symbolRO)->symbolRW;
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
long CPublicSym::XPublicSym::TkFile(unsigned __int64 *token)
{
    CPublicSym *self = OWNER(CPublicSym, publicSym);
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
    CCOFFAuxSym *self = OWNER(CCOFFAuxSym, aux);
    __try {
        *out = self->record->aux->token.auxType;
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
    CCOFFAuxSym *self = OWNER(CCOFFAuxSym, aux);
    __try {
        *out = self->record->aux->misc.crc;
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
    CCOFFAuxSym *self = OWNER(CCOFFAuxSym, aux);
    __try {
        *out = self->record->aux->token.reserved;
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
    CCOFFAuxSym *self = OWNER(CCOFFAuxSym, aux);
    __try {
        *out = self->record->aux->token.symbolTableIndex;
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
    CCOFFAuxSym *self = OWNER(CCOFFAuxSym, aux);
    __try {
        *out = self->record->aux->misc.lineNumber;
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
long CCOFFAuxSym::XCOFFAuxSym::TkFile(unsigned __int64 *token)
{
    CCOFFAuxSym *self = OWNER(CCOFFAuxSym, aux);
    __try {
        *token = CoffGetSymToken(self->record);
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}
