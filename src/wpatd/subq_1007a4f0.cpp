// build: ltcg /Ob1
// Top-down alignment information of memory references (wpatd.obj): what one instruction says about its result.
#include "alignment.h"
extern const unsigned long RegAttrib[];
// The thread's state, from the offset where this file's own link puts it (docs/codegen.md, *Thread-local state*).
struct ThreadState {
    char field_50[0x850 - 0x50];
    tagMOD *module;                                     // 0x850
    char field_854[0x11564 - 0x854];
    unsigned char *alignments;                          // 0x11564: by SSA number, one plus the base-two logarithm
    char field_11568[0x123f4 - 0x11568];
    int field_123f4;
};
extern __declspec(thread) ThreadState tls_50;
int WpaTDLeafIsSymWithMemRefAlignInfo(Tuple *, __int64 *);
int WpaTDLeafIsConstWithMemRefAlignInfo(Tuple *, __int64 *);
int WpaTDLeafHasMemRefAlignInfoExtended(Tuple *, __int64 *);
int WpaTDLeafIsConst(Tuple *, __int64 *);

static __forceinline bool IsTracked(Tuple *leaf)
{
    if (!((1 << leaf->kind) & 0x66))
        return false;
    if (leaf->kind == KIND_REG && leaf->reg && leaf->reg->storage == 1 && (RegAttrib[leaf->reg->reg] & 4))
        return false;
    return true;
}
static __forceinline unsigned SsaNumber(Tuple *t)
{
    return (unsigned)t->field_14 >> 2;
}
static __forceinline bool SkipAlignment()
{
    return tls_50.field_123f4 && (tls_50.module->flags & 1);
}
// The body of WpaTDLeafHasMemRefAlignInfoExtended, which the original inlines at some of its calls only.
static __forceinline int LeafAlignment(Tuple *leaf, __int64 *alignment)
{
    if (SkipAlignment())
        return 0;
    return WpaTDLeafIsSymWithMemRefAlignInfo(leaf, alignment) || WpaTDLeafIsConstWithMemRefAlignInfo(leaf, alignment);
}
static __forceinline bool IsInteger(Tuple *t)
{
    return ((1 << t->type.BaseType()) & 0x1e) != 0;
}
static __forceinline unsigned short SizeOf(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}
struct TypeSize { unsigned short bytes; };
static __forceinline TypeSize SizeOf2(Tuple *t)
{
    TypeSize size;
    size.bytes = (unsigned short)t->type.bits & 0xfff;
    __assume(t != 0);
    return size;
}
static __forceinline unsigned char MaxAlignment()
{
    unsigned bits = 0;
    for (unsigned limit = 32; limit; limit >>= 1)
        ++bits;
    unsigned char alignment = (unsigned char)bits;
    return ++alignment;
}

// @ 0x1007a4f0 forced 0,3,4,5,6,7,9,10,11,15,17,58,32,59,60,61,62,63,67,68,69,70,71,72,80,81,82,33,35,37,39,40,41,42,43,44,19,20,73,74,78,79,21,22,29,31,23,24,25,26,27,28~,18,45,46,47,12,13,14,36,64,65,66,8~,51,52,53,54,55,57,48,49,50,56,30/1,2,16,34,38,75,76,77; reg _size$1 ecx; swap 185; swap 169; order 30 2 < 1
int WpaTDCollectMemRefAlignInfoInstr(Tuple *t)
{
    int changed = 0;
    if (SkipAlignment())
        return 0;
    __int64 value;                                      // (set in halves: the original keeps the zeros in registers)
    ((unsigned *)&value)[0] = 0;
    ((unsigned *)&value)[1] = 0;
    __int64 first = value;
    Tuple *dst = t->dst;
    if (dst && IsTracked(dst)) {
        unsigned id = SsaNumber(dst);
        if (id) {
            {
            __int64 second;
            switch (t->opcode) {
            case 0x514:
                if (!IsInteger(dst) || IsInteger(t->src) || SizeOf2(t->src).bytes > SizeOf(dst))
                    break;
                // fall through
            case 0x50d: {
                Tuple *leaf = t->src;
                if (!SkipAlignment()) {
                    if (!WpaTDLeafIsSymWithMemRefAlignInfo(leaf, &first))
                        WpaTDLeafIsConstWithMemRefAlignInfo(leaf, &first);
                    value = first;
                }
                break;
            }
            case 0x510:
            case 0x516:
            case 0x517:
                WpaTDLeafHasMemRefAlignInfoExtended(t->src, &first);
                value = first;
                break;
            case 0x529: {                               // the smallest of all sources
                Tuple *arg = t->src;
                if (!arg->ud_link)
                    break;
                value = tls_50.alignments[SsaNumber(arg->ud_link)];
                for (arg = arg->next; arg && (((unsigned *)&value)[0] || ((unsigned *)&value)[1]); arg = arg->next) {
                    if (arg->ud_link) {
                        __int64 other = tls_50.alignments[SsaNumber(arg->ud_link)];
                        if (other < value)
                            value = other;
                    } else
                        value = 0;
                }
                break;
            }
            case 0x52c:
            case 0x52d:
                if (LeafAlignment(t->src, &first) && LeafAlignment(t->src->next, &second))
                    value = first < second ? first : second;
                break;
            case 0x52e:
                if (WpaTDLeafHasMemRefAlignInfoExtended(t->src, &first)) {
                    if (WpaTDLeafHasMemRefAlignInfoExtended(t->src->next, &second)) {
                        value = second * first;
                        break;
                    }
                } else
                    WpaTDLeafHasMemRefAlignInfoExtended(t->src->next, &first);
                value = first;
                break;
            case 0x530:
                if (WpaTDLeafHasMemRefAlignInfoExtended(t->src, &first) && WpaTDLeafIsConst(t->src->next, &second))
                    value = second + first;
                else
                    value = first;
                break;
            case 0x537:
                if (WpaTDLeafIsSymWithMemRefAlignInfo(t->src, &first) && WpaTDLeafIsConst(t->src->next, &second))
                    value = first > second ? first - second : 0;
                else
                    value = first;
                break;
            }
            }
            __int64 capped = MaxAlignment() < value ? MaxAlignment() : value;
            if (tls_50.alignments[id] != (unsigned char)capped) {
                tls_50.alignments[id] = (unsigned char)capped;
                changed = 1;
            }
        }
    }
    Tuple *other = t->dst;                              // the other results are unknown
    if (other) {
        while ((other = other->next) != 0) {
            if (IsTracked(other)) {
                unsigned id = SsaNumber(other);
                if (id)
                    tls_50.alignments[id] = 0;
            }
        }
    }
    return changed;
}
