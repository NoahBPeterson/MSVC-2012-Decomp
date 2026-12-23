// Reads the targets of a switch into a list of integer constant tuples.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; unsigned long token; };
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagCILMETASCOPE;
struct TLSSTATE { char field_0[0x129a8]; int noConsts; };
extern __declspec(thread) TLSSTATE tls_8;
Tuple *MSILReadI4(tagCILMETASCOPE *, unsigned char **, unsigned *);
// @ 0x102004d0 exact
Tuple *MSILReadSwitch(tagCILMETASCOPE *scope, unsigned char **pp, unsigned *counter)
{
    unsigned count = *(unsigned *)*pp;
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    *counter -= 4;
    *pp += 4;
    Tuple *head = 0;
    if (!state->noConsts) {
        Tuple *tail = 0;
        while (count) {
            count--;
            Tuple *t = MSILReadI4(scope, pp, counter);
            if (tail)
                tail->next = t;
            else
                head = t;
            tail = t;
        }
        return head;
    }
    *counter -= count * 4;
    *pp += count * 4;
    return 0;
}
