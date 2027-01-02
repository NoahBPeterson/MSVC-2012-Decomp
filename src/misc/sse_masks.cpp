// build: /EHs-c-
#include "rwlock.h"
struct tagSYMBOL;
extern rwlock *global_symtab_lock;
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};

tagSYMBOL *MscCreateSpecialSSEConstant(char *const, int, int, unsigned char, unsigned char);

template<class T, rwlock *&Lock, class Init> class SingletonPtr {
    volatile T value;
public:
    operator T();

    // Fill each lane, then replace its high byte to set or clear the sign bit.
    __forceinline T mask(int size, int lane, unsigned char fill, unsigned char high)
    {
        if (!value) {
            AutoWriteLock guard(Lock, 0, 0);
            if (!value)
                value = MscCreateSpecialSSEConstant(0, size, lane, fill, high);
        }
        return value;
    }
};

class InitSSEConstantAbsDoubleMask256;
class InitSSEConstantAbsFloatMask256;
class InitSSEConstantAllOnesMask256;
class InitSSEConstantAllOnesMask;
class InitSSEConstantNegDoubleMask256;
class InitSSEConstantNegFloatMask256;
class InitSSEConstantAbsFloatMask;
class InitSSEConstantAbsDoubleMask;
class InitSSEConstantNegFloatMask;
class InitSSEConstantNegDoubleMask;

extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsDoubleMask256> SSEAbsDoubleMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsFloatMask256> SSEAbsFloatMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask256> SSEAllOnesMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask> SSEAllOnesMask;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask256> MscSSENegDoubleMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask256> MscSSENegFloatMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsFloatMask> SSEAbsFloatMask;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsDoubleMask> SSEAbsDoubleMask;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask> MscSSENegFloatMask;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask> MscSSENegDoubleMask;

// @ 0x1014cb40 forced 0,5,1,2,3,4; frame align on; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsFloatMask>::operator tagSYMBOL *()
{
    return SSEAbsFloatMask.mask(16, 4, 0xff, 0x7f);
}

// @ 0x10150db0 forced 0,5,1,2,3,4; frame align on; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsDoubleMask>::operator tagSYMBOL *()
{
    return SSEAbsDoubleMask.mask(16, 8, 0xff, 0x7f);
}

// @ 0x1014e980 forced 0,5,1,2,3,4; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask>::operator tagSYMBOL *()
{
    return MscSSENegFloatMask.mask(16, 4, 0, 0x80);
}

// @ 0x1014eab0 forced 0,5,1,2,3,4; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask>::operator tagSYMBOL *()
{
    return MscSSENegDoubleMask.mask(16, 8, 0, 0x80);
}

// @ 0x101d5320 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsDoubleMask256>::operator tagSYMBOL *()
{
    return SSEAbsDoubleMask256.mask(32, 8, 0xff, 0x7f);
}

// @ 0x101d5380 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsFloatMask256>::operator tagSYMBOL *()
{
    return SSEAbsFloatMask256.mask(32, 4, 0xff, 0x7f);
}

// @ 0x101d53e0 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask256>::operator tagSYMBOL *()
{
    return SSEAllOnesMask256.mask(32, 8, 0xff, 0xff);
}

// @ 0x101d5440 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask>::operator tagSYMBOL *()
{
    return SSEAllOnesMask.mask(16, 8, 0xff, 0xff);
}

// @ 0x101d54a0 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask256>::operator tagSYMBOL *()
{
    return MscSSENegDoubleMask256.mask(32, 8, 0, 0x80);
}

// @ 0x101d5500 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask256>::operator tagSYMBOL *()
{
    return MscSSENegFloatMask256.mask(32, 4, 0, 0x80);
}
