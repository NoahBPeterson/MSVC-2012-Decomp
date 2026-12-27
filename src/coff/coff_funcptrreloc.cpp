// Writes a function pointer relocation into the function pointer relocation section.
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *mod;                // 0x08
    tagSYMBOL *segment;         // 0x0c
    char field_10[8];
    long offset;                // 0x18
    int field_1c;
    unsigned flags;             // 0x20
    long index;                 // 0x24
    char field_28[0xc];
    unsigned char storage;      // 0x34
    unsigned char field_35;
    unsigned char field_36;
    char field_37[8];
    unsigned char field_3f;
    char field_40[0xb];
    unsigned char field_4b;
    signed char field_4c;
    char field_4d[7];
    struct tagSYMEXTRA *extra;  // 0x54
    char field_58[0x46];
    long Field51() const { return *(const long *)((const char *)this + 0x51); }
    int field_9e;
    unsigned long field_a2;
};
#pragma pack(pop)
struct tagSYMEXTRA {
    int field_0[3];
    long field_c;
    unsigned long field_10;
};
struct TLSSTATE {
    char field_0[0x6e4];
    int wvm;                    // 0x6e4
    char field_6e8[0x848 - 0x6e8];
    tagMOD *module;             // 0x848
    char field_84c[0x123ec - 0x84c];
    int wvmOffsets;             // 0x123ec
};
extern __declspec(thread) TLSSTATE tls_8;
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
static __forceinline TLSSTATE *State()
{
    TLSSTATE *state = &tls_8;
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
    if (State()->wvmOffsets)
        coff_fixWvmoffset(0, target, 0, 0, 1);
    else
        coff_fixup(0, target, 3);
    CoffWriteLong(func->offset - target->offset);
    PutShort(kind);
    PutShort(flags | 2);
    seg->offset += 8;
}
