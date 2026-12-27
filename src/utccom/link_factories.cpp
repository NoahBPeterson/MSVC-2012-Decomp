// build: ltcg /Ob1 /EHs-c-
#include <stddef.h>
#include <stdlib.h>
#include "utccom.h"

void LtcgGetContribContentsRW(void *, void *);
void LtcgGetContribSectionName(void *, void *);
void LtcgGetExternalFilenames(void *);
int LtcgGetCOFFFileName(void *, void *);

// Both allocation functions ignore the incoming size in the linked image.
void *CLinkData::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[6];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CLinkData));
}

// Out-of-line construction emits the interface vtable, keeping the virtual
// methods on their public stdcall convention in the whole-program link.
template void EmitTables<CObjectContrib>(void *);

// @ 0x100f5ab0 forced 0,1,3,5,6,2,4
long __stdcall CObjectContrib::XObjectContrib::SzSectionName(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)out);
    CObjectContrib *owner = OWNER(CObjectContrib, contribution);
    LtcgGetContribSectionName(owner->section, data);
    return 0;
}

// @ 0x100f5a40 forced 0,1,3,5,6,2,4
long __stdcall CObjectContrib::XObjectContrib::PbContentsRO(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)out);
    CObjectContrib *owner = OWNER(CObjectContrib, contribution);
    LtcgGetContribContentsRW(owner->section, data);
    return 0;
}

// @ 0x10224aa0 exact
long __stdcall CObjectContrib::XObjectContrib::RgLineNo(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)out);
    data->AllocBuffer(0);
    return 0;
}

template void EmitTables<CCOFFSym>(void *);

// @ 0x10224c20 exact
long __stdcall CCOFFSym::XCOFFSymRW::SzFile(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)out);
    CCOFFSym *owner = OWNER(CCOFFSym, symbolRW);
    return LtcgGetCOFFFileName(owner->record, data) ? 0 : 0x80004005;
}

void *CEnumExternalFilenames::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[5];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CEnumExternalFilenames));
}

template void EmitTables<CC2>(void *);

// @ 0x10194760 forced 0,1,3,5,7,8,2,4,6
long __stdcall CC2::XObjFile2::EnumExternalFilenames(IEnumExternalFilenames **out)
{
    CEnumExternalFilenames *files = new CEnumExternalFilenames;
    if (!files)
        return 0x8007000e;
    if (!files->ExternalQueryInterface(&__uuidof(IEnumExternalFilenames), (void **)out))
        return 0x80004002;
    LtcgGetExternalFilenames(files);
    return 0;
}
