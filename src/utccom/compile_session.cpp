// How the linker drives the compiler: start a session, hand in each object, and compile the whole program.
// build: ltcg /Ob1 /EHs-c- /GS /GR- /Zc:wchar_t-
#include <excpt.h>
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
template<class T> class InterlockedCounter { public: volatile T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Argc, NoResetArgc, WinMDOnly, ResetForEachObj;
extern AccessControlled<unsigned short **, ValidateNoWorkerWrite> Argv, NoResetArgv;
extern AccessControlled<IUnknown *, ValidateNoWorkerWrite> pLinkerIUnknown;
extern InterlockedCounter<long> Nerrors;

enum tagMEMPOOL { };
void freemem(tagMEMPOOL);
void realfreefreedpools();
void *p2malloc(unsigned);
unsigned short *p2wcsdup(const unsigned short *);
void MscProcessSwitches();
void ModSaveLtcgModule();
void ModReleasePchs();
void MainCont();
void MainEnd();
void LtcgMarkExtRefSyms(unsigned __int64 *, int);
void LtcgGenerateWinMDOnly();
void LtcgGetOrderList(void *);
void LtcgGetNonICFCandidateList(void *);
void LtcgUnmapAllFiles();
void LtcgResetPCHContainer();
int DoAtExitFuncs();
void DllInitLtcg();
void TkHashAdd(unsigned __int64, void *);
void *LtcgProcessIlObj(unsigned short *, unsigned long, unsigned long, unsigned __int64);
void *LtcgProcessMSIlExe(unsigned short *, unsigned long, unsigned long, unsigned __int64, unsigned short);

#pragma warning(disable: 4483)          // __identifier with a string
// The class of a lambda in the original, under the name the compiler gave it. It captures nothing.
class __identifier("<lambda_37e09a82e5576e7dadd302889fe8f668>") { };
typedef __identifier("<lambda_37e09a82e5576e7dadd302889fe8f668>") ReleaseAllocator;
struct MEMALLO { template<class F> static F ForEachAllocator(F); };

void *CLinkData::operator new(unsigned size) { return NewRecycled(RecycledLinkData, size); }

void *CCOFF::operator new(unsigned size) { return NewRecycled(RecycledCOFF, size); }

// The whole-program link must see the tables of the interfaces, to leave their functions the stdcall convention.
template void EmitTables<CC2>(void *);

#define SELF OWNER(CC2, handler)

// @ 0x100f7850 forced 0,1,3,5,6,7,8,9,11,15,2,10/4,12,13,14
long __stdcall CC2::XObjHandler6::Init(IUnknown *linker, int resetForEachObj, int argc, unsigned short **argv)
{
    CC2 *self = SELF;
    if (!(self->coff = new CCOFF))
        return 0x8007000e;
    pLinkerIUnknown.value = linker;
    ResetForEachObj.value = resetForEachObj != 0;
    __try {
        Argc.value = argc;
        Argv.value = argv;
        Argc.value = argc + 1;          // the switches start at argv[0] here, not after the program's name
        Argv.value = argv - 1;
        NoResetArgc.value = argc;
        if (argc) {
            NoResetArgv.value = (unsigned short **)p2malloc(argc * sizeof(unsigned short *));
            for (int i = 0; i < argc; ++i) {
                unsigned short **copies = NoResetArgv.value;
                copies[i] = p2wcsdup(argv[i]);
            }
        }
        MscProcessSwitches();
        ModSaveLtcgModule();
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x100f7590 forced 0,2,4,5,7,9,10,11,13,14,15,16,18,22,3,6,12,17/1,8,19,20,21
long __stdcall CC2::XObjHandler6::CodeGenCore(int argc, unsigned short **argv, ILinkDataRO *references,
                                              ILinkDataRO **order, ILinkDataRO **noFolding)
{
    CC2 *self = SELF;
    unsigned __int64 *tokens;
    unsigned size;
    if (references->GetDataPointer((unsigned char **)&tokens, (int *)&size) < 0)
        return 0x80004005;
    size /= sizeof(unsigned __int64);
    LtcgMarkExtRefSyms(tokens, size);
    Argc.value = argc + 1;
    Argv.value = argv - 1;
    MscProcessSwitches();
    __try {
        if (WinMDOnly.value) {
            LtcgGenerateWinMDOnly();
        } else {
            MainCont();
            ModReleasePchs();
            MainEnd();
            CLinkData *data = new CLinkData;
            if (!data)
                return 0x8007000e;
            data->mode = 1;
            data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)order);
            LtcgGetOrderList(data);
            if (noFolding) {
                data = new CLinkData;
                if (!data)
                    return 0x8007000e;
                data->mode = 1;
                data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)noFolding);
                LtcgGetNonICFCandidateList(data);
            }
            freemem(tagMEMPOOL(30));
        }
        LtcgUnmapAllFiles();
        freemem(tagMEMPOOL(5));
        realfreefreedpools();
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    self->module = 0;
    return Nerrors.value ? 0x80004005 : 0;
}

// Two of LtcgProcessMSIlExe's arguments and its flag are never read, so the linked original does not set them.
// @ 0x100f7c80 forced 0,2,3,6,7,8,11,13,18,19,4,5,12/1,9,10,14,15,16,17; conv ?LtcgProcessMSIlExe@@YIPAXPAGKK_KG@Z dead=1,2,4; reg _this$1 ebx
long __stdcall CC2::XObjHandler6::IObjFileForFile(unsigned short *name, unsigned short, unsigned long offset,
                                                  unsigned long size, unsigned __int64 token, FileKind kind,
                                                  IObjFile2 **out)
{
    if (ResetForEachObj.value) {
        LtcgUnmapAllFiles();
        LtcgResetPCHContainer();
        DoAtExitFuncs();
        char lambda = 0;                // a class with this name cannot be constructed, only copied
        MEMALLO::ForEachAllocator(*(ReleaseAllocator *)&lambda);
        realfreefreedpools();
        DllInitLtcg();
        Argc.value = NoResetArgc.value + 1;
        Argv.value = NoResetArgv.value - 1;
        MscProcessSwitches();
        ModSaveLtcgModule();
    }
    CC2 *self = SELF;
    if (self->file2) {
        *out = self->file2;
    } else {
        long result = QueryInterface(__uuidof(IObjFile2), (void **)out);
        if (result < 0)
            return result;
        self->file2 = *out;
    }
    if (token) {
        void *module;
        __try {
            if (kind == IlObject)
                module = LtcgProcessIlObj(name, offset, size, token);
            else if (kind == MsilModule)
                module = LtcgProcessMSIlExe(name, offset, size, token, 0);
            else
                return 0x80004001;
            if (AbortInProgress)
                ExitPass(0x80);
        } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
            return 0x80004004;
        }
        TkHashAdd(token, module);
        self->module = (tagMOD *)module;
    }
    return 0;
}
