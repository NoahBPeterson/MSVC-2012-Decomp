// build: /Zc:wchar_t-
// The value hash table of hash.obj: keys, the source list, the symbol lists and the assertion tables.
#include "tuple.h"

struct tagBV;
struct tagFUNC;

// A symbol keeps a list of definitions of its operands (+0x1c).
struct DepList {
    char pad_0[0xc];
    Tuple *first;
};

struct AssignNode {
    AssignNode *next;
    tagSYM *sym;
};

struct KillNode {
    KillNode *next;
    char pad_4[4];
    tagSYM *sym;
};

struct tagSYM {
    char pad_0[0x1c];
    DepList *field_1c;
    unsigned long field_20;
    tagSYM *field_24;
    int field_28;
    char pad_2c[0x10];
    KillNode *field_3c;
    char pad_40[4];
    AssignNode *field_44;
};

struct tagHASHENTRY {
    char pad_0[0x10];
    tagSYM *sym;
};

class IndirMap {
public:
    void *head;
    int field_4;
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) Tuple *tls_e2b4[0x200];       // the source operands of the key being made
extern __declspec(thread) void *tls_eabc;
extern __declspec(thread) void *tls_eac0;
extern __declspec(thread) char tls_e0f0[];              // the free-symbol bucket array

extern const unsigned long g_100168f4[];
extern const unsigned long g_10016904[];
extern const unsigned long g_10016914[];
extern const unsigned long g_1001691c[];
extern const unsigned long g_1001692c[];
extern const unsigned long g_10016934[];

void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);
void __fastcall HshInsertKill(tagSYM *sym, tagSYM *kill);
void __fastcall HshMarkFreeSyms(tagFUNC *func);
void __fastcall HshFreeSymsAndLeafTuples();
unsigned char __fastcall SbvTestAndSetBit(tagBV *bv, unsigned bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned bit);
char *__fastcall getmem(unsigned int pool, unsigned int size);
enum tagMEMPOOL { MEMPOOL_HASH = 13 };
void __fastcall freemem(tagMEMPOOL pool);
void *__fastcall sub_100ced60();                        // _Tree_alloc<0,_Tree_base_types<pair<const unsigned,tagBV*>>>::_Buyheadnode
tagSYM *__fastcall HshEnterAssertion(unsigned long key, TupleType type, Tuple *a, Tuple *b);
tagSYM *__fastcall HshEnterLocal(unsigned long key, TupleType type);
tagHASHENTRY *__fastcall HshFindEntry(unsigned int hash, unsigned long key, TupleType type);

template <int Pool, class T> T *__fastcall Allocate();

void __fastcall HshAddToKillList(tagSYM *sym, tagSYM *kill);

// @ 0x101ad580 forced 0,1,2,6,8,5,3,4,7
void __fastcall HshRemoveFromAssignList(tagSYM *sym, tagSYM *kill)
{
    AssignNode *p = sym->field_44;
    if (!p)
        return;
    if (p->sym == kill) {
        sym->field_44 = p->next;
        return;
    }
    for (; p->next; p = p->next) {
        if (p->next->sym == kill) {
            p->next = p->next->next;
            return;
        }
    }
}

unsigned char __fastcall HshDependsOn(Tuple *a, Tuple *b);

// @ 0x100a57a0 forced 0,2,3,4,6,7,8,9,10,5,1
unsigned __fastcall HshGetLeafVal(Tuple *t)
{
    if (!t)
        return 0;
    unsigned char k = t->kind;
    if (k <= 3)
        return t->sym->field_20;
    if (k == 4)
        return (unsigned)t->sym->field_28;
    if (k <= 6)
        return t->sym->field_20;
    if (k == 7)
        return *(unsigned char *)&t->field_28;
    if (k == 8)
        return (unsigned)t->field_24;
    return (unsigned)t->field_24;
}

unsigned __fastcall HshGetKey(unsigned long key, TupleType type);

// @ 0x100a3000 forced 0,2,3,4,5,6,7/1
void __cdecl HshMakeSrcList(unsigned count, ...)
{
    if (count >= 0x200)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\hash.c", 0x2dd);
    unsigned i = 0;
    if (count) {
        unsigned *arg = &count;
        do {
            Tuple *t = (Tuple *)*++arg;
            if (!t)
                break;
            tls_e2b4[i++] = t;
        } while (i < count);
    }
    tls_e2b4[i] = 0;
}

// @ 0x1019d210 forced 0,2,3,4,5,6/1
tagSYM *__cdecl HshEnterSrcList(unsigned long key, const TupleType type, unsigned count, ...)
{
    if (count >= 0x200)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\hash.c", 0x36e);
    unsigned i = 0;
    if (count) {
        unsigned *arg = &count;
        do {
            Tuple *t = (Tuple *)*++arg;
            if (!t)
                break;
            tls_e2b4[i++] = t;
        } while (i < count);
    }
    tls_e2b4[i] = 0;
    return HshEnterLocal(key, type);
}

// @ 0x10164f90 forced 0,1,2,3,4,5,10,11,9,8,7,6
unsigned long __fastcall HshGetAssertionOpcode(unsigned char kind)
{
    switch (kind) {
        case 5: return 0x543;
        case 4: return 0x542;
        case 3: return 0x541;
        case 2: return 0x540;
        case 1: return 0x53f;
        default: return 0x544;
    }
}

// @ 0x1019ae80 forced 0,1,2,3,4,5,10,11,9,8,7,6
const unsigned long *__fastcall HshGetTrueAssertionOpcodeTable(unsigned long opcode)
{
    // Cases stand in reverse source order so the emitted blocks follow the original's layout.
    switch (opcode) {
        case 0x543: return g_100168f4;
        case 0x542: return g_1001692c;
        case 0x541: return g_10016914;
        case 0x540: return g_1001691c;
        case 0x53f: return g_10016934;
        default: return g_10016904;
    }
}

// @ 0x1019aec0 forced 0,1,2,3,4,5,10,11,9,8,7,6
const unsigned long *__fastcall HshGetFalseAssertionOpcodeTable(unsigned long opcode)
{
    switch (opcode) {
        case 0x543: return g_1001692c;
        case 0x542: return g_100168f4;
        case 0x541: return g_10016904;
        case 0x540: return g_10016934;
        case 0x53f: return g_1001691c;
        default: return g_10016914;
    }
}

tagSYM *__fastcall HshEnter(unsigned long key, TupleType type, Tuple *a, Tuple *b);

tagSYM *__fastcall HshLookUp(unsigned long key, TupleType type, Tuple *a, Tuple *b);

void __fastcall HshMarkAsConvertedFromSDSU(Tuple *t);

void __fastcall HshTerm(tagFUNC *func);

// @ 0x100aa000 forced 0,1,6,7,2,3,4,5
void __fastcall HshFreeSymsAndLeafTuples()
{
    char *slots = (char *)tls_e0f0;
    for (int count = 0x65; count; slots += 4, --count) {
        char *node = *(char **)slots;
        while (node) {
            Tuple *list = *(Tuple **)(node + 0x10);
            *(int *)((char *)list + 0x1c) = 0;
            Tuple *t = *(Tuple **)(node + 0xc);
            while (t) {
                Tuple *next = *(Tuple **)((char *)t + 4);
                Tuple::Free(t);
                t = next;
            }
            node = *(char **)node;
        }
    }
}

template <> IndirMap *__fastcall Allocate<13, IndirMap>();
