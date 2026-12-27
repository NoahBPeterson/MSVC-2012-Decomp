// Creates compiler-synthesized special symbols for the current module.
struct tagMOD;
struct tagSYMBOL;

class ValidateNoWorkerWrite {};

// A class, not a struct: the original's mangled ModListHead has V, not U.
template <class T, class V>
class AccessControlled {
public:
    T value;
};

extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern __declspec(thread) tagMOD *tls_850;


void __fastcall MdmCreateImageBase();
void __fastcall MscCreateGlobalSecurityCookie();
tagSYMBOL *__fastcall libname(char *name, unsigned int a, long b, int c);
void __fastcall MscCreateIsaAvailableSymbol();

// @ 0x1019cca0 forced frame align pad
void __fastcall CreateSpecialSymbols()
{
    tls_850 = ModListHead.value;
    MdmCreateImageBase();
    MscCreateGlobalSecurityCookie();
    libname("_fltused", 1, 4, 0);
    MscCreateIsaAvailableSymbol();
}
