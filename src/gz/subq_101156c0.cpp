// @ 0x101156c0 forced 0,1,2,3,5,6,7,8,9,10,11,12,14/4,13; shrinkwrap off; reg _size$1 edi; reg _p$1 ebx; prio _p$1 first
// RtcEmitVarNameToInitIl: emits a variable's name as an init list on its
// initializer symbol, gz.obj.
#include "fesymbol.h"
#include <string.h>
#include "context.h"
#pragma intrinsic(strlen)

struct tagSYMTAB;
struct initil;


struct tagSYMTAB { int field_0; };
extern tagSYMTAB Symtab0;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void AssociateInitSymbol(tagSYMBOL *);
};

#pragma pack(push, 1)
struct initil {
    int field_0;                                   // +0x00
    initil *field_4;                               // +0x04
    int field_8;                                   // +0x08
    unsigned short field_cw;                       // +0x0c
    union {
        __int64 field_q;                           // +0x0e
        struct {
            char pad_0e[2];
            int field_10;                          // +0x10
        };
    };
    int field_16;                                  // +0x16
    int field_1a;                                  // +0x1a
};
#pragma pack(pop)

enum INIT_TYPE { INIT_0, INIT_1 };
enum tagMEMPOOL { POOL_0, POOL_4 = 4 };

char *getmem(unsigned, unsigned);
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short,
                             tagMEMPOOL, int, unsigned long, unsigned char, int);
initil *new_init(INIT_TYPE);
initil *put_init(initil *, tagSYMBOL *);
enum PutSymFlags { PUTSYM_0 };
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
void SsrSegmap(tagSYMBOL *, int);
int to_be_emitted(tagSYMBOL *);
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, size_t, const char *, ...);

tagSYMBOL *__fastcall RtcEmitVarNameToInitIl(tagSYMBOL *var)
{
    char *name = var->name;
    size_t length = strlen(name);
    tagMEMPOOL pool = SymbolEmission::DeferSymbolEmission.value ? POOL_4 : POOL_0;
    tagSYMTAB *tab = SymbolEmission::DeferSymbolEmission.value ? &Symtab0 : tlsContext.funcSymtab;
    tagSYMBOL *made = newnametabwithname(0, tab, 6, length + 1, 4, pool, 4, 0x80, 0, 0);
    size_t size = strlen((*((tagSYMBOL **&)tlsContext.func))->name) + 0x15;
    char *buf = getmem(4, size);
    sprintf_s(buf, size, "%s%s%u", (*((tagSYMBOL **&)tlsContext.func))->name, "$rtcName$", tlsContext.tls_e0c8++);
    made->section_c_int = 0;
    made->name = buf;
    SsrSegmap(made, 0);
    SymbolEmission::AssociateInitSymbol(made);
    initil *init = new_init(INIT_0);
    init->field_10 = made->field_28_int;
    initil **link = &init->field_4;
    char *p = name;
    while (*p) {
        *link = new_init(INIT_1);
        (*link)->field_1a = 1;
        (*link)->field_cw = 1;
        (*link)->field_8 = 2;
        (*link)->field_q = (signed char)*p;
        link = &(*link)->field_4;
        p++;
    }
    *link = new_init(INIT_1);
    (*link)->field_1a = 1;
    (*link)->field_cw = 1;
    (*link)->field_8 = 2;
    (*link)->field_q = 0;
    put_init(init, made);
    to_be_emitted(made);
    return putsym(SymbolEmission::DeferSymbolEmission.value ? &Symtab0 : tlsContext.funcSymtab, made, PUTSYM_0);
}
