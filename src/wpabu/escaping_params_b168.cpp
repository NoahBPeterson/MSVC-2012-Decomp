// wpabu.obj: marks a function none of whose parameters needs a vector register. It has no public name.
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                                  // 0x1c
};
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct FunctionSymbol {
    char field_0[0x20];
    unsigned flags;                                 // 0x20
    char field_24[0x69];
    unsigned char flags_8d;                         // 0x8d
};
struct tagFUNC {
    FunctionSymbol *symbol;                         // 0x00
    int field_4;
    tagFLOWGRAPH *graph;                            // 0x08
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

struct ThreadState { char field_0[0xdcec]; int field_dcec; };
extern __declspec(thread) ThreadState tls_8;
static __forceinline ThreadState *getState()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state;
}

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

static __forceinline unsigned short SizeOf(const TupleType &type) { return *(const unsigned short *)&type & 0xfff; }

// @ 0x100cc260 forced 0,1,2,3,4,5,6,7,8,10,12,14,15,16,17,18/9,11,13
void __fastcall sub_100cc260(tagFUNC *func)
{
    FunctionSymbol *symbol = func->symbol;
    if (!getState()->field_dcec || FWvmSafe.value || (symbol->flags & 0x2440))
        return;
    for (Tuple *p = Tuple::FindNext(func->graph->first->marker, 0x17)->parameters; p; p = p->next) {
        const TupleType &type = p->type;
        unsigned base = type.BaseType();
        if (base == 0xf)
            return;
        if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
            TupleType::EquivType(type, g_103e7368))
            return;
        if (base == 0xc && SizeOf(type) <= 16)
            return;
        if (base == 0xd && SizeOf(type) <= 16)
            return;
        if (base == 0xe && SizeOf(type) <= 16)
            return;
    }
    symbol->flags_8d |= 0x10;
}
