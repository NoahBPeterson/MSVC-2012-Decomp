#include "fesymbol.h"
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
};
#pragma pack(push, 1)
#pragma pack(pop)
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Tls, STls;
int MdmDataAlignment(tagSYMBOL *);

#define MAX(a, b) ((a) > (b) ? (a) : (b))

// @ 0x10064da0 forced 0,6,7,1/2,3,4,5
tagSYMBOL *MdmGetShortSegment(tagSYMBOL *sym, tagSYMBOL *segment)
{
    if (!Ltcg.value)
        return 0;
    if (segment != Tls.value)
        return 0;
    if (Fcvtcil.value)
        return 0;
    int alignment = MdmDataAlignment(sym);
    unsigned short offset = (STls.value->offset_u16 + alignment - 1) & ~(alignment - 1);
    int existing = STls.value->alignment;
    // The larger alignment is worked out twice, as a rounding macro given MAX(...) does.
    int a = MAX(alignment, existing);
    int b = MAX(alignment, existing);
    int reserve = (unsigned short)(a + 3) & (unsigned short)~(b - 1);
    if (offset + sym->size <= 0x80 - reserve)
        return STls.value;
    return 0;
}
