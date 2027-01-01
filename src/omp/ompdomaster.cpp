// Turns a master construct into a test of the thread number that branches around its body.
#include "symbol.h"
#include "tuple.h"
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
enum OMPHELPER_ENUM { OMPH_MIN = 0 };
struct tagBLKNEST { char field_0[0x14]; Tuple *end; };
tagSYMBOL *__fastcall OmpLibHelper(OMPHELPER_ENUM, unsigned long);
Tuple *__fastcall OmpMakeHelperCall(OMPHELPER_ENUM, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall OmpFindNextInstr(Tuple *);
tagBLKNEST *__fastcall OtlGetBlkNestNode(Tuple *);
extern TupleType g_103e81dc;

tagSYMBOL *__fastcall newlabel();
// @ 0x101d8600 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?MakeTmpCall@Tuple@@SIPAV1@KVTupleType@@PAV1@EP6IX11@Z1@Z dead=0; frame align on
Tuple *__fastcall OmpDoMaster(Tuple *t)
{
    Tuple *next = OmpFindNextInstr(t);
    Tuple *end = OtlGetBlkNestNode(next)->end;
    Tuple::Remove(t, 0);
    Tuple *call = Tuple::MakeTmpCall(0x545, g_103e81dc, Tuple::MakeUserAddr(OmpLibHelper((OMPHELPER_ENUM)0x11, 0)), 0, Tuple::InsertBefore, next);
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertAfter(end, label);
    Tuple *test = Tuple::MakeTmpCompare(0x53d, g_103e81dc, call->dst, Tuple::MakeIntConst(g_103e81dc, 0), Tuple::InsertAfter, call);
    Tuple::MakeBranch(0x546, 1, label, test->dst, test, Tuple::InsertAfter, test);
    OmpMakeHelperCall((OMPHELPER_ENUM)0x12, Tuple::InsertBefore, end);
    return next;
}
