// build: /GS
#include <excpt.h>
#include <stddef.h>
#include "coffobject.h"
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);

struct tagMOD {
    char field_0[0x2d8];
    unsigned __int64 fileToken;
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
};

// @ 0x10187cf0 forced 0,1,2,5,7,11,3,4,6/8,9,10
long __stdcall CCOFFSym::XCOFFSymRW::StorageClass(unsigned char *out)
{
    CCOFFSym *self = OWNER(CCOFFSym, symbolRW);
    __try {
        tagCOFF_SYM *entry = self->record;
        unsigned char storage;
        switch (entry->kind) {
        case tagCOFF_SYM::File: storage = 0x67; break;
        case tagCOFF_SYM::Section: storage = 3; break;
        default: storage = entry->record->storageClass;
        }
        *out = storage;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x10188780 forced 0,1,2,5,7,11,3,4,6/8,9,10
long __stdcall CCOFFSym::XCOFFSymRW::ISection(int *out)
{
    CCOFFSym *self = OWNER(CCOFFSym, symbolRW);
    __try {
        tagCOFF_SYM *entry = self->record;
        int section;
        switch (entry->kind) {
        case tagCOFF_SYM::File: section = -2; break;
        case tagCOFF_SYM::Section: section = entry->physical->index; break;
        default: section = entry->section;
        }
        *out = section;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x1018a260 forced 0,1,2,5,7,11,3,4,6/8,9,10
long __stdcall CCOFFSym::XCOFFSymRW::Value(unsigned long *out)
{
    CCOFFSym *self = OWNER(CCOFFSym, symbolRW);
    __try {
        tagCOFF_SYM *entry = self->record;
        unsigned long value;
        switch (entry->kind) {
        case tagCOFF_SYM::File: value = entry->file->value; break;
        case tagCOFF_SYM::Section: value = entry->physical->symbolValue; break;
        default: value = entry->record->value;
        }
        *out = value;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x10193c10 forced 0,1,2,5,7,11,3,4,6/8,9,10
long __stdcall CCOFFSym::XCOFFSymRW::SetValue(unsigned long value)
{
    CCOFFSym *self = OWNER(CCOFFSym, symbolRW);
    __try {
        tagCOFF_SYM *entry = self->record;
        switch (entry->kind) {
        case tagCOFF_SYM::File: entry->file->value = value; break;
        case tagCOFF_SYM::Section: entry->physical->symbolValue = value; break;
        default: entry->record->value = value;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x10189de0 forced 0,1,2,4,6,10,3,5/7,8,9
long __stdcall CCOFFSym::XCOFFSymRW::TkFile(unsigned __int64 *out)
{
    CCOFFSym *self = OWNER(CCOFFSym, symbolRW);
    __try {
        tagSYMBOL *symbol = self->record->symbol;
        *out = symbol && symbol->module ? symbol->module->fileToken : 0;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

struct IEnumContrib {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall Next(unsigned long, void **, unsigned long *) = 0;
    virtual long __stdcall Skip(unsigned long) = 0;
    virtual long __stdcall Reset() = 0;
};
// @ 0x100f74a0 forced 0,2,6,1/3,4,5
long __stdcall CC2::XCOFFObj::GetSymbolTableRO(ICOFFSymTabRO **out)
{
    CC2 *self = OWNER(CC2, object);
    __try {
        self->coff->ExternalQueryInterface(&__uuidof(ICOFFSymTabRO), (void **)out);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x100f73b0 forced 0,2,6,1/3,4,5
long __stdcall CC2::XCOFFObj::EnumContrib(IEnumContrib **out)
{
    CC2 *self = OWNER(CC2, object);
    __try {
        self->coff->ExternalQueryInterface(&__uuidof(IEnumContrib), (void **)out);
        (*out)->Reset();
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
