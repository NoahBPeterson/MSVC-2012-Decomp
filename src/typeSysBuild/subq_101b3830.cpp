// build: /GS
// Opening a PDB file for the type system: validate it, then read its signature.
struct _GUID {
    unsigned long Data1;
    unsigned short Data2, Data3;
    unsigned char Data4[8];
};

class PDB {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual int QuerySomething(void *stream, int *out) = 0;
};

namespace TypeSystem {
class PdbTRP {
    char field_0[0x14];
    PDB *pdb;              // 0x14
    int field_18;          // 0x18
public:
    static PdbTRP *__fastcall TryOpen(unsigned short *path, _GUID guid, unsigned int flags);
};
}

extern "C" __declspec(dllimport) int __cdecl PDBOpenValidate4(
    unsigned short *path, const char *extPdb, _GUID *actualGuid, int reserved1,
    unsigned int flags, void **extra, int reserved2, int reserved3, PDB **pdb);

extern const char g_10019448[];
extern const char g_10019444[];
extern unsigned short g_1002ab00[];

template <int N, class T> T *__fastcall Allocate();

__declspec(noreturn) void __fastcall io_fatal(int code, unsigned short *message, unsigned short *file);

namespace TypeSystem {
// @ 0x101b3830 forced 0,2,3,5,4/1; frame align pad
PdbTRP *__fastcall PdbTRP::TryOpen(unsigned short *path, _GUID guid, unsigned int flags)
{
    void *extra = 0;
    _GUID actual = guid;
    PDB *pdb = 0;

    if (!PDBOpenValidate4(path, g_10019448, &actual, 0, flags, &extra, 0, 0, &pdb))
        return 0;

    PdbTRP *trp = Allocate<0x25, PdbTRP>();
    trp->pdb = pdb;
    int sig = 0;
    if (trp->pdb->QuerySomething((void *)g_10019444, &sig)) {
        trp->field_18 = sig;
        return trp;
    }
    io_fatal(0x53, g_1002ab00, path);
}
}
