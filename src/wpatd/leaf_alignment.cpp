#include "alignment.h"
#include "context.h"
extern const unsigned long RegAttrib[];
struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[7];
    __int64 value;
};
extern AccessControlled<tagWPACONSTINFO *, ValidateNoWorkerWrite> g_103f985c;
int SsrIsAllocateGlobal(tagSYMBOL *);
int SsrIsExternGlobal(tagSYMBOL *);
int MdmDataAlignment(tagSYMBOL *);

// The body of skipAlignment() in alignment.h, with the module's flag byte at 0x398 (the header's name for that
// place is flags, which is at 0x394 in the shared module.h).
static __forceinline bool SkipAlignmentHere()
{
    return tlsContext.managed && (tlsContext.module->flags_398_u8 & 1);
}

__forceinline bool trackedLeaf(Tuple *leaf)
{
    if (!((1u << leaf->kind) & 0x66))
        return 0;
    if (leaf->kind == KIND_REG && leaf->reg && leaf->reg->storage == 1 &&
        (RegAttrib[leaf->reg->reg] & 4))
        return 0;
    return true;
}

// @ 0x1007ac90 forced 0,1,2,14,3,4,5,9,13,10,11,6,7/8,12; speed off
int WpaTDLeafIsConst(Tuple *leaf, __int64 *value)
{
    if (leaf->kind == 7) {
        *value = *(__int64 *)&leaf->field_28;
        return 1;
    }
    if (NoCodeGenPass.value && trackedLeaf(leaf) && leaf->ud_link) {
        unsigned id = (unsigned)leaf->ud_link->field_14 >> 2;
        if (id && g_103f985c.value[id].kind == 1) {
            *value = g_103f985c.value[id].value;
            return 1;
        }
    }
    return 0;
}

// @ 0x1007ad50 forced 0,1,2,4,5,12,13,14,15,3,6,8,9,10,11,7
unsigned char WpaTDFindSymAlignment(tagSYM *sym)
{
    int bytes = sym->symbol && (SsrIsAllocateGlobal(sym->symbol) || SsrIsExternGlobal(sym->symbol))
        ? MdmDataAlignment(sym->symbol) : sym->alignment;
    long offset = sym->offset - sym->base->offset;
    // Keep the encoded result wide: the original zero-extends al before returning it.
    unsigned result;
    if (offset > 0) {
        long lowBit = offset - (offset & (offset - 1));
        result = encodeAlignment(bytes < lowBit ? bytes : lowBit);
    } else {
        result = encodeAlignment(bytes);
    }
    return (unsigned char)result;
}

// @ 0x1007ab60 forced 0,1,13,14,18,19,20,12,22,21,3,7,8,9,10,11,15,16,4,5,6,2/17; reg id esi; speed off
int WpaTDLeafIsSymWithMemRefAlignInfo(Tuple *leaf, __int64 *alignment)
{
    tagSYM *sym;
    switch (leaf->kind) {
    case 2:
        if (leaf->sym->storage == 4 && (leaf->sym->flags_b & 0x20) && NoCodeGenPass.value)
            sym = leaf->sym->copy;
        else
            sym = 0;
        break;
    case 3:
        sym = leaf->sym;
        break;
    default:
        sym = 0;
        break;
    }
    if (sym) {
        if (sym->symbol && (sym->symbol->flags & 0x20000000))
            return 0;
        *alignment = WpaTDFindSymAlignment(sym);
        return 1;
    }
    if (!trackedLeaf(leaf) || !leaf->ud_link)
        return 0;
    unsigned id = (unsigned)leaf->ud_link->field_14 >> 2;
    if (!id)
        return 0;
    *alignment = tlsContext.tls_11564[id];
    return 1;
}

// @ 0x1007ac30 forced 0,1,2,6,7,8,9,10,11,3,4,5
int WpaTDLeafIsConstWithMemRefAlignInfo(Tuple *leaf, __int64 *alignment)
{
    int found = 0;
    union ConstValue {
        __int64 whole;
        struct { unsigned low, high; } half;
    } value;
    if (WpaTDLeafIsConst(leaf, &value.whole)) {
        // A zero constant is tested word by word: the original compares each 32-bit half with zero.
        if (value.half.low == 0 && value.half.high == 0) {
            *alignment = encodeAlignment(64);
            found = 1;
        } else {
            unsigned char bytes = WpaTDConvertIntValToAlign(value.whole);
            if (bytes) {
                *alignment = encodeAlignment(bytes);
                found = 1;
            }
        }
    }
    return found;
}

// @ 0x1007a270 forced 0,3,5,6,7,4~/1,2
int WpaTDLeafHasMemRefAlignInfoExtended(Tuple *leaf, __int64 *alignment)
{
    if (SkipAlignmentHere())
        return 0;
    return WpaTDLeafIsSymWithMemRefAlignInfo(leaf, alignment) ||
           WpaTDLeafIsConstWithMemRefAlignInfo(leaf, alignment);
}
