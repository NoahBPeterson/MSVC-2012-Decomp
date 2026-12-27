// build: ltcg /Ob1
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
#include "tuple.h"
#include "lur.h"
#include "sym.h"

struct WhileLurInfo {
    char pad_0[0x10];
    int unrollAmount;
    char pad_14[0x30];
    Tuple *stride;
    Tuple *iv;
};

struct tagSEC {
    Tuple *iv;
    Tuple *stride;
    char pad_8[0xc];
    tagSEC *next;
};

struct IntConstant {
    char pad_0[0x28];
    __int64 value;
};

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> LurUnrollWhileLoopMaxCnt;
struct LurThreadState {
    char pad_0[0xefa8];
    int renameIvs;
    char pad_efac[0xc];
    int whileLoopCount;
    char pad_efbc[0x1073c - 0xefbc];
    int profileMode;
    char pad_10740[0x10898 - 0x10740];
    __int64 *scaleCount;
};
extern __declspec(thread) LurThreadState tls_0;
__declspec(thread) LurThreadState tls_0;

int LurMultipleExits(tagLOOP *);
int LurLoopWithOneBackEdge(tagLOOP *loop)
{
    int n = 0;
    Tuple *target = loop->latch->field_20->prev->src->sym->label.target;
    for (Tuple *p = target->src; p; p = p->next)
        ++n;
    return n <= 1;
}
Tuple *LurUndoBackEdge(tagLOOP *, tagFUNC *, tagBLOCK **, int *);
Tuple *LurDeriveExitLabel(tagLOOP *);
void PogoPlaceLoopScaleProbes(tagLOOP *);
void PogoLurUpdateLoopBranch(Tuple *);

void PogoLurUnrollFixed(tagLOOP *loop, int count, Tuple *)
{
    Tuple *entry = loop->header->field_1c->next;
    if (count) {
        tls_0.scaleCount = (__int64 *)entry->field_38;
        *tls_0.scaleCount /= count;
        PogoPlaceLoopScaleProbes(loop);
    } else {
        PogoLurUpdateLoopBranch(entry);
    }
    tls_0.scaleCount = 0;
}
void LurRenameBackEdgeTest(tagLOOP *, Tuple *, Tuple *);
void LurRemoveIvStride(tagLOOP *);
void LoptScratchClear();
Tuple *LurDeriveBottomOfCopy(Tuple *);
Tuple *LurPeelBody(tagLOOP *loop, Tuple *last, Tuple **out, Tuple *, int)
{
    Tuple *first = loop->header->field_1c->next;
    if (first != last) {
        Tuple::Unlink(first);
        Tuple *saved = last->next;
        last->next = 0;
        Tuple *copy = Tuple::CopyUniqueList(loop->header->field_1c, 0);
        last->next = saved;
        Tuple::InsertAfter(loop->header->field_1c, first);
        *out = LurDeriveBottomOfCopy(copy);
        return copy;
    }
    first->next = 0;
    *out = first;
    return first;
}

Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}
void LurTieDupToOriginal(Tuple *, Tuple *);
void LurRenameIvs(tagLOOP *, Tuple *, int);
void LurModifyInterf(tagLOOP *, Tuple *, Tuple *);
void SduRemoveTree(Tuple *);
void LurRemoveExtraPrefetches(tagLOOP *, Tuple *t, int i, int)
{
    if (!i)
        return;
    while (t) {
        Tuple *next = t->next;
        if (t->flags & TUPLE_IS_INSTR && t->kind == 0x12 && t->intrinNum == 0x20b) {
            if (i == -1) {
                SduRemoveTree(t);
            } else {
                Tuple *leaf = t->src->next->next->next;
                if (leaf) {
                    __int64 offset = ((IntConstant *)leaf->sym->sdsu.definition->src)->value;
                    int stride = (int)(offset < 0 ? -offset : offset);
                    if ((i - 1) * stride / 64 == i * stride / 64)
                        SduRemoveTree(t);
                }
            }
        }
        t = next;
    }
}
Tuple *LurWhileGenFinalValues(tagLOOP *, Tuple *, Tuple *, int);
int LurCanRenameSecondaryIV(tagSEC *);

static __forceinline bool branchesTo(Tuple *t, Tuple *target)
{
    return t->kind == 0x11 && t->src->sym->label.target == target;
}

