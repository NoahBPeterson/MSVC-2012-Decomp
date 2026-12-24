// build: ltcg
// mdmisc.obj, finlower.obj and lower.obj: operand replacement and call-return lowering.
#include "tuple.h"

struct tagSYM {
    char pad_0[8];
    unsigned char field_8;          // 8
    char pad_9;
    unsigned char field_a;          // a
    char pad_b;
    tagSYM *field_c;                // c
    char pad_10[8];
    void *field_18;                 // 18
    char pad_1c[4];
    unsigned long field_20;         // 20
    char pad_24[4];
    tagSYM *field_28;               // 28
};

enum { KIND_SYM = 0xc };

extern const __int64 Opcode_dope[];

// The thread's state, from where this file's own link puts it.
struct ThreadState {
    char pad_20[0xdd08 - 0x20];
    int field_dd08;
    char pad_dd0c[0x113f4 - 0xdd0c];
    char *registers;                // 113f4: 0x64 bytes each
};
extern __declspec(thread) ThreadState tls_20;

int __fastcall LoMdCanReplaceRegWithReg(Tuple *a, Tuple *b);
extern unsigned char g_10006908[];

__declspec(noinline) int __fastcall LoMdCanReplaceRegWithReg(Tuple *a, Tuple *b)
{
    unsigned op = b->opcode;
    if (op == 0 || op >= 0x4f5)
        return 0;
    if (op == 0x13b) {
        Tuple *operand = b->src;
        if (operand->kind != 6)
            operand = b->dst;
        if (operand->kind == 6 && operand->opcode == 0x504 && operand->src)
            return 0;
    }
    return g_10006908[op * 11] != 2;
}

// @ 0x10075230 forced 0,4,5,6,10,11,12,39,40,41,43,93,96,97,3,44,45,7,8,9,92,42~,13,14,15,16,25,26,27,46,63,64,65,74,75,28,29,83,73,84,17,18,19,20,21,22,30,36,37,38,23,24,31,32,33,34,35,85,86,87,88,66,67,68,69,70,71,95,47,48,49,50,51,52,53,54,61,62,76,77,78,89/1,2,55,56,57,58,59,60,72~,79,80,81,82,90,91,94
int __fastcall MdmCanReplaceOperandWithReg(Tuple *t, Tuple *op, tagSYM *sym)
{
    unsigned opcode = t->opcode;
    if (opcode >= 0x529 && (opcode <= 0x52a || opcode == 0x577))
        return 0;
    if (t->kind == 0xe)
        return 0;
    if (t->kind == 0xc && (Opcode_dope[opcode] & 0x40)) {
        Tuple *dst = t->dst;
        if (dst && dst->kind == KIND_REG && dst->reg->field_c == op->reg->field_c)
            return 0;
    }
    switch ((unsigned)t->opcode) {
    // A label of its own for these: c2 builds its tree of compares from 55 ranges, not 52.
    case 0x121: case 0x204: case 0x205: case 0x206: case 0x207:
        ;
    case 0x16: case 0x17: case 0x19: case 0x1a: case 0x1b: case 0x1d: case 0x1e: case 0x1f: 
    case 0x4f: case 0x56: case 0x59: case 0x70: case 0x71: case 0x76: case 0x7e: case 0x80: 
    case 0x81: case 0xf3: case 0xf4: case 0xf8: case 0xf9: case 0xfa: case 0x101: case 0x102: 
    case 0x11f: case 0x120: case 0x122: case 0x123: case 0x125: case 0x126: 
    case 0x127: case 0x128: case 0x13a: case 0x141: case 0x153: case 0x158: case 0x163: 
    case 0x168: case 0x170: case 0x171: case 0x1d4: case 0x1d5: case 0x1fe: case 0x208: case 0x209: case 0x20a: case 0x20b: 
    case 0x20c: case 0x20d: case 0x20e: case 0x20f: case 0x212: 
    case 0x21c: case 0x220: case 0x221: case 0x223: case 0x224: case 0x225: case 0x29c: 
    case 0x2af: case 0x2b0: case 0x2b1: case 0x2b2: case 0x2b3: case 0x2c4: case 0x2c5: 
    case 0x2c6: case 0x2c7: case 0x2c8: case 0x2c9: case 0x2ca: case 0x2cb: case 0x2cc: 
    case 0x46f: case 0x470: case 0x4e9: case 0x4ea: case 0x4eb: case 0x4ec: case 0x4ed: 
    case 0x4ee: 
        break;
    // X
    case 0x13b: 
        {
            Tuple *dst = t->dst;
            if (dst->kind == 6 && dst->opcode == 0x504)
                return 0;
            if (t->src->kind == 6 && t->src->opcode == 0x504)
                return 0;
            return LoMdCanReplaceRegWithReg(t, t);
        }
    // t64
    case 0x2: case 0x3: case 0xa: case 0x32: case 0x16d: case 0x21b: case 0x29e: case 0x2a4: 
    case 0x2b5: 
        {
            if (op->reg->field_c != (tagSYM *)(tls_20.registers + 0x64))
                return 1;
            return t->src->next->kind != 7 && tls_20.field_dd08 != 0;
        }
    // tc8
    case 0x200: case 0x203: case 0x215: case 0x216: case 0x21a: case 0x288: case 0x289: 
    case 0x28a: case 0x28b: 
        return op->reg->field_c != (tagSYM *)(tls_20.registers + 0xc8);
    // P244
    case 0x243: case 0x244: case 0x24c: 
        if (t->src->next->next != op)
            return 1;
        break;
    // P4e1
    case 0x4e1: 
        return op != t->src->next;
    // S
    case 0x472: case 0x473: 
        return op == t->src;
    default:
        return LoMdCanReplaceRegWithReg(t, t);
    }
    return 0;
}
