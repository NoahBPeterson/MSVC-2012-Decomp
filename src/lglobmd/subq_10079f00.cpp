// LmdBegin: gives the late global optimizer's SSA passes something to chew on (lglobmd.obj).
// Inserts the entry/return pseudo instructions and one OPSIDEEFFECT definition per local
// symbol the function references.
#include "accessors.h"

struct tagFUNC;
struct tagBV;
struct tagBLOCK;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) { }
    __forceinline TupleType(const TupleType &o) : bits(o.bits) { }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;
    tagSYM *reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *__fastcall MakeExcept(unsigned long code, TupleType type);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall AppendDst(Tuple *a, Tuple *b);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
};

struct tagBV { char field_0[4]; unsigned char kind; };

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    unsigned char fl5_0 : 1;
    unsigned char fl5_1 : 1;
    unsigned char fl5_2 : 6;
    unsigned char fl6_0 : 7;
    unsigned char fl6_7 : 1;
    unsigned char field_b;
    tagSYM *base;
    tagSYM *equivNext;
    char field_14[0xc];
    unsigned key;
    char field_24[0x20];
    unsigned char p40;
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *end;
};

struct tagGraph {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char field_0[8];
    tagGraph *fg;
};

enum tagMEMPOOL { MEMPOOL_8 = 8 };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall LmdBeginHandleEntry(Tuple *);
void __fastcall LmdInsertExitLiveOut(Tuple *);

CHECKED_READ(sym)
CHECKED_READ(base)
CHECKED_READ(equivNext)

// Whether a leaf is a register, or a local symbol that the pass may track.
static __forceinline int IsTracked(Tuple *t)
{
    unsigned char kind = t->kind;
    if (!NoCodeGenPass.value) {
        if (kind == 1)
            return 1;
        if (kind == 2) {
            tagSYM *sym = Read_sym(t);
            if (Read_equivNext(Read_base(sym)) == 0) {
                if (sym->kind == 4 || sym->kind == 5 || sym->kind == 3 || sym->kind == 6) {
                    if (!(sym->fl5_1) || !(sym->fl6_7))
                        return 1;
                }
            }
        }
    } else {
        if (kind == 1)
            return 1;
        if (kind == 2 && (t->sym->p40 & 4))
            return 1;
    }
    return 0;
}

// @ 0x10079f00 forced 0,1,3,5,6,7,10,28,8,9,29,30,31,32,11,12,13,14,15,19,20,21,25,26,27,4,2,16,17,18/22,23,24~; cse L21#7 off; cse L21#10 off; cse L21#13 off; reg _cur$1 ebx
void __fastcall LmdBegin(tagFUNC *f, int)
{
    tagBV *seen = BvAllocPbv(MEMPOOL_8);
    seen->kind = 8;
    Tuple *entry;
    Tuple *next;
    Tuple *end = f->fg->last->end;
    for (Tuple *cur = f->fg->first->first->next; cur != end; cur = next) {
        next = cur->next;
        if (cur->kind == 0xf) {
            LmdInsertExitLiveOut(cur);
        } else if (cur->kind == 0x17) {
            entry = cur;
            LmdBeginHandleEntry(cur);
        } else if (cur->flags & 1) {
            int pass = 0;
            for (Tuple *l = cur->src; l || (pass++ == 0 && (l = cur->dst)); l = l->next) {
                if (l->kind == 2) {
                    tagSYM *sym = l->sym;
                    sym->fl6_7 = 1;
                    tagSYM *base = sym->base;
                    if (IsTracked(l) && l->kind != 1) {
                        if (!SbvTestBit(seen, base->key)) {
                            SbvSetBit(seen, base->key);
                            Tuple *effect = Tuple::MakeExcept(0x577, base->type);
                            // The original goes on from the new leaf, not from the one it was made for.
                            l = Tuple::MakeSym(0x4fc, base->type, base);
                            Tuple::AppendDst(effect, l);
                            Tuple::InsertAfter(entry, effect);
                        }
                    }
                }
            }
        }
    }
    SbvFree(seen);
}
