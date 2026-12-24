// build: ltcg
// @ 0x102537a0 forced speed off; counts entry=0 bi@13.0=0:0:0 fill
// rgnmd.obj: emit the IP-to-state map for separated code.
#include "tuple.h"

enum INIT_TYPE { INIT_0 };

#pragma pack(push, 1)
struct initil {
    int field_0;
    initil *next;                                   // +4
    int field_8;
    short field_c;
    __int64 field_e;
    char field_16[4];
    int field_1a;
};
#pragma pack(pop)

struct tagFUNCLOC {
    int field_0;
    int field_4;
    int state;                                      // +8
};

int __fastcall UWGetTupleOffset(Tuple *t);
tagFUNCLOC *__fastcall UWGetFuncLoc(Tuple *t);
initil **__fastcall InitCreateSymbolicSubrec(initil **at, tagSYMBOL *sym, long offset, char seg, INIT_TYPE type);
initil *__fastcall new_init(INIT_TYPE type);

// The body for the link, which sees from it that the search leaves ecx (its argument) alone.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

void __fastcall RgnMdEmitSepCodeIpToStateMap(Tuple *first, Tuple *last, int *pState, initil ***pAt, int *pCount)
{
    int state = *pState;
    initil **at = *pAt;
    int count = *pCount;
    Tuple *label = Tuple::FindNextLabelOrInstr(first);
    Tuple *instr = Tuple::FindNextInstr(label);
    tagSYMBOL *sym = (tagSYMBOL *)label->field_2c;
    int base = UWGetTupleOffset(instr);
    for (Tuple *t = first; t != last->next; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            int newState = UWGetFuncLoc(t)->state;
            if (newState != state && newState != -2) {
                state = newState;
                initil **rec = InitCreateSymbolicSubrec(at, sym, UWGetTupleOffset(t) - base, 4, (INIT_TYPE)0x12);
                *rec = new_init((INIT_TYPE)1);
                (*rec)->field_1a = 1;
                (*rec)->field_c = 4;
                (*rec)->field_8 = 2;
                (*rec)->field_e = newState;
                at = &(*rec)->next;
                count++;
            }
        }
    }
    *pState = state;
    *pAt = at;
    *pCount = count;
}
