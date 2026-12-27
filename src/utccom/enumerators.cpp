// The enumerators of utccom.obj: each Next() wraps the next records in objects of their own and hands out one interface
// of each.
// build: ltcg /Ob1 /EHs-c- /GS /GR-
#include <excpt.h>
#include <string.h>
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *);

extern "C" const _GUID IID_IUnknown;

struct tagMOD;
tagSYMBOL *LtcgGetNextSym(tagMOD *);
void *CoffGetNextAuxSym(unsigned long *);
void *CoffGetSym(unsigned *, unsigned *);

extern unsigned g_103fa9c8;
extern unsigned g_103fa9c4;          // 1 once the position below has been set up
extern unsigned long g_103fa9cc;            // where the enumeration of the auxiliary records stands
extern unsigned g_10304034;                 // and the one of the symbols: both enumerators share it

// These two are in object_maps.cpp and auxiliary.cpp; the calls below have them expanded in place, with only the part
// for "the next one" left.
static __forceinline void *LtcgGetNextCOFFAuxSym(unsigned long)
{
    if (!(g_103fa9c8 & 1)) {
        g_103fa9c8 |= 1;
        g_103fa9cc = 0;
    }
    return CoffGetNextAuxSym(&g_103fa9cc);
}
static __forceinline void *LtcgGetNextCOFFSym(int explicitIndex, unsigned long *index)
{
    if (!(g_103fa9c4 & 1)) {
        g_103fa9c4 |= 1;
        g_10304034 = 0;
    }
    if (explicitIndex) {
        if (!index) {
            g_10304034 = 0;
            return 0;
        }
        unsigned next = *index + 1;
        return CoffGetSym(&next, (unsigned *)index);
    }
    return CoffGetSym(&g_10304034, (unsigned *)index);
}

