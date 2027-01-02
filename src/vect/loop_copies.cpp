// Clean-up of a loop's body before the vectoriser looks at it.
#include "func.h"
#include "loopinfo.h"
#include "context.h"

enum ISA_AVAILABILITY { ISA_NONE };
struct tagOPTIONS { char field_0[0x20]; unsigned flags; char field_24[0x24]; int firstLine; };

void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);
Tuple *__fastcall VECT_DemoteIntConvert(Tuple *t, int width);
void __fastcall sub_101ea580(Tuple *t, int width, ISA_AVAILABILITY &isa);

static __forceinline bool IsInteger(TupleType type) { return ((1 << type.BaseType()) & 0x1e) != 0; }

static __forceinline tagOPTIONS *CurrentFunction()
{
    tagOPTIONS *function = ((tagOPTIONS *&)tlsContext.func);
    __assume(function != 0);
    return function;
}

// The block that a label starts; the original reads it from the tuple's block field (the one at 0x28).
static __forceinline tagBLOCK *LabelBlockOf(Tuple *label) { return label->bb; }

// The block after `block` in a loop; the same as NextBlock in loopinfo.h, with LabelBlockOf.
static __forceinline tagBLOCK *NextLoopBlockOf(tagBLOCK *block)
{
    if (block->end->prev->kind == 0x1f)
        return LabelBlockOf(block->end->prev->next);
    return block->next;
}

// Narrows the integer conversions of a loop and turns its comparisons into minimum and maximum.
// @ 0x10161c80 forced 0,1,4,5,6,11,12,14,15,16,17,19,20,2,3,21,13,18/7,8,9,10; conv ?VECT_DemoteIntConvert@@YIPAVTuple@@PAV1@H@Z dead=1; cse L12#5 off
void __fastcall sub_10161c80(Tuple *loop, int width, ISA_AVAILABILITY &isa)
{
    LoopInfo *info = InfoOf(loop);
    tagBLOCK *end = LabelBlockOf(info->last);
    for (tagBLOCK *block = LabelBlockOf(info->first); block != end; block = NextLoopBlockOf(block)) {
        Tuple *prev, *stop = block->start;
        for (Tuple *t = block->end->prev; t != stop; t = prev) {
            prev = t->prev;
            if (t->flags & TUPLE_IS_INSTR && !VECT_IsAddressInstruction(t)) {
                if (!(CurrentFunction()->flags & 0x1000) && t->opcode == 0x514) {
                    tlsContext.line = t->line;
                    if (t->line)
                        tlsContext.sourceLine = t->line + CurrentFunction()->firstLine;
                    sub_101ea580(t, width, isa);
                } else if (IsInteger(t->type)) {
                    Tuple *demoted = VECT_DemoteIntConvert(t, width);
                    if (demoted)
                        prev = demoted->prev;
                }
            }
        }
    }
}

// Copies that feed one use of the same type: the use takes the copy's source.
// @ 0x10161d50 forced 0,1,4,5,6,16,17,18,19,21,22,2,3,7,8,9,12,13,14,15,23,10,11,20; frame align pad; reg leaf eax
void __fastcall sub_10161d50(tagFUNC *, Tuple *loop)
{
    LoopInfo *info = InfoOf(loop);
    tagBLOCK *end = LabelBlockOf(info->last);
    for (tagBLOCK *block = LabelBlockOf(info->first); block != end; block = NextLoopBlockOf(block)) {
        Tuple *next, *stop = block->end;
        for (Tuple *t = block->start->next; t != stop; t = next) {
            next = t->next;
            if (t->flags & TUPLE_IS_INSTR && !VECT_IsAddressInstruction(t) && t->opcode == 0x510) {
                Tuple *dst = t->dst;
                if (IsSymbolLeaf(dst) && dst->sym->def) {
                    Tuple *src = t->src;
                    if (IsKindIn(src, 0x180) || IsSymbolLeaf(src) && src->sym->def) {
                        Tuple *leaf;
                        Tuple *use = Tuple::FindUse(t, &leaf);
                        if (use && leaf->type.bits == src->type.bits && !(leaf->operandFlags & 0x80)) {
                            SsaRemoveAllUses(t);
                            SsaRemoveAllUses(use);
                            Tuple::UnlinkSrc(t, src);
                            Tuple::ReplaceAndUnlinkSrc(use, leaf, src);
                            Tuple::RemoveEx(t);
                            SsaAddAllUses(use);
                        }
                    }
                }
            }
        }
    }
}
