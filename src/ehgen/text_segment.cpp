// build: /Zc:wchar_t- /EHs-c-
struct tagSYMBOL;
struct TextVariants { tagSYMBOL *dead, *separate, *eh; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x5a];
    tagSYMBOL *pdata;
    union { TextVariants *variants; tagSYMBOL *base; };
};
#pragma pack(pop)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **);
class rwlock {
    void *lock;
    int count;
    unsigned long owner;
public:
    __forceinline void AcquireExclusive()
    {
        unsigned long thread = GetCurrentThreadId();
        if (owner != thread) {
            AcquireSRWLockExclusive(&lock);
            owner = thread;
        }
        --count;
    }
    void Release();
};
extern rwlock *global_symtab_lock;
class InitEHDataSeg;
template<class T, rwlock *&Lock, class Init> class SingletonPtr {
public:
    operator T();
};
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitEHDataSeg> EHDataSeg;
struct tagSYMTAB;
extern tagSYMTAB Symtab0;
enum PutSymFlags { PutPData = 2 };
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
__declspec(noreturn) void assert(const unsigned short *, int);
char *getmem(unsigned, unsigned);
unsigned long newkey();
char *add_sect_completer(tagSYMBOL *, char *);
tagSYMBOL *newseg(const char *, char *, unsigned long, int, int);
tagSYMBOL *seginit(tagSYMBOL *);
tagSYMBOL *build_PData_seg(tagSYMBOL *, unsigned long, int);
tagSYMBOL *symadd(tagSYMBOL *, int);

// @ 0x101167f0 forced 0,1,2,4,6,11,5,8,9,10,7/3; conv ??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitEHDataSeg@@@@QAEPAUtagSYMBOL@@XZ dead=0; conv ?add_sect_completer@@YIPADPAUtagSYMBOL@@PAD@Z align; frame align on
tagSYMBOL *build_ehtext_segm(tagSYMBOL *base)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    if (!EHDataSeg)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ehgen.c", 152);
    tagSYMBOL *result;
    if (!base->variants) {
        base->variants = (TextVariants *)getmem(4, sizeof(TextVariants));
        result = 0;
    } else {
        result = base->variants->eh;
    }
    if (!result) {
        tagSYMBOL *seg = newseg(add_sect_completer(base, "$x"), "EHTEXT", newkey(), 18, 0);
        seginit(seg);
        seg->base = base;
        seg->pdata = build_PData_seg(seg, newkey(), 0);
        result = symadd(seg, 0);
        if (seg == result)
            putsym(&Symtab0, result->pdata, PutPData);
        base->variants->eh = result;
    }
    lock->Release();
    return result;
}
