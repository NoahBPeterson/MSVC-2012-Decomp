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

// @ 0x10199530 open 87% regalloc: the original keeps src in memory and has t in edx, leaf, dst and bits in edi (prio leaf first, reg t edx, leaf edi, dst edi, bits edi, src and bits last get most of it); the loop entered at its test and the cold area are block order. The range 0x22..0x31 is two compares (cmp 0x21 / jbe, cmp 0x31 / ja) where the switch here makes add -0x22 / cmp 0xf: GoptRangeCmpFold does not fold them when the profile takes the first branch more often than not, and no counts line tried reaches a branch of the switch. The default arm shares the exit in the original: do { switch ... continue } while (0) gives that
// How many of the high bits of a source operand the instruction does not need.
unsigned __fastcall LmdComputeSrcHighDead(Tuple *t, Tuple *operand)
{
    Tuple *src = t->src;
    unsigned dead = 0;
    unsigned position = 0;
    unsigned bits;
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
        return dead;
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
        return dead;
    }
    case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29:
    case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31:
        if (position == 3 || position == 1)
            dead = LgoGetDstHighDead(t->dst);
        return dead;
    case 0x32:
        if (!(leaf->field_1c & 0x80))
            dead = (8 - SIZE(t)) * 8;
        return dead;
    case 0x15b:
    case 0x160:
        bits = 8;
        break;
    case 0x15d:
    case 0x162:
        bits = 0x10;
        break;
    case 0x15c:
    case 0x161:
        bits = 0x20;
        break;
    default:
        return dead;
    case 0x577:
        if (t->dst == 0)
            dead = (8 - SIZE(leaf)) * 8;
        return dead;
    }
    if (position == 1) {
        dead = LgoGetDstHighDead(t->dst);
        if (dead <= 0x40 - bits)
            dead = 0x40 - bits;
    }
    return dead;
}
