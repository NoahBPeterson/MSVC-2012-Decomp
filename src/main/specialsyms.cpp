// Creates compiler-synthesized special symbols for the current module.
struct tagMOD;
struct tagSYMBOL;

class ValidateNoWorkerWrite {};

template <class T, class V>
struct AccessControlled {
    T value;
};

extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern __declspec(thread) tagMOD *tls_850;

void __fastcall MdmCreateImageBase();
void __fastcall MscCreateGlobalSecurityCookie();
tagSYMBOL *__fastcall libname(char *name, unsigned int a, long b, int c);
void __fastcall MscCreateIsaAvailableSymbol();

// @ 0x1019cca0 open 47% frame: whole body; every instruction matches except a dead push ecx/pop ecx frame slot that also prevents tail-calling MscCreateIsaAvailableSymbol
void __fastcall CreateSpecialSymbols()
{
    tls_850 = ModListHead.value;
    MdmCreateImageBase();
    MscCreateGlobalSecurityCookie();
    libname((char *)"_fltused", 1, 4, 0);
    MscCreateIsaAvailableSymbol();
}
