// Functions of batch 157: db_procinfo (dbg.obj), ProcessSegmentInits (p2symtab.obj) and
// RdrSetUnionAccess (reader.obj). Each object file sees its own layout of the shared
// records, so every function declares here what it needs.
#include "module.h"
#include "func.h"
#include "fesymbol.h"
#include "buffer.h"
#include "tuple.h"
#include "bottomup.h"
#include "context.h"
#include "symbol.h"

// ---------------------------------------------------------------------------
// db_procinfo (dbg.obj)
// ---------------------------------------------------------------------------

#include "accessors.h"

#pragma pack(push, 1)
// What tagFUNC::field_0 points at, as far as db_procinfo reads it.
union SymbolFlags3b {
    unsigned long dword;
    struct {
        unsigned long field_0 : 15;
        unsigned long isNoReturn : 1;
    } bits;
};
struct tagFuncRoot {
    char field_0[0x20];
    unsigned char field_20;   // 0x20
    char field_21[0x13];
    unsigned char field_34;   // 0x34
    char field_35[6];
    SymbolFlags3b field_3b;   // 0x3b
    char field_3f[0x19];
    void *field_58;           // 0x58
};
#pragma pack(pop)

static __forceinline tagFuncRoot *Root(tagFUNC *f) { __assume(f != 0); return (tagFuncRoot *)f->symbol; }
static __forceinline unsigned NoReturn(tagFuncRoot *r) { unsigned v = r->field_3b.bits.isNoReturn; __assume(r != 0); return v; }
CHECKED_READ(field_20) CHECKED_READ(field_58)
static __forceinline tagFUNC *CurFunc() { tagFUNC *f = ((tagFUNC * volatile&)tlsContext.func); __assume(f != 0); return f; }
namespace DebugInfoClasses {

using CPPCollectionClasses::Array;

template<int N>
class SymbolBuffer : public Array<unsigned char, N, PoolAlloc0> {
public:
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long value)
    {
        const unsigned short *words = (const unsigned short *)&value;
        AppendWord(words[0]);
        AppendWord(words[1]);
    }
    void AppendByte(unsigned char value) { Append(value); }
};

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

class DebugSSubsection {
protected:
    int kind;                                  // 0x00
    SymbolBuffer<1024> bytes;                  // 0x04
    Array<Relocation, 16, PoolAlloc0> relocations;
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
};

class DebugSSymbols : public DebugSSubsection {
public:
    virtual void db_inlineSiteEnd();
private:
    void db_procinfo(tagSYMBOL *);
};

// @ 0x1011a000 forced 0,2,3,10,12,4,5,6,7,9,8,1/11; reg t360 edi; prio t360 first; reg _sym$1 ebx; reg t350 eax; reg t349 ecx; slot $T16684 8; reg _func$1 ecx; reg t354 ecx; reg _f$1#1 ecx; reg s29 ecx; reg _f$1#2 ecx; reg s31 ecx; reg t355 ecx; prio _flags$1 last; corder $T16684 < $T16642 < _this$1$16688
void DebugSSymbols::db_procinfo(tagSYMBOL *sym)
{
    bytes.AppendDWord(sym->typeIndex);
    if (tlsContext.managed)
        GenerateReloc(2, sym, 0);
    else
        GenerateReloc(0, sym, 0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    unsigned char flags = 0;
    tagFUNC *func = ((tagFUNC * volatile&)tlsContext.func);
    if (!(func->flags & 0x80000)) {
        if ((((tagFuncRoot *)func->symbol)->field_20 & 0x80)
            || (Root(CurFunc())->field_34 == 4 && NoReturn(Root(CurFunc()))
                 && ((BottomUpInformation *)((char *)Read_field_58(Root(CurFunc())) + 0x50))->get_ipIsNoReturn()))
            flags = 8;
    }
    if (sym->field_5c & 0x800000)
        flags |= 0x40;
    bytes.AppendByte(flags);
}

}

// ---------------------------------------------------------------------------
// ProcessSegmentInits (p2symtab.obj)
// ---------------------------------------------------------------------------

// The data of a segment initializer record, as CoffWriteSegmentInit gets it.

// ---------------------------------------------------------------------------
// RdrSetUnionAccess (reader.obj)
// ---------------------------------------------------------------------------

