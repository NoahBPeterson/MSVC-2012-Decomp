// The bit test intrinsics: test a bit of a string of bits in memory, and set, clear or flip it (cgintrin.obj).
#include "expand_memory.h"

#define ABS(x) ((x) >= 0 ? (x) : -(x))

// Two makers that expand_memory.h does not have, by their addresses.
Tuple *sub_100cec10(TupleType);                     // sub_100cec10
Tuple *sub_100b0030(unsigned long, TupleType);      // sub_100b0030
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
extern TupleType g_103fa5cc;

static __forceinline unsigned SourcePas(Tuple *instr)
{
    if (tls_dcf4 && !FWvmSafe.value)
        return MscGetSrcPasIndex(instr);
    return 0;
}

// @ 0x101b3260 forced 0,3,4,14,15,17,18,19,20,24,25,26,28/1,2,5,6,7,8,9,10,11,12,13,16,21,22,23,27; frame align on; cse L11#2 off; cse L11#5 off; cse L11#8 off; cse L11#11 off; cse L11#14 off; reg t477 ecx; reg s712 edx; reg _load$1 eax; reg _base$2#1 edi; reg _base$2#2 eax; reg _value$1#1 eax
Tuple *CgiBitTest(Tuple *instr, unsigned long opcode, Tuple *args[], TupleType type)
{
    Tuple *base = args[0];
    Tuple *bit = args[1];
    unsigned pasIndex = SourcePas(instr);
    TupleType baseType = base->type;
    base = Tuple::MakeUnary(0x13b, baseType, sub_100cec10(baseType), base, Tuple::InsertBefore, instr)->dst;
    Tuple *word, *index;
    __int64 value;
    int size;
    if (bit->kind == 7 && (value = bit->value, size = type.Size(),
            ABS(value / (__int64)(size * 8) * (__int64)(int)type.Size()) < 0x7fffffff)) {
        int mask = ~(size - 1);
        __int64 offset = (value >> 3) & mask;
        value -= offset << 3;
        word = Tuple::MakeIndir(0x4fe, type, 0, (long)offset, base, 0, pasIndex, 0xff);
        index = Tuple::MakeIntConst(g_103fa5cc, value);
    } else {
        word = Tuple::MakeIndir(0x4fe, type, 0, 0, base, 0, pasIndex, 0xff);
        Tuple *load = Tuple::MakeUnary(0x13b, type, sub_100cec10(type), bit, Tuple::InsertBefore, instr);
        index = LoForceOprToType(load->dst, type, instr);
    }
    if (opcode == 0x17 || opcode == 0x16)
        word->memFlags |= 0x100;
    Tuple *t = Tuple::MakeBinary(opcode, word->type, word, word, index, Tuple::InsertBefore, instr);
    if (word->memFlags & 0x100)
        Tuple::Volatilize(t, 0);
    if (tls_dcf4 && !FWvmSafe.value) {
        Tuple::AppendSrc(t, Tuple::MakeSymSet(pasIndex));
        if (opcode != 0x12)
            Tuple::AppendDst(t, Tuple::MakeSymSet(pasIndex));
    }
    if (instr->dst && !IsKind(instr->dst, 0xb)) {
        Tuple *flags = Tuple::MakeTmpReg(g_103fa608);
        flags->reg = tls_113f4 + 0x161;
        flags->sym->def = t;
        Tuple *result =
            Tuple::MakeUnary(0x278, instr->dst->type, instr->dst, flags, Tuple::InsertBefore, instr);
        Tuple::AppendDst(t, flags);
        t = result;
    } else {
        Tuple::AppendDst(t, sub_100b0030(0x161, g_103fa608));
    }
    return t;
}
