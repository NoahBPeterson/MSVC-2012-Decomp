// Opens an IL object as a new module for link-time code generation and reads its globals.
#include <io.h>
#include <share.h>
#include <fcntl.h>
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
#pragma pack(pop)
struct ModuleInfo {
    char field_0[8];
    int field_8;
};
struct tagMOD {
    char field_0[8];
    int field_8;
    char field_c[0x24c];
    ModuleInfo *info;
    char field_25c[0x7c];
    unsigned __int64 timestamp;
    char field_2e0[0xa8];
    unsigned field_388;
    char field_38c[0xa];
    unsigned char field_396;
    unsigned char field_397;
    unsigned field_398;
};
struct InitOnce {
    int value;
    InitOnce() : value(0) {}
};
extern volatile long AbortInProgress;



template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FcvtcilLoadingPch;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> ModuleGeneratesCode;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> LtcgModuleCount;
struct ThreadState { char field_0[0x850]; tagMOD *mod; char field_854[0x11560 - 0x854]; int field_11560; };
extern __declspec(thread) ThreadState tls_0;
extern "C" void __fastcall ExitPass(int);
tagMOD *ModNew(unsigned short *, int);
void IltcgInit(unsigned short *, unsigned long, unsigned long);
void PogoModuleInit(tagMOD *, unsigned short *);
void LtcgReadGlobals(tagMOD *);
void CoffOpenMetaData();
void PogoEmitWarnings();
tagSYMBOL *libentry(const char *, int, unsigned long);
extern unsigned g_103fa9b8;
extern int g_10304030;
// @ 0x100f7d90 forced 0,2,3,4,5,6,8,15,10,18,19,20,22,23,27,25,11,12,24,26,16,17,9/1,13,14,21,7; counts entry=1000 fill; speed off; frame align pad; copyprop L5#5 off
void *LtcgProcessIlObj(unsigned short *name, unsigned long base, unsigned long size, unsigned __int64 timestamp)
{
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.mod = ModNew(name, 1);
    tls_0.mod->timestamp = timestamp;
    if (!P2IsCOM.value) {
        int fd = -1;
        if (_wsopen_s(&fd, (wchar_t *)name, 0, 0x40, 0))
            return 0;
        size = _filelength(fd);
        _close(fd);
    }
    if (!FcvtcilLoadingPch.value)
        tls_0.mod->field_388 |= 2;
    IltcgInit(name, base, size);
    if (PogoMasterFlag.value == 2)
        PogoModuleInit(tls_0.mod, 0);
    tls_0.mod->info->field_8 = tls_0.mod->field_8;
    tls_0.field_11560 = 0;
    unsigned flags = tls_0.mod->field_398;
    if ((flags & 2) || ((flags & 8) && !(flags & 0x80000000)))
        CoffOpenMetaData();
    LtcgReadGlobals(tls_0.mod);
    if (!Fcvtcil.value && (tls_0.mod->field_396 & 1) && !(tls_0.mod->field_398 & 2) && ModuleGeneratesCode.value) {
        if (!(g_103fa9b8 & 1)) {
            g_103fa9b8 |= 1;
            g_10304030 = 0;
        }
        if (!g_10304030) {
            libentry("__security_check_cookie", 1, 0)->flags |= 0x2000;
            g_10304030 = 1;
        }
    }
    LtcgModuleCount.value++;
    PogoEmitWarnings();
    return tls_0.mod;
}
