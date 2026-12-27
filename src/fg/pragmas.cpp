// build: /Zc:wchar_t-
// Whether two tuples have matching pragmas.
#include "fleet/tuple_s012.h"

extern __declspec(noreturn) void __fastcall assert(const unsigned short *msg, int line);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

// @ 0x101c2050 exact
unsigned char __fastcall FgPragmasMatch(Tuple *a, Tuple *b)
{
    switch (a->opcode) {
    case 0x5a0:
        return a->field_28 == b->field_28;
    case 0x59b:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\fg.c", 0xed7);
    case 0x597:
    case 0x59e:
        return 1;
    case 0x595:
        if (PogoMasterFlag.value == 2)
            return 1;
        break;
    }
    return 0;
}
