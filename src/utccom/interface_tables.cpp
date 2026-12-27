// The interfaces of each class that the linker sees, and where in the object each one is. The list of CCOFFSym is in
// subq_1017c450.cpp.
#include "utccom.h"

// @ 0x1000647c data
const tagINTERFACEENTRY _CCOFFAuxSym_interfaceEntries[] = {
    { &__uuidof(ICOFFAuxSym), offsetof(CCOFFAuxSym, aux) },
    { 0, ~0u }
};

// @ 0x10006554 data
const tagINTERFACEENTRY _CC2_interfaceEntries[] = {
    { &__uuidof(IEnumPublics), offsetof(CC2, publics) },
    { &__uuidof(IObjFile2), offsetof(CC2, file) },
    { &__uuidof(IObjHandler6), offsetof(CC2, handler) },
    { &__uuidof(ICOFFObj), offsetof(CC2, object) },
    { 0, ~0u }
};

// @ 0x100067c8 data
const tagINTERFACEENTRY _CObjectContrib_interfaceEntries[] = {
    { &__uuidof(IObjectContrib), offsetof(CObjectContrib, contribution) },
    { 0, ~0u }
};

// @ 0x100067d8 data
const tagINTERFACEENTRY _CEnumExternalFilenames_interfaceEntries[] = {
    { &__uuidof(IEnumExternalFilenames), offsetof(CEnumExternalFilenames, names) },
    { &__uuidof(IEnumExternalFilenames2), offsetof(CEnumExternalFilenames, names2) },
    { 0, ~0u }
};

// @ 0x100067f0 data
const tagINTERFACEENTRY _CCOFF_interfaceEntries[] = {
    { &__uuidof(ICOFFSymTabRO), offsetof(CCOFF, tableRO) },
    { &__uuidof(IEnumCOFFSymRO), offsetof(CCOFF, symbolsRO) },
    { &__uuidof(IEnumContrib), offsetof(CCOFF, contributions) },
    { &__uuidof(ICOFFSymTabRW), offsetof(CCOFF, tableRW) },
    { &__uuidof(IEnumCOFFSymRW), offsetof(CCOFF, symbolsRW) },
    { 0, ~0u }
};

// @ 0x10006820 data
const tagINTERFACEENTRY _CLinkError_interfaceEntries[] = {
    { &__uuidof(ILinkError2), offsetof(CLinkError, error) },
    { 0, ~0u }
};

// @ 0x10006830 data
const tagINTERFACEENTRY _CPublicSym_interfaceEntries[] = {
    { &__uuidof(IPublicSym), offsetof(CPublicSym, publicSym) },
    { 0, ~0u }
};

// @ 0x10006840 data
const tagINTERFACEENTRY _CLinkData_interfaceEntries[] = {
    { &__uuidof(ILinkDataRO), offsetof(CLinkData, dataRO) },
    { &__uuidof(ILinkDataRW), offsetof(CLinkData, dataRW) },
    { 0, ~0u }
};
