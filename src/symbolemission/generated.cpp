#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    void *module;
    char field_c[0x2f];
    unsigned flags_3b;
};
#pragma pack(pop)
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct tagMOD;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> g_103f33b4;                           // SymbolEmission::CompilerGeneratedModule
class SymbolEmission {
public:
    static void MarkAsCompilerGenerated(tagSYMBOL *sym);
};

// Marks a symbol as made by the compiler and moves it to the module kept for those.
// @ 0x101a9d80 exact
void SymbolEmission::MarkAsCompilerGenerated(tagSYMBOL *sym)
{
    sym->module = ((void *)g_103f33b4.value);
    sym->flags_3b |= 0x2000;
}
