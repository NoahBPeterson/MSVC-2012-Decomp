// Writes a function pointer relocation for a metadata token into the function pointer relocation section.
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    long offset;                // 0x18
    int field_1c;
    unsigned flags;             // 0x20
    char field_24[0x27];
    unsigned char field_4b;
};
#pragma pack(pop)
struct TLSSTATE {
    char field_0[0x848];
    tagMOD *module;             // 0x848
};
extern __declspec(thread) TLSSTATE tls_8;
static __forceinline tagMOD *Module()
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    return state->module;
}
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> WvmFuncPtrRelocsKey;
tagSYMBOL *symlook(unsigned long, tagMOD *);
tagSYMBOL *new_assocseg(tagSYMBOL *, tagSYMBOL *, int);
void coff_setsection(tagSYMBOL *);
void coff_fixup(unsigned long, tagSYMBOL *, unsigned short);
void __cdecl CoffWriteLong(unsigned long);
void IfilePutNbytes(const char *, unsigned, int);
static __forceinline void PutShort(unsigned short value)
{
    IfilePutNbytes((const char *)&value, 2, 0);
}
// @ 0x100c46f0 forced 0,1,3,5/2,4; frame align pad; reg _target$1 ebx
void coff_tokenfuncptrreloc(tagSYMBOL *func, tagSYMBOL *target, int kind, unsigned flags)
{
    tagSYMBOL *seg;
    if (func->field_4b == 7)
        seg = new_assocseg(func, symlook(WvmFuncPtrRelocsKey.value, Module()), 5);
    else
        seg = symlook(WvmFuncPtrRelocsKey.value, Module());
    coff_setsection(seg);
    coff_fixup(0, target, 3);
    long delta = func->offset - target->offset;
    if (target->flags & 0x80000)
        delta -= 4;
    CoffWriteLong(delta);
    PutShort(kind);
    PutShort(flags | 2);
    seg->offset += 8;
}
