struct SsaValue {
    unsigned char kind;
    char field_1[15];
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct tagWPACONSTINFO;
extern AccessControlled<tagWPACONSTINFO *, ValidateNoWorkerWrite> g_103f985c;

// 1 for the four kinds of constant that can be propagated between functions.
// @ 0x101a7b80 forced 0,3,4,1,2
int WpaSSAIsConstValidForGlobProp(unsigned value)
{
    unsigned char kind = ((SsaValue *)g_103f985c.value)[value].kind;
    if (kind != 0 && kind <= 4)
        return 1;
    return 0;
}
