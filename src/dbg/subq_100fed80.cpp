// @ 0x100fed80 forced 0,1,2,4,5,6,8,9,10,11,12,14,16,7,3,13/15
// DebugInfoClasses::DebugSSymbols::db_compile3(tagMOD *) from dbg.obj: appends the
// module's symbol-table header bytes to the debug buffer.
#include "module.h"
#include "buffer.h"


class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern const char COMPILER_NAME[];

// The original calls this member; declared without a body so that it stays a call.
template<> void CPPCollectionClasses::Array<unsigned char, 1024, PoolAlloc0>::Append(const unsigned char &);

namespace DebugInfoClasses {

template<int N> class SymbolBuffer : public CPPCollectionClasses::Array<unsigned char, N, PoolAlloc0> {
public:
    void AppendByte(unsigned char b) { Append(b); }
    void AppendWord(unsigned short);
};

class DebugSSymbols {
public:
    char field_0[8];
    SymbolBuffer<1024> bytes;       // 0x08
    void db_compile3(tagMOD *mod);
};

}

void DebugInfoClasses::DebugSSymbols::db_compile3(tagMOD *mod)
{
    bytes.AppendWord(0x3a);
    bytes.AppendWord(0x113c);
    unsigned char flags = 0;
    unsigned bits = mod->field_394;
    if (!(bits & 0x1000))
        flags += 2;
    if (Fcvtcil.value)
        flags |= 0x80;
    else if (Ltcg.value)
        flags |= 4;
    if (mod->field_398_u & 2)
        flags |= 0x10;
    if (bits & 0x10000)
        flags |= 0x20;
    if (bits & 0x2000000)
        flags |= 0x40;
    unsigned char flags2 = 0;
    if (mod->field_388_u & 4)
        flags2 |= 1;
    if (bits & 0x20000)
        flags2 |= 2;

    bytes.AppendByte(mod->language);
    bytes.AppendByte(flags);
    bytes.AppendByte(flags2);
    bytes.AppendByte(0);
    bytes.AppendWord(0xd0);
    bytes.AppendWord(mod->field_3a4);
    bytes.AppendWord(mod->field_3a6);
    bytes.AppendWord(mod->field_3a8);
    bytes.AppendWord(mod->field_3aa);
    bytes.AppendWord(0x11);
    bytes.AppendWord(0);
    bytes.AppendWord(0xee66);
    bytes.AppendWord(0);
    bytes.Append((const unsigned char *)COMPILER_NAME, 0x22);
}
