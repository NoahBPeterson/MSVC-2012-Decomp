#include "tuple.h"

unsigned MscGetDstPasIndex(Tuple *t);
unsigned MscGetSrcPasIndex(Tuple *t);
int ItfPasInterf(unsigned a, unsigned b);
int ItfPasInterferenceOffset(unsigned a, unsigned b, int, int, long *offset);

// 1 when a block move can become a call to memcpy, which needs source and destination apart.
// @ 0x10155420 forced 0,2,4,5,6,1,3
int CgiBlkMovToCallLegal(Tuple *t, Tuple **const)
{
    long offset;
    if (t->field_4a_u8)
        return 0;
    unsigned dst = MscGetDstPasIndex(t);
    unsigned src = MscGetSrcPasIndex(t);
    if (ItfPasInterf(dst, src))
        return 0;
    return ItfPasInterferenceOffset(dst, src, 0, 0, &offset) == 0;
}
