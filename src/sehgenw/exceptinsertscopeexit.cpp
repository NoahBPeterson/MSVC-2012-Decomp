// Sends a branch or a switch case that leaves a scope through a new case of the scope's exit switches.
struct tagSYM;
struct tagSYMBOL;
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
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    short field_22;
    union { tagSYM *sym; unsigned char size; tagSYMBOL *symbol; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; tagSYMBOL *label; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    struct EhLink *link;
    struct CaseNode *cases;
    int field_44;
    unsigned short intrinNum;
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeCaseListNext(Tuple *, Tuple *, long, long, Tuple *);
    static void ReplaceBranchTarget(Tuple *, Tuple *, int);
    static void ReplaceSwitchCaseTarget(Tuple *, Tuple *, int);
};
#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0x37]; Tuple *label; char field_3b[0xc]; unsigned short flags; };
#pragma pack(pop)
struct CaseNode { int field_0; CaseNode *next; int field_8[2]; int value; int field_14; Tuple *target; };
struct TLS0 { char field_0[0xdd48]; int field_dd48; };
extern __declspec(thread) TLS0 tls_0;
extern TupleType g_103fa150;
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
Tuple *ExceptPrevInstrOrLab(Tuple *);
tagSYMBOL *newlabel();
unsigned long MapOpcode(unsigned long);
// @ 0x101838b0 forced 0,1,3,5,6,7,8,9,15,17,18~,14,20,21,23,2,4,22,16,10,11,19/12,13
void ExceptInsertScopeExit(Tuple *branch, Tuple *caseTuple, Tuple *exitSwitch, Tuple *outerSwitch)
{
    Tuple *label = ExceptPrevInstrOrLab(ExceptPrevInstrOrLab(exitSwitch));
    if (label->kind != 0x1a || !Bit(label->label->flags, 3)) {
        Tuple *made = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(label, made);
        label = made;
        label->label->flags |= 8;
    }
    Tuple *target = caseTuple ? caseTuple->prev : branch->src->symbol->label;
    CaseNode *found = exitSwitch->cases;
    while (found && found->target != target)
        found = found->next;
    int value;
    if (found) {
        value = found->value;
        if (outerSwitch)
            for (CaseNode *c = outerSwitch->cases; c; c = c->next)
                ;
    } else {
        value = exitSwitch->cases ? exitSwitch->cases->value + 1 : 0;
        Tuple::MakeCaseListNext(exitSwitch, target, tls_0.field_dd48, value, (Tuple *)exitSwitch->cases);
        if (outerSwitch)
            Tuple::MakeCaseListNext(outerSwitch, target, tls_0.field_dd48, value, (Tuple *)outerSwitch->cases);
    }
    if (branch->kind == 0x11) {
        Tuple::ReplaceBranchTarget(branch, label, 0);
        branch->opcode = MapOpcode(0x54b + (branch->opcode == 0x54e));
        branch->flags |= 8;
        Tuple *except = Tuple::MakeExcept(0x578, g_103fa150);
        Tuple::InsertBefore(branch, except);
        except->link = (struct EhLink *)value;
    } else {
        caseTuple->field_14 = value;
        Tuple::ReplaceSwitchCaseTarget(caseTuple, label, 0);
    }
}
