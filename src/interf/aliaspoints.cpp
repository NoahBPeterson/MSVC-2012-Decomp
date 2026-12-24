// build: ltcg
// Works out which symbols each access through a pointer may reach, for a symbol and for all its aliases (interf.obj).
#include "accessors.h"
enum tagMEMPOOL : int;
struct tagBV;

struct tagSYMBOL;
struct tagSYM;
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};

struct Access {
    Access *next;
    unsigned index;
    union { unsigned sourceIndex; tagBV *points; };
    tagSYM *base;
    int size;
    unsigned flags;
};

struct SymInfo {
    char field_0[8];
    Access *accesses;
    tagSYM *aliases;
};

struct tagSYM {
    int field_0;
    tagSYMBOL *fe;
    unsigned char kind, flags;
    char field_a[2];
    tagSYM *owner;
    tagSYM *next;
    char field_14[0x14];
    long offset;
    char field_2c[0xc];
    union { SymInfo *info; tagPAS *uses; };
    union { unsigned long bit; tagBV *bits; };
};

struct PasEntry {
    int field_0;
    tagPAS *list;
    char field_8[0x10];
};

struct ThreadState {
    char field_0[0xebf0];
    tagPAS **lists;             // 0xebf0
    tagBV **sets;               // 0xebf4
    char field_ebf8[0x30];
    PasEntry *entries;          // 0xec28
    char field_ec2c[0x38];
    unsigned firstEntry;        // 0xec64
    char field_ec68[0x1c];
    tagBV *seen;                // 0xec84
};
__declspec(thread) ThreadState tls_0;

tagPAS *AddToPas(tagPAS *, tagSYM *, int);
void SetDerefSymBits(tagSYM *, tagBV *, int, int);
void SbvSetBit(tagBV *, unsigned long);
void FbvSetBit(tagBV *, unsigned long);

tagBV *FbvCreate(tagMEMPOOL, unsigned long);
tagBV *FbvCreateFrom(tagBV *);
tagSYM *GetSymWithOffset(tagSYM *, long);
unsigned SSGetPASIndex(tagSYMBOL *);

// The address of the thread block is taken, so a call may change what is in it.
static __forceinline ThreadState *State()
{
    return &tls_0;
}

CHECKED_READ(lists)

// Without symbols of its own (extra) an access takes over the list of its source. Otherwise they are added to its list,
// and with them the first symbol of the source.
static __forceinline void InheritList(Access *access, tagPAS *extra)
{
    if (!extra) {
        tls_0.lists[access->index] = Read_lists(State())[access->sourceIndex];
        return;
    }
    for (tagPAS *item = extra; item; item = item->next)
        tls_0.lists[access->index] = AddToPas(tls_0.lists[access->index], item->sym, 0);
    if (Read_lists(State())[access->sourceIndex])
        tls_0.lists[access->index] = AddToPas(tls_0.lists[access->index], tls_0.lists[access->sourceIndex]->sym, 0);
}

// @ 0x101a7d60 forced 0,1,2,6/7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,3,4,5; speed off; frame align on; counts entry=1000 fill L3#1=1000/0 L66#1=1000/0; cse L20#14 off; prio _p$1#2 30
void ComputeAliasedSymPointsAtSets(tagSYM *sym, unsigned size, tagSYM *root)
{
    Access *access = sym->info->accesses;
    if (access) {
        tagBV *bits = FbvCreate((tagMEMPOOL)1, size);
        int used = 0;
        tagPAS *extra = 0;
        for (tagPAS *p = tls_0.entries[tls_0.firstEntry + sym->bit].list; p;) {
            tagPAS *next = p->next;
            if (p->sym->kind != 12 && p->sym->kind != 14) {
                FbvSetBit(bits, p->sym->bit);
                if (p->sym->kind == 7 || p->sym->kind == 8) {
                    p->next = extra;
                    extra = p;
                }
            }
            p = next;
        }
        for (; access; access = access->next) {
            SbvSetBit(tls_0.seen, access->index);
            InheritList(access, extra);
            tagBV *set;
            if (used) {
                set = FbvCreateFrom(bits);
            } else {
                set = bits;
                used = 1;
            }
            tls_0.sets[access->index] = set;
            long offset = access->base->offset;
            int length = access->size;
            if (offset <= 0) {
                for (tagPAS *p = tls_0.entries[tls_0.firstEntry + sym->bit].list; p; p = p->next) {
                    if (p->sym->kind == 14)
                        SetDerefSymBits(p->sym, set, offset, length);
                }
            } else {
                for (tagPAS *p = tls_0.entries[tls_0.firstEntry + sym->bit].list; p; p = p->next) {
                    tagSYM *item = p->sym;
                    if (item->kind == 14)
                        SetDerefSymBits(GetSymWithOffset(item, item->offset + offset), set, offset, length);
                }
            }

            for (tagPAS *p = tls_0.lists[access->index]; p; p = p->next) {
                if (p->sym->kind == 12) {
                    for (tagPAS *u = p->sym->uses; u; u = u->next) {
                        unsigned index = SSGetPASIndex(u->sym->fe);
                        if (!tls_0.sets[index])
                            tls_0.sets[index] = FbvCreate((tagMEMPOOL)1, size);
                        for (tagSYM *alias = sym->info->aliases; alias; alias = alias->next)
                            FbvSetBit(tls_0.sets[index], alias->bit);
                    }
                }
            }
        }
    }
    for (tagSYM *alias = sym->info->aliases; alias; alias = alias->next)
        if (alias->info)
            ComputeAliasedSymPointsAtSets(alias, size, root);
}
