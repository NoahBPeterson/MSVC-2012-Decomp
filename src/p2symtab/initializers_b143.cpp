// One-word global initialisers from p2symtab.obj: each clears the wrapped global it names. The functions carry their
// addresses, and so do the three globals without public names.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
template <class T> class InterlockedCounter { public: volatile T value; };

extern AccessControlled<int, ValidateNoWorkerWrite> AlwaysOPfunctionTI;
extern AccessControlled<int, ValidateNoWorkerWrite> BitfieldoptSupported;
extern AccessControlled<int, ValidateNoWorkerWrite> ClrCallIL;
extern AccessControlled<int, ValidateNoWorkerWrite> DebugCallSiteInfo;
extern AccessControlled<int, ValidateNoWorkerWrite> DeferredDiagnosticPragma;
extern AccessControlled<int, ValidateNoWorkerWrite> ExpectAssemblyLocations;
extern InterlockedCounter<long> ExtNumber;
extern AccessControlled<int, ValidateNoWorkerWrite> GeneralizedHFA;
extern AccessControlled<int, ValidateNoWorkerWrite> GeneralizedOPthunkx;
extern volatile int g_103ea424, g_103ea430, g_103ea44c;

// @ 0x102849f0 exact
void sub_102849f0()
{
    g_103ea430 = 0;
}

// @ 0x10284a00 exact
void sub_10284a00()
{
    AlwaysOPfunctionTI.value = 0;
}

// @ 0x10284a10 exact
void sub_10284a10()
{
    BitfieldoptSupported.value = 0;
}

// @ 0x10284a20 exact
void sub_10284a20()
{
    ClrCallIL.value = 0;
}

// @ 0x10284a30 exact
void sub_10284a30()
{
    g_103ea44c = 0;
}

// @ 0x10284a40 exact
void sub_10284a40()
{
    DebugCallSiteInfo.value = 0;
}

// @ 0x10284a50 exact
void sub_10284a50()
{
    DeferredDiagnosticPragma.value = 0;
}

// @ 0x10284a60 exact
void sub_10284a60()
{
    ExpectAssemblyLocations.value = 0;
}

// @ 0x10284a70 exact
void sub_10284a70()
{
    ExtNumber.value = 0;
}

// @ 0x10284a80 exact
void sub_10284a80()
{
    g_103ea424 = 0;
}

// @ 0x10284ab0 exact
void sub_10284ab0()
{
    GeneralizedHFA.value = 0;
}

// @ 0x10284ac0 exact
void sub_10284ac0()
{
    GeneralizedOPthunkx.value = 0;
}
