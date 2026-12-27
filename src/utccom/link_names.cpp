// Interface functions that hand out a name of the linked program as an object of its own.
// build: ltcg /Ob1 /EHs-c- /GS
#include <excpt.h>
#include <stddef.h>
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
int CoffGetSymName(void *, char **);
int CoffCopySymName(void *, char *, int);
void LtcgGetSymDefaultName(tagSYMBOL *, void *);

void *CLinkData::operator new(unsigned size) { return NewRecycled(RecycledLinkData, size); }

// The whole-program link must see the tables of these interfaces, to leave their functions the stdcall convention.
template void EmitTables<CPublicSym>(void *);
template void EmitTables<CCOFFSym>(void *);

// @ 0x100f5ba0 forced 0,1,3,4,6,8,9,11,13,17,10,5,7,12/2,14,15,16; conv ?CoffCopySymName@@YIHPAXPADH@Z dead=2
long __stdcall CCOFFSym::XCOFFSymRW::SzName(ILinkDataRO **out)
{
    CLinkData *data = new (InPlace) CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)out);
    CCOFFSym *self = OWNER(CCOFFSym, symbolRW);
    __try {
        void *record = self->record;
        char *name;
        int length = CoffGetSymName(record, &name);
        if (length > 0) {
            data->data = (unsigned char *)name;
            data->size = length;
        } else {
            length = -length;
            name = (char *)data->AllocBuffer(length);
            CoffCopySymName(record, name, length);          // does not read the length
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x100f6f90 forced 0,1,3,4,6,8,10,14,5,9/2,7,11,12,13
long __stdcall CPublicSym::XPublicSym::SzNameDefaultSym(ILinkDataRO **out)
{
    PublicSymKind type;
    long result = SymType(&type);
    if (result < 0)
        return result;
    __try {
        if (type != 7)
            return 0x80004005;
        CLinkData *data = new CLinkData;
        if (!data)
            return 0x8007000e;
        data->mode = 1;
        data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)out);
        LtcgGetSymDefaultName(OWNER(CPublicSym, publicSym)->symbol, data);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
