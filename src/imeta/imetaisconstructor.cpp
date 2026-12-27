// build: /GS /Oi /Zc:wchar_t-
// Whether a method token names an instance constructor.
struct MetaDataImport {
    virtual long __stdcall method0() = 0;
    virtual long __stdcall method1() = 0;
    virtual long __stdcall method2() = 0;
    virtual long __stdcall method3() = 0;
    virtual long __stdcall method4() = 0;
    virtual long __stdcall method5() = 0;
    virtual long __stdcall method6() = 0;
    virtual long __stdcall method7() = 0;
    virtual long __stdcall method8() = 0;
    virtual long __stdcall method9() = 0;
    virtual long __stdcall method10() = 0;
    virtual long __stdcall method11() = 0;
    virtual long __stdcall method12() = 0;
    virtual long __stdcall method13() = 0;
    virtual long __stdcall method14() = 0;
    virtual long __stdcall method15() = 0;
    virtual long __stdcall method16() = 0;
    virtual long __stdcall method17() = 0;
    virtual long __stdcall method18() = 0;
    virtual long __stdcall method19() = 0;
    virtual long __stdcall method20() = 0;
    virtual long __stdcall method21() = 0;
    virtual long __stdcall method22() = 0;
    virtual long __stdcall method23() = 0;
    virtual long __stdcall method24() = 0;
    virtual long __stdcall method25() = 0;
    virtual long __stdcall method26() = 0;
    virtual long __stdcall method27() = 0;
    virtual long __stdcall method28() = 0;
    virtual long __stdcall method29() = 0;
    virtual long __stdcall GetMethodProps(unsigned, unsigned *, unsigned short *, unsigned long, unsigned long *, unsigned long *,
                                          const unsigned char **, unsigned long *, unsigned long *, unsigned long *) = 0;
    virtual long __stdcall GetMemberRefProps(unsigned, unsigned *, unsigned short *, unsigned long, unsigned long *,
                                             const unsigned char **, unsigned long *) = 0;
    virtual long __stdcall method32() = 0;
    virtual long __stdcall method33() = 0;
    virtual long __stdcall method34() = 0;
    virtual long __stdcall method35() = 0;
    virtual long __stdcall method36() = 0;
    virtual long __stdcall method37() = 0;
    virtual long __stdcall method38() = 0;
    virtual long __stdcall method39() = 0;
    virtual long __stdcall method40() = 0;
    virtual long __stdcall method41() = 0;
    virtual long __stdcall method42() = 0;
    virtual long __stdcall method43() = 0;
    virtual long __stdcall method44() = 0;
    virtual long __stdcall method45() = 0;
    virtual long __stdcall method46() = 0;
    virtual long __stdcall method47() = 0;
    virtual long __stdcall method48() = 0;
    virtual long __stdcall method49() = 0;
    virtual long __stdcall method50() = 0;
    virtual long __stdcall method51() = 0;
    virtual long __stdcall method52() = 0;
    virtual long __stdcall method53() = 0;
    virtual long __stdcall method54() = 0;
    virtual long __stdcall method55() = 0;
    virtual long __stdcall method56() = 0;
    virtual long __stdcall method57() = 0;
    virtual long __stdcall method58() = 0;
    virtual long __stdcall method59() = 0;
    virtual long __stdcall method60() = 0;
    virtual long __stdcall method61() = 0;
    virtual long __stdcall method62() = 0;
    virtual long __stdcall method63() = 0;
    virtual long __stdcall method64() = 0;
    virtual long __stdcall method65() = 0;
    virtual long __stdcall method66() = 0;
    virtual long __stdcall GetMethodSpecProps(unsigned, unsigned *, const unsigned char **, unsigned long *) = 0;
};
struct tagCILMETASCOPE {
    char field_0[0x18];
    MetaDataImport *import;
};
extern "C" int wcscmp(const unsigned short *, const unsigned short *);
#pragma intrinsic(wcscmp)
__declspec(noreturn) void __cdecl fatal(int error, ...);
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103f9990;
// @ 0x10181ab0 forced 0,4,5,7,8,9,10,11,12,14,6,13/1,2,3; shrinkwrap off
int IMetaIsConstructor(tagCILMETASCOPE *scope, unsigned token)
{
    unsigned short name[10];
    unsigned long length;
    if ((token & 0xff000000) == 0x2b000000) {
        if (g_103f9990.value)
            fatal(0x162);
        scope->import->GetMethodSpecProps(token, &token, 0, 0);
    }
    if ((token & 0xff000000) == 0x06000000)
        scope->import->GetMethodProps(token, 0, name, 10, &length, 0, 0, 0, 0, 0);
    else
        scope->import->GetMemberRefProps(token, 0, name, 10, &length, 0, 0);
    return !wcscmp(name, L".ctor");
}
