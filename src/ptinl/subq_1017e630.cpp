// build: ltcg
// Finishing the remainder of a partially inlined function: replace the inlinee's
// body with the remainder and wire the entries through a switch.
#include "tuple.h"

struct tagBV { int field_0; unsigned char pool; };
struct tagARC { tagARC *nextOut; tagARC *nextIn; tagBLOCK *source; tagBLOCK *destination; };
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    int field_10, field_14;
    unsigned flags;
    Tuple *marker;
    Tuple *last;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; };
struct tagBLOCKLIST { tagBLOCK *block; tagBLOCKLIST *next; int field_8; };
struct tagEHFLAG { tagEHFLAG *next; tagSYM *sym; };
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 lo;
    __int64 hi;
    Tuple *label;
    char field_20[0x28];
};
struct tagPROBEINFO {
    char field_0[0x16];
    unsigned short field_16;
    char field_18[8];
    __int64 taken;                  // 0x20
    __int64 notTaken;               // 0x28
};
enum tagMEMPOOL { POOL_9 = 9 };
enum POGOBRANCHTYPE { PBT_3 = 3 };

void PtInlCodeMotion(tagFUNC *, tagBLOCKLIST **, unsigned long *);
tagBV *BvAllocPbv(tagMEMPOOL);
void PtInlFindRemainderParams(tagFUNC *, tagBLOCKLIST *, tagBV *, tagBV *);
Tuple *PtInlUpdateEntryParamList(tagFUNC *, Tuple *, tagBV *, tagBV *, tagBV *, unsigned long);
void SbvFree(tagBV *);
void PtInlClearFuncAttribs(tagFUNC *);
void RdrSetXmmFlagsFromTuple(tagFUNC *, Tuple *);
void PtInlDeleteBlock(tagFUNC *, tagBLOCK *, Tuple **, int);
void PtInlKeepBlock(tagFUNC *, tagBLOCK *, Tuple *, tagBV *, tagBV *);
int PogoGetProfileCount(unsigned, __int64 *);
tagPROBEINFO *PogoSetBranchInfo(Tuple *, POGOBRANCHTYPE, unsigned);
Tuple *SwGenSwitch(casenode_st *, Tuple *);
char *getmem(unsigned, unsigned);

#pragma warning(disable: 4483)
extern "C" Tuple *__fastcall __identifier("?MakeTmpCompare@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z")
    (unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);

extern TupleType g_103ea4a0;                     // the common tuple type 0x1004

// The thread's compiler state, as far as it is used here.
struct ThreadState {
    char field_0[0xdb14];
    Tuple *ehFlagInits;             // 0xdb14: the last instruction that clears an EH flag
    char field_db18[0xdb4c - 0xdb18];
    tagEHFLAG *ehFlags;             // 0xdb4c
    char field_db50[0x1073c - 0xdb50];
    int profileMode;                // 0x1073c: 0 none, 2 a profile is used
};
__declspec(thread) ThreadState tls_0;

// A stand-in: the real one is in ptinlcodemotion.cpp. The link has to see that it does not keep the addresses it gets,
// so that it may treat `entries` and `count` as the original does.
__declspec(noinline) void PtInlCodeMotion(tagFUNC *f, tagBLOCKLIST **entries, unsigned long *count)
{
    for (tagBLOCKLIST *e = *entries; e; e = e->next)
        if (e->block == f->graph->first) {
            *entries = e;
            ++*count;
        }
}

// Reads a variable from its stack slot, where the original does so.
template <class T> static __forceinline T *Reload(T *const &variable) { return *(T *const volatile *)&variable; }

