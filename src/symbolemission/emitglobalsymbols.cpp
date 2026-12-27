// build: /EHs-c- /GS
// Emits the global symbols, or leaves them for the end of the link when that is asked for.
#include "context.h"
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T> struct char_traits;
template<class T, class Traits, class A> class basic_string {
public:
    union Storage { T buffer[16 / sizeof(T)]; T *pointer; char alias[16 / sizeof(T)]; } text;
    unsigned size;
    unsigned capacity;
    basic_string();
    ~basic_string() { _Tidy(true, 0); }
    basic_string &append(const T *);
    const T *c_str() const { return capacity >= 16 / sizeof(T) ? text.pointer : text.buffer; }
    void _Tidy(bool, unsigned);
};
}

enum tagMEMPOOL { POOL_4 = 4, POOL_8 = 8 };
struct tagSYMTAB;
struct tagSYMBOL {
    int field_0;
    const char *name;                       // 0x04
    char field_8[0x2e];
    unsigned char used : 1;                 // 0x36
    unsigned char : 4;
    unsigned char emitted : 1;
};
struct tagSYMLIST;
struct tagMOD {
    tagMOD *next;                           // 0x00
    unsigned id;                            // 0x04
    char field_8[0x10];
    tagSYMLIST *symbols;                    // 0x18
    tagSYMLIST *last;                       // 0x1c
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> IsaAvailableSymbol;
extern tagSYMTAB Symtab0;
void freemem(tagMEMPOOL);
void SsrProcessDynamicInit();
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));
template<class T> T *MscMergeSort(T *, int (*)(T *, T *), T **);
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char, int, int);
int to_be_emitted(tagSYMBOL *, int);
void coff_directive(const char *, const char *, const char *, int);
typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> > String;
class SymbolEmission {
    static void EmitGlobalSymbol(void *, tagSYMBOL *);
    static void EmitAllSegments();
    static void EmitGlobalSegments();
    static void MarkInitializersForEmission();
    static int CompareSymListOrder(tagSYMLIST *, tagSYMLIST *);
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void EmitSymbols();
    static void EmitGlobalSymbols(int, int);
};
// @ 0x100f41d0 forced 0,1,2,3,7,8,12,13,14,15,16,9,10,11~,4,6,5; frame align on
void SymbolEmission::EmitGlobalSymbols(int last, int sorted)
{
    freemem(POOL_8);
    if (last)
        SsrProcessDynamicInit();
    if (IsaAvailableSymbol.value && IsaAvailableSymbol.value->used) {
        char *name = "__isa_available_default";
        tagSYMBOL *symbol = newnametabwithname(name, &Symtab0, 1, 4, 6, POOL_4, 1, 0x20, 0, 1, 1);
        to_be_emitted(symbol, symbol->emitted);
        String directive;
        directive.append(IsaAvailableSymbol.value->name);
        directive.append("=");
        directive.append(name);
        coff_directive("/alternatename:", directive.c_str(), "", 0);
    }
    if (DeferSymbolEmission.value) {
        EmitGlobalSegments();
        walk_syms_with_context(0, (void *)last, EmitGlobalSymbol);
        if (sorted) {
            for (tagMOD *module = ModListHead.value; module; module = module->next) {
                ((unsigned &)tlsContext.moduleName) = module->id;
                module->symbols = MscMergeSort(module->symbols, CompareSymListOrder, &module->last);
            }
        }
        if (last)
            EmitAllSegments();
    }
    if (last)
        MarkInitializersForEmission();
    EmitSymbols();
    freemem(POOL_8);
}
