// What may replace a `?:`: a sbb, a setcc or a cmovcc. Each function says what its best pattern costs, or writes it
// (src/question/lower.cpp).
class Tuple;
typedef Tuple *(__fastcall *Pattern)(Tuple *, unsigned *cost, int write);
Tuple *QuesTrySBBPattern(Tuple *, unsigned *, int);
Tuple *QuesTrySetCCPattern(Tuple *, unsigned *, int);
Tuple *QuesTryCMovPattern(Tuple *, unsigned *, int);
extern const Pattern g_100060c4[3];

// @ 0x100060c4 data
const Pattern g_100060c4[3] = { QuesTrySBBPattern, QuesTrySetCCPattern, QuesTryCMovPattern };
