// @ 0x10151710 forced 0,1,2,3,4,5,15,20,8,6,11,12,13,14~/7,9,10,16,17,18,19; frame align pad; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align
// Changes a floating-point intrinsic tuple into a call of its library function:
// picks the library name by intrinsic number and lowers the new call.
#include "intrinfo.h"
#include "tuple.h"
#include "omp_helpers.h"

struct tagSYMBOL;

extern const tagINTR_INFO Intrin_attrs[];
extern const tagOMPHELPER OmpHelperArray[OMPH_COUNT];

tagSYMBOL *__fastcall libentry(const char *name, int, unsigned long);
Tuple *__fastcall LoLowerCall(Tuple *t);

Tuple *__fastcall CgiChangeToCall(Tuple *t)
{
    const char *name;
    switch (t->intrinNum) {
    case 0xa4:
        name = "strcpy";
        break;
    case 0xa5:
        name = "strcmp";
        break;
    case 0xa7:
        name = "strlen";
        break;
    case 0xaa:
        name = "memcmp";
        break;
    case 0x34c:
        name = "wcscpy";
        break;
    case 0x34d:
        name = "wcscmp";
        break;
    case 0x34f:
        name = "wcslen";
        break;
    case 0x5fd:
        name = OmpHelperArray[OMPH_FORK].name;
        break;
    case 0xbb2:
        name = OmpHelperArray[OMPH_FLUSH].name;
        break;
    default:
        name = Intrin_attrs[t->intrinNum].name;
        t->src = Tuple::ReverseList(t->src);
        break;
    }
    tagSYMBOL *symbol = libentry(name, 0, 0);
    return LoLowerCall(Tuple::ChangeToCall(t, 0x18, Tuple::MakeUserAddr(symbol), 0));
}