static __forceinline Tuple *makeStep(unsigned long opcode, Tuple *iv, __int64 amount, Tuple *after)
{
    return Tuple::MakeTmpBinary(opcode, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                Tuple::MakeIntConst(iv->type, amount), Tuple::InsertAfter, after);
}

static __forceinline void setSourceLine(Tuple *t, unsigned line)
{
    __assume(line <= 0xffff);
    t->line = (unsigned short)line;
}

static __forceinline Tuple *storeStep(Tuple *step, Tuple *iv, Tuple *after)
{
    setSourceLine(step, after->line);
    Tuple *value = step->dst;
    Tuple *store = Tuple::MakeUnary(0x510, value->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), value, Tuple::InsertAfter, step);
    setSourceLine(store, step->line);
    return store;
}

// @ 0x101d3b10 forced spill t808; csplit condition; slot backEdge -36; slot condition -40
void __fastcall LurUnrollWhileLoop(tagLOOP *loop, tagLUR *lur, tagFUNC *func)
{
    if (LurMultipleExits(loop) || LurUnrollWhileLoopMaxCnt.value - tls_0.whileLoopCount++ < 1)
        return;

    WhileLurInfo *info = (WhileLurInfo *)lur;
    int amount = info->unrollAmount;
    if (!LurLoopWithOneBackEdge(loop))
        return;
    Tuple *test;
    {
        tagBLOCK *backEdge;
        int condition;
        test = LurUndoBackEdge(loop, func, &backEdge, &condition);
        if (!test)
            return;
    }

    Tuple *exitLabel = LurDeriveExitLabel(loop);
    if (tls_0.profileMode == 2)
        PogoLurUnrollFixed(loop, amount, test);
    if (info->stride)
        LurRenameBackEdgeTest(loop, info->stride, info->iv);
    if (tls_0.renameIvs)
        LurRemoveIvStride(loop);

    Tuple *end = loop->latch->field_20;
    Tuple *tail = end->prev;
    Tuple *originalEnd = tail;
    int remaining = amount - 1;
    if (remaining > 0) {
        int i = 1;
        do {
            LoptScratchClear();
            Tuple *copyEnd;
            Tuple *copy = LurPeelBody(loop, originalEnd, &copyEnd, test, i);
            if (tls_0.renameIvs) {
                LurTieDupToOriginal(Tuple::FindNextInstr(copy), Tuple::FindNextInstr(loop->header->field_1c));
                LurRenameIvs(loop, copy, i);
                LurModifyInterf(loop, copy, 0);
                LurRemoveExtraPrefetches(loop, copy, i, amount);
                for (Tuple *t = copy; t; t = t->next)
                    if (branchesTo(t, exitLabel))
                        LurWhileGenFinalValues(loop, t, exitLabel, i + 1);
            }
            tail->next = copy;
            copy->prev = tail;
            tail = copyEnd;
            end->prev = tail;
            tail->next = end;
            ++i;
        } while (--remaining);
    }

    if (tls_0.renameIvs) {
        WhileLurInfo *current = (WhileLurInfo *)loop->lur;
        if (current && current->iv) {
            Tuple *iv = current->iv;
            __int64 stride = ((IntConstant *)current->stride)->value;
            Tuple *step = makeStep(0x52c, iv, amount * stride, tail);
            tail = storeStep(step, iv, tail);
        }
        if (tls_0.renameIvs) {
            for (tagSEC *s = (tagSEC *)loop->field_44; s; s = s->next) {
                if (!LurCanRenameSecondaryIV(s))
                    continue;
                Tuple *iv = s->iv;
                __int64 stride = ((IntConstant *)s->stride)->value;
                Tuple *step;
                if (stride >= 0)
                    step = makeStep(0x52c, iv, amount * stride, tail);
                else
                    step = makeStep(0x52d, iv, -(amount * stride), tail);
                tail = storeStep(step, iv, tail);
            }
        }
    }

    Tuple::MakeBranch(0x547, 0, loop->header->field_1c->next, 0, 0, Tuple::InsertAfter, tail);
    Tuple *saved = originalEnd->next;
    originalEnd->next = 0;
    LurRenameIvs(loop, loop->header->field_1c, 0);
    for (Tuple *t = loop->header->field_1c; t; t = t->next)
        if (branchesTo(t, exitLabel))
            LurWhileGenFinalValues(loop, t, exitLabel, 1);
    originalEnd->next = saved;
}