// @ 0x1017e630 open 93% regalloc: nearest with reg t759 eax, t755 and _label$1 edx, _first$1 and _dropped$1 esi, _taken$2 edi, _f$1 ebx, t756 ecx; left are the first loop (the original has its list head in ecx and copies it to ebx), `held`, which is in edi there while `entry` waits in memory, and a frame of 0x28, ours 0x38; the loop as an inline function, as a plain for, and pending read at the top of the second loop did not help
void PtInlFinishRemainder(tagFUNC *f, tagBLOCKLIST *list, unsigned long count)
{
    Tuple *start;
    tagBLOCKLIST *entry;
    {
        tagBLOCKLIST *entries = list;
        entry = list;
        start = Tuple::FindNext(f->graph->first->marker, 0x17);
        tagEHFLAG *flag = tls_0.ehFlags;
        if (flag) {
            Tuple *first = Reload(start);
            do {
                for (Tuple *t = first->next; t; t = t->next) {
                    if ((t->flags & TUPLE_IS_INSTR) && Tuple::FindDstSym(t, flag->sym)) {
                        Tuple::Remove(t, 0);
                        break;
                    }
                }
                flag = flag->next;
            } while (flag);
        }
        if (tls_0.profileMode == 0) {
            PtInlCodeMotion(f, &entries, &count);
            entry = Reload(entries);
        }
    }
    tagBV *used = BvAllocPbv(POOL_9);
    used->pool = 9;
    tagBV *defined = BvAllocPbv(POOL_9);
    defined->pool = 9;
    PtInlFindRemainderParams(f, entry, used, defined);
    tagBV *dropped = BvAllocPbv(POOL_9);
    dropped->pool = 9;
    Tuple *selector = PtInlUpdateEntryParamList(f, Reload(start), used, defined, dropped, count);
    SbvFree(used);
    PtInlClearFuncAttribs(f);
    Tuple *pending = 0;
    for (Tuple *param = Reload(start)->parameters; param; param = param->next)
        RdrSetXmmFlagsFromTuple(f, param);
    tagBLOCK *last = f->graph->last->next;
    tagBLOCK *blk = f->graph->first->next;
    if (blk != last) {
        // `held` is what `pending` contains; PtInlDeleteBlock gets the address of `pending`.
        Tuple *held = Reload(pending);
        do {
            tagBLOCK *next = blk->next;
            if (blk->flags & 2) {
                PtInlKeepBlock(f, blk, held, defined, dropped);
                held = 0;
                *(Tuple *volatile *)&pending = held;
            } else {
                PtInlDeleteBlock(f, blk, &pending, 1);
                held = pending;
            }
            blk = next;
        } while (blk != last);
    }
    SbvFree(defined);
    SbvFree(dropped);
    tls_0.ehFlagInits = Reload(start);
    for (tagEHFLAG *flag = tls_0.ehFlags; flag; flag = flag->next) {
        tls_0.ehFlagInits = Tuple::MakeUnary(0x510, g_103ea4a0, Tuple::MakeSym(0x4fc, g_103ea4a0, flag->sym),
                                             Tuple::MakeIntConst(g_103ea4a0, 0), Tuple::InsertAfter, tls_0.ehFlagInits);
        tls_0.ehFlagInits->line = 0;
        Reload(tls_0.ehFlagInits)->dst->operandFlags |= 0x2000;
    }
    if (count > 1) {
        if (tls_0.profileMode == 2) {
            // A chain of compares, each with its count; the last entry gets what is left.
            __int64 total;
            PogoGetProfileCount(0, &total);
            unsigned index = 0;
            Tuple *after = f->graph->first->last->prev;
            __int64 remaining = total;
            for (; entry; entry = entry->next, index++) {
                __int64 taken = entry->field_8;
                if (entry->next == 0) {
                    after = Tuple::MakeBranch(0x547, 0, Tuple::FindOrMakeAnAdjacentLabel(entry->block->marker), 0, 0,
                                              Tuple::InsertAfter, after);
                } else {
                    Tuple *compare = __identifier("?MakeTmpCompare@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z")(0x53d, g_103ea4a0, selector,
                        Tuple::MakeIntConst(g_103ea4a0, index), Tuple::InsertAfter, after);
                    after = Tuple::MakeBranch(0x546, 1, Tuple::FindOrMakeAnAdjacentLabel(entry->block->marker),
                                              compare->dst, compare, Tuple::InsertAfter, compare);
                    tagPROBEINFO *probe = PogoSetBranchInfo(after, PBT_3, 0);
                    probe->taken = taken;
                    remaining -= taken;
                    probe->notTaken = remaining;
                    probe->field_16 |= 0x10;
                }
            }
        } else {
            casenode_st *cases = 0;
            casenode_st *prev = 0;
            unsigned index = 0;
            for (; entry; entry = entry->next, index++) {
                casenode_st *node = (casenode_st *)getmem(8, sizeof(casenode_st));
                node->prev = prev;
                if (prev)
                    prev->next = node;
                else
                    cases = node;
                node->lo = node->hi = index;
                prev = node;
                node->label = Tuple::FindOrMakeAnAdjacentLabel(entry->block->marker);
                node->next = 0;
            }
            Tuple *assign = Tuple::MakeUnary(0x510, g_103ea4a0, Tuple::MakeTmpVar(g_103ea4a0), selector,
                                             Tuple::InsertBefore, f->graph->first->last);
            SwGenSwitch(cases, assign);
        }
    } else {
        Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(entry->block->marker);
        Tuple::MakeBranch(0x547, 0, label, 0, 0, Tuple::InsertBefore, f->graph->first->last);
    }
}
