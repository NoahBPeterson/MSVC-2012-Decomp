// build: ltcg /Ob1 /EHs-c- /GS
#include <excpt.h>
#include <stddef.h>
#include <stdlib.h>
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
void LtcgGetContribRelocs(void *, void *);
void LtcgGetContribContentsRW(void *, void *);
void LtcgGetSymName(tagSYMBOL *, void *);
void LtcgGetDirectives(void *, void *);
void LtcgGetSymType(tagSYMBOL *, int *, int *);

// As in link_factories.cpp, the linked allocator ignores the size argument.
void *CLinkData::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[6];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CLinkData));
}

// The whole-program link must see the tables of these interfaces, to leave their functions the stdcall convention.
template void EmitTables<CObjectContrib>(void *);
template void EmitTables<CPublicSym>(void *);
template void EmitTables<CC2>(void *);

// @ 0x100f5880 forced 0,1,3,5,7,11,2,4,6/8,9,10
long __stdcall CObjectContrib::XObjectContrib::RgRelocs(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)out);
    CObjectContrib *self = OWNER(CObjectContrib, contribution);
    __try {
        LtcgGetContribRelocs(self->section, data);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x101b2560 forced 0,1,3,5,7,11,2,4,6/8,9,10
long __stdcall CObjectContrib::XObjectContrib::PbContentsRW(ILinkDataRW **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 2;
    data->ExternalQueryInterface(&__uuidof(ILinkDataRW), (void **)out);
    CObjectContrib *self = OWNER(CObjectContrib, contribution);
    __try {
        LtcgGetContribContentsRW(self->section, data);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x100f59b0 forced 0,1,3,5,7,11,2,4,6/8,9,10
long __stdcall CPublicSym::XPublicSym::SzName(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)out);
    CPublicSym *self = OWNER(CPublicSym, publicSym);
    __try {
        LtcgGetSymName(self->symbol, data);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x100f6f00 forced 0,1,3,5,7,11,2,4,6/8,9,10
long __stdcall CC2::XObjFile2::PbDirectives(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)out);
    CC2 *self = OWNER(CC2, file);
    __try {
        LtcgGetDirectives(data, self->module);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x101173f0 forced 0,1,2,3,4,5,6,9,21,12,16,17,10,7,8,11,13,14,15/18,19,20; speed off; headmerge L21#1 off
long __stdcall CPublicSym::XPublicSym::SymType(PublicSymKind *out)
{
    CPublicSym *self = OWNER(CPublicSym, publicSym);
    __try {
        tagSYMBOL *sym = self->symbol;
        int type, subtype;
        LtcgGetSymType(sym, &type, &subtype);
        if (type > 2) {
            if (type == 14) {
                switch (subtype) {
                case 2:
                case 4:
                    *out = PublicSymKind(1);
                    return 0;
                case 3:
                    *out = PublicSymKind(2);
                    return 0;
                }
                *out = PublicSymKind(2);
                return 0;
            }
            if (type == 4) {
                *out = PublicSymKind(1);
                return 0;
            }
            *out = PublicSymKind(7);
            return 0;
        }
        switch (subtype) {
        case 1:
            if (sym->flags & 0x20000000) {
                *out = PublicSymKind(3);
                return 0;
            }
            *out = PublicSymKind(2);
            return 0;
        case 2:
            *out = PublicSymKind(1);
            return 0;
        }
        if (sym->flags & 0x20000000) {
            *out = PublicSymKind(3);
            return 0;
        }
        *out = PublicSymKind(4);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

class rwlock {
public:
    void AcquireShared();
    void Release();
};
extern rwlock *global_symtab_lock;
struct AutoReadLock {
    rwlock *lock;
    bool locked;
    ~AutoReadLock() { if (locked) lock->Release(); }
};

struct tagCOFF_SYM;
template<int Pool, class T> class BTree {
public:
    T **FindCore(unsigned);
};
extern BTree<10, tagCOFF_SYM> *g_103e6fe4;
unsigned __int64 CoffGetSymToken(void *);
