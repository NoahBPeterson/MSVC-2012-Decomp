// Machine-dependent part of the local global optimizer: the dead high bits of a source.
// The operand kinds that matter here.
enum {
    KIND_REG = 1,
    KIND_ADDR = 3,
    KIND_FPCONST = 4,
    KIND_CONST = 5,
    KIND_INTCONST = 7,
};

class Tuple {
public:
    Tuple *prev;                    // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char field_d[3];
    unsigned short type;            // 0x10  the size in bytes in the low 12 bits
    char field_12[2];
    unsigned def;                   // 0x14  the definition's number, above two flag bits
    char field_18[4];
    unsigned char field_1c;         // 0x1c
    char field_1d[0x13];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct Use;
extern __declspec(thread) Use **tls_ed10;   // the uses of each definition

unsigned __fastcall LgoGetDstHighDead(Tuple *);

#define SIZE(t) ((t)->type & 0xfff)
#define IS_IMM(t)                                                                          \
    ((t)->kind == KIND_INTCONST || (t)->kind == KIND_FPCONST                               \
     || ((t)->kind == KIND_ADDR && (t)->opcode != 0x4fc)                                   \
     || ((t)->kind == KIND_CONST && ((t)->opcode == 0x502 || (t)->opcode == 0x503)))

// @ 0x10199530 forced 0,2,9,1,3,4,5,6,7,8,39,40,41,64,15,16,17,18,19,55,74,21,10,11,12,13,14,58,59,61,30,22,23,20,33,34,42,43,44,66,45,31,29,32,36,37,53,54,35,26,24,27,28~,46,47,48,49,65~,38,25,56,57,60~,50/51,52,62,63,67,68,69,70,71,72,73~; counts entry=1024 fill bi@1.0=0:0:0 v@1=2:64,4:64,5:96,20:32,38:64,40:256,41:64,42:32,44:32,46:64,48:64,50:64,52:32,54:32,56:32,58:32; speed off; prio _leaf$1 first; reg _leaf$1 edi
// How many of the high bits of a source operand the instruction does not need.
unsigned __fastcall LmdComputeSrcHighDead(Tuple *t, Tuple *operand)
{
    unsigned dead = 0;
    unsigned position = 0;
    Tuple *src = t->src;
    unsigned bits = 0;                  // for an extension: the low bits it seems to read
    Tuple *leaf;

    for (leaf = src; leaf; leaf = leaf->next) {
        position++;
        if (operand == leaf)
            break;
    }
    switch (t->opcode) {
    case 0x13b: {
        Tuple *dst = t->dst;
        if (dst->kind == KIND_REG && src->kind == KIND_REG && position == 1)
            dead = LgoGetDstHighDead(dst);
        break;
    }
    case 3:
    case 0xa:
    case 0x16d:
    case 0x2b5: {
        Tuple *dst = t->dst;
        if (tls_ed10[dst->next->def >> 2] == 0) {
            if (dst->kind == KIND_REG && src->kind == KIND_REG && src->next->kind == KIND_REG) {
                if (position <= 2)
                    dead = LgoGetDstHighDead(dst);
            } else if ((dst->kind == KIND_REG && src->kind == KIND_REG && src->next->kind != KIND_REG)
                       || (dst->kind == KIND_REG && src->kind == KIND_REG && IS_IMM(src->next))) {
                if (position == 1)
                    dead = LgoGetDstHighDead(dst);
            }
        }
        break;
    }
    case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29:
    case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31:
        if (position == 3 || position == 1)
            dead = LgoGetDstHighDead(t->dst);
        break;
    case 0x32:
        if (!(leaf->field_1c & 0x80))
            dead = (8 - SIZE(t)) * 8;
        break;
    // One arm for each opcode: with the equal ones together, c2 sets the 0x20 once, before the switch.
    case 0x15b:
        bits = 8;
        break;
    case 0x15c:
        bits = 0x20;
        break;
    case 0x15d:
        bits = 0x10;
        break;
    case 0x160:
        bits = 8;
        break;
    case 0x161:
        bits = 0x20;
        break;
    case 0x162:
        bits = 0x10;
        break;
    case 0x577:
        if (t->dst == 0)
            dead = (8 - SIZE(leaf)) * 8;
        break;
    }
    if (bits != 0 && position == 1) {
        dead = LgoGetDstHighDead(t->dst);
        if (dead <= 0x40 - bits)
            dead = 0x40 - bits;
    }
    return dead;
}
