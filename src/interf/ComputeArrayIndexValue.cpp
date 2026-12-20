// Giving an array index value set a small number, shared between equal sets (interf.obj).
struct tagSYM;
struct tagBV;
struct tagBLOCK;
struct tagPASRDLIST {
    tagPASRDLIST *next;     // +0
    unsigned field_4;       // +4 the number given
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) tagPASRDLIST **tls_ec78;   // one list per symbol number

// The symbol as this code reads it: a record at 0x18 whose byte at 0x24 gets the number.
struct IdxInfo {
    char pad_0[0x24];
    unsigned char value;
};
struct IdxSym {
    char pad_0[0x18];
    IdxInfo *field_18;
};

int __fastcall GetUserVars(tagSYM *sym, tagBV *bv, tagSYM **a, tagBV **b, int *found);
unsigned long __fastcall SbvCount(tagBV *bv);
void __fastcall SbvFree(tagBV *bv);
int __fastcall ItfSameValue(tagPASRDLIST *rec, tagBLOCK *block, tagBV *bv, int flag);
tagPASRDLIST *__fastcall NewIndexDefsPair(unsigned a, tagBV *b, tagBLOCK *c, tagPASRDLIST *d, int e);

// @ 0x10180d60 open 88% regalloc: the original keeps sym in ebx and the zero constants (set = 0, found = 0, early store) apart; here c2 hoists one zero into ebx and puts sym in edi; the set pointer is reloaded from memory in the original; block order of the tail also differs
void __fastcall ComputeArrayIndexValue(tagSYM *sym, unsigned num, tagBV *bv, tagBLOCK *block)
{
    tagBV *set;
    int several;   // also receives the first out parameter of GetUserVars, which is unused
    set = 0;
    if (GetUserVars(sym, bv, (tagSYM **)&several, &set, 0) <= 0) {
        ((IdxSym *)sym)->field_18->value = 0;
        if (set)
            SbvFree(set);
        return;
    }
    tagBV *s = set;
    unsigned char value = 1;
    several = SbvCount(s) > 1;
    tagPASRDLIST *p;
    for (p = tls_ec78[num]; p; p = p->next) {
        if (ItfSameValue(p, block, s, several))
            break;
        value++;
    }
    if (p) {
        value = (unsigned char)p->field_4;
        SbvFree(set);
    } else if (value < 0xff) {
        tls_ec78[num] = NewIndexDefsPair(value, s, block, tls_ec78[num], 0);
    } else {
        value = 0;
    }
    ((IdxSym *)sym)->field_18->value = value;
}
