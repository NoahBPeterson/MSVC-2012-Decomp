// MSIL byte-code readers for the operands that name something: a metadata token, and an address in the image.
struct tagCILMETASCOPE;
struct tagSYMBOL;
class Tuple {
public:
    static Tuple *MakeUserAddr(tagSYMBOL *);
};

// A place in the image that the byte code refers to by its address. The list is sorted by that address.
struct RVAMapElem {
    RVAMapElem *next;
    unsigned long rva;
    int field_8;
    tagSYMBOL *symbol;                                // +0xc
    int token;                                        // +0x10
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<RVAMapElem *, ValidateNoWorkerWrite> g_103fa174;

// The state of the MSIL reader in the thread's block, seen from +8 there.
struct TlsState {
    char field_0[0xdd1c];
    int field_dd1c;                                   // +0xdd1c
    char field_dd20[0x129a8 - 0xdd20];
    int onlyScanning;                                 // +0x129a8: collect addresses, make no tuples
};
extern __declspec(thread) unsigned char tls_0[];
#define TLS_STATE ((TlsState *)(tls_0 + 8))

Tuple *MSILMakeSymTupleFromToken(tagCILMETASCOPE *, unsigned long);
unsigned long IMetaGetRVA(tagCILMETASCOPE *, unsigned long);
void MSILAddRVA(unsigned long, int);

// @ 0x10200550 exact
Tuple *MSILReadToken(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    unsigned long token = *(unsigned long *)*pp;
    Tuple *t;
    if (!TLS_STATE->onlyScanning) {
        t = MSILMakeSymTupleFromToken(scope, token);
    } else {
        t = 0;                // not before the test: c2 would give it edi and spill pp
        if (!TLS_STATE->field_dd1c) {
            unsigned long rva = IMetaGetRVA(scope, token);
            if (rva)
                MSILAddRVA(rva, token);
        }
    }
    *counter -= 4;
    *pp += 4;
    return t;
}

// @ 0x10200460 exact
Tuple *MSILReadRVA(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    unsigned long rva = *(unsigned long *)*pp;
    Tuple *t = 0;
    TlsState *state = TLS_STATE;
    __assume(state != 0); // keeps the pointer to the state, and with it the add of 8, out of the field's offset
    if (!state->onlyScanning) {
        RVAMapElem *p = g_103fa174.value;
        for (; p; p = p->next) {
            if (p->rva == rva)
                break;
        }
        t = Tuple::MakeUserAddr(p->symbol);
    } else {
        MSILAddRVA(rva, 0);
    }
    *counter -= 4;
    *pp += 4;
    return t;
}
