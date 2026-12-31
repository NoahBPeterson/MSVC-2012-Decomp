// Puts a test before a use of a variable that calls the runtime check when the variable was never written.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    tagSYM *owner;
};
struct RTCFRAMEDESC {
    tagSYMBOL *symbol;
    Tuple *name;
    int field_8;
};
extern TupleType g_103e79c4;
extern TupleType g_103e79cc;
tagSYMBOL *newlabel();
tagSYMBOL *libentry(const char *, int, unsigned long);
void PogoHandleLateIntrinsicBranch(Tuple *, int);
RTCFRAMEDESC *RtcFindOrCreateSymDesc(tagSYMBOL *);
// @ 0x1018fe00 forced 0,2,4/1,3
void RtcUninitUse(Tuple *t, int index, tagSYM *sym)
{
    Tuple *test = Tuple::MakeTmpCompare(0x53d, g_103e79c4, Tuple::MakeIntConst(g_103e79c4, 0), tlsContext.flagVars[index], Tuple::InsertBefore, t);
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple *branch = Tuple::MakeBranch(0x546, 2, label, test->dst, test, Tuple::InsertBefore, t);
    if (tlsContext.profileMode)
        PogoHandleLateIntrinsicBranch(branch, 1);
    tagSYM *owner = sym->owner;
    if (owner != sym)
        sym = owner;
    RTCFRAMEDESC *desc = RtcFindOrCreateSymDesc(sym->symbol);
    desc->field_8 = 0;
    Tuple *name = Tuple::MakeTmpUnary(0x50d, *(TupleType *)&tlsContext.pointerType, desc->name, Tuple::InsertBefore, t);
    tagSYMBOL *check = libentry("_RTC_UninitUse", 0, 0);
    Tuple *call = Tuple::MakeCall(0x545, g_103e79cc, 0, Tuple::MakeCodeAddr(0x505, check), 0, Tuple::InsertBefore, t);
    Tuple::AppendSrc(call, name->dst);
    Tuple::InsertBefore(t, label);
}
