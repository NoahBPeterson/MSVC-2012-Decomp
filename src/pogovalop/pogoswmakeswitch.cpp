// Makes a switch from a list of cases and gives it a value probe.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    unsigned short Size() const { return bits & 0xfff; }
    unsigned Base() const { return bits >> 12 & 0x1f; }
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
    unsigned ssaKind : 2;
    unsigned defNo : 30;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagBLOCK *phiBlock; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeSwitch(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
};
struct VALUECASE { VALUECASE *next; VALUECASE *prev; __int64 low; __int64 high; Tuple *target; char field_1c[0x2c]; };

struct casenode_st { casenode_st *next; int field_4; __int64 low; __int64 high; Tuple *target; };
struct VALUETABLE { int field_0; unsigned short count; unsigned short is64Bit : 1; unsigned short isSigned : 1; unsigned short field_6 : 14; int values[1]; };
struct tagPOGOVALUEPROBE { tagPOGOVALUEPROBE *next; Tuple *label; char field_8[0xc]; VALUECASE *cases; char field_18[8]; VALUETABLE *table; int isDefaultOnly; int isSwitch; };
char *getmem(unsigned, unsigned);
long SwTidyCases(casenode_st *, int);
void PogoAppendValueProbe(tagPOGOVALUEPROBE *);
// @ 0x1021c7b0 forced conv ?MakeSwitch@Tuple@@SIPAV1@KVTupleType@@PAV1@11P6IX11@Z1@Z dead=4; frame align pad
Tuple *PogoSwMakeSwitch(casenode_st *cases, Tuple *, Tuple *t)
{
    Tuple *value = t->dst;
    Tuple *target = cases->target;
    tlsContext.hasSwitches = 1;
    tagPOGOVALUEPROBE *probe = (tagPOGOVALUEPROBE *)getmem(0, sizeof(tagPOGOVALUEPROBE));
    probe->isSwitch = 1;
    probe->label = t;
    VALUECASE *last = 0;
    SwTidyCases(cases, 0);
    if (!cases->next)
        probe->isDefaultOnly = 1;
    Tuple *made = Tuple::MakeSwitch(0x550, value->type, value, target, 0, Tuple::InsertListAfter, t);
    int count = 0;
    for (casenode_st *node = cases->next; node; node = node->next)
        count++;
    int size;
    int index;
    int *values;
    __int64 *wideValues;
    if (tlsContext.profileMode == 1) {
        size = value->type.Size();
        size = size < 4 ? 4 : size;
        VALUETABLE *table = (VALUETABLE *)getmem(0, size * count + 8);
        table->count = count;
        unsigned is64Bit = size == 8;
        __assume(is64Bit <= 1);
        table->is64Bit = is64Bit;
        unsigned isSigned = (value->type.bits & 0x1f000) == 0x1000;
        __assume(isSigned <= 1);
        table->isSigned = isSigned;
        probe->table = table;
        values = table->values;
        wideValues = (__int64 *)table->values;
        index = -1;
    }
    VALUECASE *added;
    casenode_st *node = cases;
    do {
        added = (VALUECASE *)getmem(0, sizeof(VALUECASE));
        added->target = node->target;
        added->low = node->low;
        added->high = node->high;
        if (last)
            last->next = added;
        else
            probe->cases = added;
        added->prev = last;
        last = added;
        if (tlsContext.profileMode == 1) {
            if (index > -1) {
                if (size == 8)
                    wideValues[index] = added->low;
                else
                    values[index] = (int)added->low;
            }
            index++;
        }
        node = node->next;
    } while (node);
    last->next = 0;
    PogoAppendValueProbe(probe);
    return made;
}
