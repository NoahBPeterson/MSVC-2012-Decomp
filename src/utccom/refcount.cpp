// AddRef, Release and vtable-forwarding methods (utccom.obj).
#include "utccom.h"
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile *);
extern "C" long __stdcall InterlockedDecrement(long volatile *);

// The other interfaces count the references to their object in the same way. The linker keeps one copy of all those
// whose member stands at the same distance from the count: 1019a1a0, 101ae280, 102241d0 and 102241f0.
static __forceinline unsigned long AddReference(long volatile *counter)
{
    InterlockedIncrement(counter);
    return *counter;
}
unsigned long CCOFF::XEnumContrib::AddRef() { return AddReference(&OWNER(CCOFF, contributions)->references); }
unsigned long CLinkData::XLinkDataRO::AddRef() { return AddReference(&OWNER(CLinkData, dataRO)->references); }
unsigned long CCOFFSym::XEnumAuxSym::AddRef() { return AddReference(&OWNER(CCOFFSym, auxSyms)->references); }
unsigned long CCOFFAuxSym::XCOFFAuxSym::AddRef() { return AddReference(&OWNER(CCOFFAuxSym, aux)->references); }
unsigned long CObjectContrib::XObjectContrib::AddRef() { return AddReference(&OWNER(CObjectContrib, contribution)->references); }
unsigned long CPublicSym::XPublicSym::AddRef() { return AddReference(&OWNER(CPublicSym, publicSym)->references); }
unsigned long CEnumExternalFilenames::XEnumExternalFilenames::AddRef() { return AddReference(&OWNER(CEnumExternalFilenames, names)->references); }
unsigned long CLinkError::XLinkError2::AddRef() { return AddReference(&OWNER(CLinkError, error)->references); }
unsigned long CCOFF::XEnumCOFFSymRO::AddRef() { return AddReference(&OWNER(CCOFF, symbolsRO)->references); }
unsigned long CLinkData::XLinkDataRW::AddRef() { return AddReference(&OWNER(CLinkData, dataRW)->references); }
unsigned long CCOFFSym::XCOFFSymRO::AddRef() { return AddReference(&OWNER(CCOFFSym, symbolRO)->references); }
unsigned long CEnumExternalFilenames::XEnumExternalFilenames2::AddRef() { return AddReference(&OWNER(CEnumExternalFilenames, names2)->references); }
unsigned long CCOFF::XCOFFSymTabRO::AddRef() { return AddReference(&OWNER(CCOFF, tableRO)->references); }
unsigned long CCOFF::XEnumCOFFSymRW::AddRef() { return AddReference(&OWNER(CCOFF, symbolsRW)->references); }
unsigned long CCOFFSym::XCOFFSymRW::AddRef() { return AddReference(&OWNER(CCOFFSym, symbolRW)->references); }

// @ 0x102241d0 exact
unsigned long __stdcall CC2::XCOFFObj::AddRef()
{
    long volatile *counter = &OWNER(CC2, object)->references;
    InterlockedIncrement(counter);
    return *counter;
}

// @ 0x102241f0 exact
unsigned long __stdcall CC2::XEnumPublics::AddRef()
{
    long volatile *counter = &OWNER(CC2, publics)->references;
    InterlockedIncrement(counter);
    return *counter;
}

// @ 0x10224210 exact
unsigned long __stdcall CCOFF::XCOFFSymTabRW::AddRef()
{
    long volatile *counter = &OWNER(CCOFF, tableRW)->references;
    InterlockedIncrement(counter);
    return *counter;
}
