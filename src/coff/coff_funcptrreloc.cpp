// Writes a function pointer relocation into the function pointer relocation section.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagSYMEXTRA {
    int field_0[3];
    long field_c;
    unsigned long field_10;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> WvmFuncPtrRelocsKey;
tagSYMBOL *symlook(unsigned long, tagMOD *);
tagSYMBOL *new_assocseg(tagSYMBOL *, tagSYMBOL *, int);
void coff_setsection(tagSYMBOL *);
void coff_fixup(unsigned long, tagSYMBOL *, unsigned short);
void coff_fixWvmoffset(unsigned long, tagSYMBOL *, tagSYMBOL *, tagSYMBOL *, int);
void __cdecl CoffWriteLong(unsigned long);
void IfilePutNbytes(const char *, unsigned, int);
static __forceinline void PutShort(unsigned short value)
{
    IfilePutNbytes((const char *)&value, 2, 0);
}
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
// @ 0x100c4640 forced 0,1,3,5,6/2,4; conv ?coff_fixWvmoffset@@YIXKPAUtagSYMBOL@@00H@Z dead=0,2,3
void coff_funcptrreloc(tagSYMBOL *func, tagSYMBOL *target, int kind, unsigned flags)
{
    tagSYMBOL *seg;
    if (func->field_4b == 7)
        seg = new_assocseg(func, symlook(WvmFuncPtrRelocsKey.value, State()->module), 5);
    else
        seg = symlook(WvmFuncPtrRelocsKey.value, State()->module);
    coff_setsection(seg);
    if (State()->managed)
        coff_fixWvmoffset(0, target, 0, 0, 1);
    else
        coff_fixup(0, target, 3);
    CoffWriteLong(func->offset - target->offset);
    PutShort(kind);
    PutShort(flags | 2);
    seg->offset += 8;
}