template<unsigned N, class T> class BTree {
public:
    T *Foreach(bool);
    T *Find(unsigned);
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_PHYSSECT> *, ValidateNoWorkerWrite> g_103e6fe0;                          // the sections of the object being made

// Freed objects of each class, kept for the next one.

// Looks the interface up in a table of the class; IUnknown is its first interface.
#define QUERY_INTERFACES(entries, primary)                                      \
    const _GUID *id;                                                           \
    for (unsigned i = 0; (id = entries[i].iid) != 0; ++i) {                   \
        if (!memcmp(iid, id, 16)) {                                            \
            *out = (char *)object + entries[i].offset;                         \
            InterlockedIncrement(&object->references);                                 \
            return 1;                                                          \
        }                                                                      \
    }                                                                          \
    if (!memcmp(iid, &IID_IUnknown, 16)) {                                     \
        *out = &primary;                                                       \
        InterlockedIncrement(&object->references);                             \
        return 1;                                                              \
    }                                                                          \
    *out = 0;                                                                  \
    return 0;

void *CPublicSym::operator new(unsigned size) { return NewRecycled(RecycledPublicSym, size); }
void *CObjectContrib::operator new(unsigned size) { return NewRecycled(RecycledObjectContrib, size); }

__forceinline int QueryContrib(CObjectContrib *object, const _GUID *iid, void **out)
{
    QUERY_INTERFACES(_CObjectContrib_interfaceEntries, object->contribution)
}
__forceinline int QueryRO(CCOFFSym *object, const _GUID *iid, void **out)
{
    QUERY_INTERFACES(_CCOFFSym_interfaceEntries, object->symbolRO)
}

// The whole-program link must see the tables of these interfaces, to leave their functions the stdcall convention.
template void EmitTables<CC2>(void *);
template void EmitTables<CCOFF>(void *);

// @ 0x101174d0 forced 0,1,2,3,4,6,8,9,11,15,5,10/7,12,13,14
long __stdcall CC2::XEnumPublics::Next(unsigned long wanted, IPublicSym **out, unsigned long *fetched)
{
    *fetched = 0;
    *out = 0;
    __try {
        while (*fetched < wanted) {
            tagSYMBOL *symbol = LtcgGetNextSym(0);
            if (!symbol)
                break;
            CPublicSym *object = new CPublicSym;
            if (!object)
                return 0x8007000e;
            object->symbol = symbol;
            IPublicSym *result;
            object->ExternalQueryInterface(&__uuidof(IPublicSym), (void **)&result);
            out[*fetched] = result;
            ++*fetched;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x1011fde0 forced 0,1,2,4,5,6,8,9,11,13,14,16,20,7,10,15/3,12,17,18,19
long __stdcall CCOFFSym::XEnumAuxSym::Next(unsigned long wanted, ICOFFAuxSym **out, unsigned long *fetched)
{
    __try {
        *fetched = 0;
        *out = 0;
        while (*fetched < wanted) {
            void *record = LtcgGetNextCOFFAuxSym(~0ul);
            if (!record)
                break;
            CCOFFAuxSym *object = new (InPlace) CCOFFAuxSym;
            if (!object)
                return 0x8007000e;
            object->record = (tagCOFF_SYM *)record;
            ICOFFAuxSym *result;
            object->ExternalQueryInterface(&__uuidof(ICOFFAuxSym), (void **)&result);
            out[*fetched] = result;
            ++*fetched;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x101196b0 forced 0,2,3,5,7,9,13,4,8/1,6,10,11,12
long __stdcall CC2::XCOFFObj::GetContribForISec(unsigned long index, IObjectContrib **out)
{
    __try {
        tagCOFF_PHYSSECT *section = g_103e6fe0.value->Find(index);
        if (!section)
            return 0x80004005;
        CObjectContrib *object = new CObjectContrib;
        if (!object)
            return 0x8007000e;
        object->section = section;
        IObjectContrib *result;
        object->ExternalQueryInterface(&__uuidof(IObjectContrib), (void **)&result);
        *out = result;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x100f6a80 forced 0,1,2,3,4,6,7,9,11,12,13,14,15,20,21,23,27,5,8,16,22/10,17,18,19,24,25,26
long __stdcall CCOFF::XEnumContrib::Next(unsigned long wanted, IObjectContrib **out, unsigned long *fetched)
{
    __try {
        *fetched = 0;
        *out = 0;
        while (*fetched < wanted) {
            tagCOFF_PHYSSECT *record = g_103e6fe0.value->Foreach(false);
            if (!record)
                break;
            CObjectContrib *object = new (InPlace) CObjectContrib;
            if (!object)
                return 0x8007000e;
            object->section = record;
            IObjectContrib *result;
            QueryContrib(object, &__uuidof(IObjectContrib), (void **)&result);
            out[*fetched] = result;
            ++*fetched;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x1011ffb0 forced 0,1,2,4,5,6,8,9,11,13,14,16,20,10,15/3,7,12,17,18,19
long __stdcall CCOFF::XEnumCOFFSymRW::Next(unsigned long wanted, ICOFFSymRW **out, unsigned long *fetched)
{
    unsigned long index;
    __try {
        *fetched = 0;
        *out = 0;
        while (*fetched < wanted) {
            void *record = LtcgGetNextCOFFSym(0, &index);
            if (!record)
                break;
            CCOFFSym *object = new (InPlace) CCOFFSym;
            if (!object)
                return 0x8007000e;
            object->record = (tagCOFF_SYM *)record;
            object->index = index;
            ICOFFSymRW *result;
            object->ExternalQueryInterface(&__uuidof(ICOFFSymRW), (void **)&result);
            out[*fetched] = result;
            ++*fetched;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x1017b230 forced 0,1,2,4,5,6,8,9,11,13,14,15,16,17,22,23,25,29,7,10,18,24/3,12,19,20,21,26,27,28
long __stdcall CCOFF::XEnumCOFFSymRO::Next(unsigned long wanted, ICOFFSymRO **out, unsigned long *fetched)
{
    unsigned long index;
    __try {
        *fetched = 0;
        *out = 0;
        while (*fetched < wanted) {
            void *record = LtcgGetNextCOFFSym(0, &index);
            if (!record)
                break;
            CCOFFSym *object = new (InPlace) CCOFFSym;
            if (!object)
                return 0x8007000e;
            object->record = (tagCOFF_SYM *)record;
            object->index = index;
            ICOFFSymRO *result;
            QueryRO(object, &__uuidof(ICOFFSymRO), (void **)&result);
            out[*fetched] = result;
            ++*fetched;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
