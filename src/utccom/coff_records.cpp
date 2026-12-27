// build: /GS
#include <excpt.h>
#include <stddef.h>
#include "coffobject.h"
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
int CoffGetAuxSymCount(void *);
void LtcgGetSymComdat(tagSYMBOL *, int *, unsigned char *);
unsigned long WriteReloc(tagCOFF_PHYSSECT *, unsigned long, char *);
int CoffCopySectionContent(void *, char *, unsigned);

// The owner is found before the __try in all of these: the original loads `this` before it stores the try level.
// @ 0x101ad320 forced 0,2,6,1/3,4,5
long __stdcall CCOFFAuxSym::XCOFFAuxSym::MiscTotalSize(unsigned long *out)
{
    CCOFFAuxSym *self = OWNER(CCOFFAuxSym, aux);
    __try {
        *out = self->record->aux->function.totalSize;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x101ad370 forced 0,2,6,1/3,4,5
long __stdcall CCOFFAuxSym::XCOFFAuxSym::TagIndex(unsigned long *out)
{
    CCOFFAuxSym *self = OWNER(CCOFFAuxSym, aux);
    __try {
        *out = self->record->aux->function.tagIndex;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x101961c0 forced 0,2,6,1/3,4,5
long __stdcall CCOFFAuxSym::XCOFFAuxSym::CheckSum(unsigned long *out)
{
    CCOFFAuxSym *self = OWNER(CCOFFAuxSym, aux);
    __try {
        *out = self->record->aux->section.checkSum;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10198060 forced 0,2,6,1/3,4,5
long __stdcall CCOFFAuxSym::XCOFFAuxSym::SelType(unsigned char *out)
{
    CCOFFAuxSym *self = OWNER(CCOFFAuxSym, aux);
    __try {
        *out = self->record->aux->section.selection;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10194d00 forced 0,1,3,5,9,2,4/6,7,8
long __stdcall CCOFFSym::XCOFFSymRW::SetISection(int section)
{
    CCOFFSym *self = OWNER(CCOFFSym, symbolRW);
    __try {
        tagCOFF_SYM *entry = self->record;
        // A switch gives the two decrements used to dispatch the section case.
        switch (entry->kind) {
        case tagCOFF_SYM::Section:
            entry->physical->index = section;
            break;
        default:
            entry->section = section;
        }
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x1018a580 forced 0,1,3,5,9,2,4/6,7,8
long __stdcall CCOFFSym::XCOFFSymRW::Type(unsigned short *out)
{
    CCOFFSym *self = OWNER(CCOFFSym, symbolRW);
    __try {
        tagCOFF_SYM *entry = self->record;
        *out = entry->kind > 2 ? entry->record->type : 0;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x1018a4a0 forced 0,2,6,1/3,4,5
long __stdcall CCOFFSym::XCOFFSymRW::CAuxSym(unsigned char *out)
{
    CCOFFSym *self = OWNER(CCOFFSym, symbolRW);
    __try {
        *out = (unsigned char)CoffGetAuxSymCount(self->record);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10199780 forced 0,2,6,1/3,4,5
long __stdcall CPublicSym::XPublicSym::FComdat(int *comdat, unsigned char *selection)
{
    CPublicSym *self = OWNER(CPublicSym, publicSym);
    __try {
        LtcgGetSymComdat(self->symbol, comdat, selection);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x1019b2d0 forced 0,2,6,1/3,4,5
long __stdcall CPublicSym::XPublicSym::ISym(unsigned __int64 *out)
{
    CPublicSym *self = OWNER(CPublicSym, publicSym);
    __try {
        *out = (int)self->symbol;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x100f5e30 forced 0,2,6,1/3,4,5
long __stdcall CObjectContrib::XObjectContrib::RgRelocsEx(unsigned char *buffer, unsigned long)
{
    CObjectContrib *self = OWNER(CObjectContrib, contribution);
    __try {
        WriteReloc(self->section, 0, (char *)buffer);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x100f5940 forced 0,2,6,1/3,4,5; conv ?CoffCopySectionContent@@YIHPAXPADI@Z dead=2
long __stdcall CObjectContrib::XObjectContrib::PbContents(unsigned char *buffer, unsigned long size,
                                                        unsigned long *written)
{
    CObjectContrib *self = OWNER(CObjectContrib, contribution);
    __try {
        *written = CoffCopySectionContent(self->section, (char *)buffer, size);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}
