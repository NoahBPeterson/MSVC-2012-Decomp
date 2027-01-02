// Puts a probe that counts the operand values in front of every instruction chosen for one.
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return copy == wanted;
}
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "symbol.h"
#include "func.h"
#include "block.h"
#include "accessors.h"
enum tagMEMPOOL { POOL_NONE };
CHECKED_READ(kind)
CHECKED_READ(next)
CHECKED_READ(src)
struct SEGMENT { char field_0[0x20]; unsigned flags; char field_24[0x10]; unsigned char kind; };
struct tagPROBEINFO { int field_0; int kind; int id; char field_c[0xc]; int operation; };
enum _pogo_probe_type { PROBE_NONE };
extern TupleType g_103fa28c;
extern TupleType g_103fa290;
int PogoMdValueProfileOpcode(Tuple *);
tagPROBEINFO *PogoAllocProbeInfoFromPool(_pogo_probe_type, int);
static __forceinline bool IsZeroOrPowerOf2(__int64 value)
{
    return value == 0 || value > 0 && (value & value - 1) == 0;
}
// @ 0x1021bc30 exact
void PogoLowerValueProbes(tagFUNC *func)
{
    for (Tuple *t = func->blocks->head->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        tagPROBEINFO *info = t->probeInfo;
        if (!info || info->kind != 0x14 || t->kind == 0x13 || !PogoMdValueProfileOpcode(t))
            continue;
        if (t->opcode == 0x52e && t->src->kind == 7 && IsZeroOrPowerOf2(t->src->number))
            continue;
        if (IsKind(Read_next(t->src)->kind, 7) && IsZeroOrPowerOf2(Read_next(t->src)->number))
            continue;
        Tuple *next;
        for (Tuple *leaf = t->src; leaf; leaf = next) {
            next = leaf->next;
            if (In(leaf->kind, 6) && leaf->sym->def || In(Read_kind(leaf), 0x60)) {
                Tuple *copy = Tuple::MakeUnary(0x510, leaf->type, Tuple::MakeTmpVar(leaf->type), leaf, Tuple::InsertBefore, t);
                Tuple::ReplaceSrc(t, leaf, copy->dst);
                next = t->src;
            }
        }
        int index = -1;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            index++;
            if (In(leaf->kind, 0x180) || leaf->leafFlags & 0x80)
                continue;
            Tuple *probe = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool((_pogo_probe_type)10, 0));
            tagPROBEINFO *made = probe->probeInfo;
            made->id = info->id + index;
            int operation;
            switch (t->opcode) {
            case 0x52e:
                operation = 8;
                break;
            case 0x534:
                operation = 5;
                break;
            case 0x535:
                operation = 6;
                break;
            default:
                operation = 7;
                break;
            }
            made->operation = operation;
            Tuple *value = leaf;
            TupleType type = g_103fa28c;
            if (leaf->kind == 3 && leaf->type.size() != type.size()) {
                SEGMENT *segment = (SEGMENT *)leaf->sym->field_4;
                bool wide = segment && segment->kind == 1 && segment->flags & 0x1000;
                if (!wide || leaf->type.size() != 4) {
                    if (wide)
                        type = g_103fa290;
                    value = Tuple::Copy(leaf, (tagMEMPOOL)0);
                    value->type = type;
                }
            }
            Tuple::AppendSrc(probe, value);
            Tuple::InsertBefore(t, probe);
        }
    }
}
