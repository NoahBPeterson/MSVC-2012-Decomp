// Small queries of the interference pass: a PAS operand's direction, the global-count limit, value numbers and
// the WPA entry point.

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char pad_d[0xf];
    unsigned field_1c;                            // on a PAS operand: bit 8 set when the set is volatile
    static int HasVolatileSrc(Tuple *t);
    static int HasVolatileDst(Tuple *t);
};

struct tagFUNCBODY { char pad_0[0x1c]; Tuple *first; };
struct tagFUNC { char pad_0[8]; tagFUNCBODY **body; };
enum WPA_PHASE {};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern __declspec(thread) unsigned tls_ec48;      // the pas number the map table starts at
extern __declspec(thread) unsigned tls_ecc4;      // the next CSE value number

void ItfWPASetPasIndexTupList(Tuple *list, WPA_PHASE phase);

// @ 0x100ce230 forced 0,1,3,4,2
int ItfPasDirection(Tuple *t, Tuple *pas)
{
    int direction;
    if (pas->kind == 0xb && (pas->field_1c & 0x100))
        direction = Tuple::HasVolatileSrc(t) - Tuple::HasVolatileDst(t);
    else
        direction = 0;
    return direction;
}

// @ 0x1019d410 forced 0,2,1
int FoundTooManyUsedUnaliasedGlobals(tagFUNC *func, int globals, int uses)
{
    if (NoCodeGenPass.value)
        return 0;
    return globals * uses * 2 > 100000;
}

// @ 0x100a6210 exact
unsigned ItfCSEGetNextValNum()
{
    if (tls_ecc4 < 0xff)
        return tls_ecc4++;
    return 0;
}

// @ 0x10098e90 exact
void ItfWPAfBuildInterference(tagFUNC *func, WPA_PHASE phase)
{
    tls_ec48 = 2;
    ItfWPASetPasIndexTupList((*func->body)->first, phase);
}
