// Reads the line numbers and symbols of the shader from its PDB part, through a temporary file.
struct _GUID;
struct IStream;
struct tagSTATSTG;
union _LARGE_INTEGER { __int64 QuadPart; };
union _ULARGE_INTEGER { unsigned __int64 QuadPart; };
struct CMemoryIStream {
    virtual long __stdcall QueryInterface(const _GUID &, void **);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall Read(void *, unsigned long, unsigned long *);
    virtual long __stdcall Write(const void *, unsigned long, unsigned long *);
    virtual long __stdcall Seek(_LARGE_INTEGER, unsigned long, _ULARGE_INTEGER *);
    virtual long __stdcall SetSize(_ULARGE_INTEGER);
    virtual long __stdcall CopyTo(IStream *, _ULARGE_INTEGER, _ULARGE_INTEGER *, _ULARGE_INTEGER *);
    virtual long __stdcall Commit(unsigned long);
    virtual long __stdcall Revert();
    virtual long __stdcall LockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long);
    virtual long __stdcall UnlockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long);
    virtual long __stdcall Stat(tagSTATSTG *, unsigned long);
    virtual long __stdcall Clone(IStream **);
    unsigned size;
    void *data;
    unsigned position;
    unsigned refcount;
    CMemoryIStream(void *bytes, unsigned count) : size(count), data(bytes), position(0), refcount(1) {}
    void DumpToFile(const unsigned short *);
};
struct GSI {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual int Close();
};
struct Mod {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual int Close();
};
struct DBI {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual int QueryNextMod(Mod *, Mod **);
    virtual int OpenGlobals(GSI **);
    virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13();
    virtual int Close();
};
struct PDB {
    virtual unsigned long QueryInterfaceVersion();
    virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6();
    virtual int OpenDBI(const char *, const char *, DBI **);
    virtual void f8(); virtual void f9(); virtual void f10();
    virtual int Close();
    __declspec(dllimport) static int __cdecl OpenEx2W(const unsigned short *, const char *, long, long *, unsigned short *, unsigned, PDB **);
};
extern const char g_10019444[];
extern "C" unsigned short *__fastcall sub_1023f680();
extern "C" __declspec(dllimport) int __cdecl _wunlink(const unsigned short *);
namespace DebugInfoClasses {
class HLSLDbgInfo {
    bool ReadHLSLDebugInfoFromPDB(void *, unsigned);
    bool ReadLineNumberInfo(Mod *);
    bool ReadSymbolInfo(Mod *, GSI *);
};
// @ 0x1023fbf0 forced frame align pad
bool HLSLDbgInfo::ReadHLSLDebugInfoFromPDB(void *bytes, unsigned size)
{
    CMemoryIStream stream(bytes, size);
    PDB *pdb = 0;
    bool ok = false;
    unsigned short *path = sub_1023f680();
    if (!path)
        return false;
    stream.DumpToFile(path);
    long error;
    if (PDB::OpenEx2W(path, g_10019444, 0x400, &error, 0, 0, &pdb) && pdb) {
        if (pdb->QueryInterfaceVersion() >= 0x1312e94) {
            DBI *dbi = 0;
            if (pdb->OpenDBI(0, g_10019444, &dbi) && dbi) {
                Mod *mod = 0;
                if (dbi->QueryNextMod(0, &mod) && mod) {
                    GSI *globals = 0;
                    if (dbi->OpenGlobals(&globals) && globals) {
                        if (ReadLineNumberInfo(mod) && ReadSymbolInfo(mod, globals))
                            ok = true;
                        globals->Close();
                    }
                    mod->Close();
                }
                dbi->Close();
            }
        }
        pdb->Close();
    }
    _wunlink(path);
    return ok;
}
}
