// Functions of ssa_alias.obj, sizeopt.obj and ssa_core.obj reconstructed together.
// Offsets are read off the code of 17.00.61030.
// build: /O2
#include "tuple.h"
#include "context.h"

// Symbols, as these functions see them.
struct tagSYM {
    int field_0;                    // 0x00
    int field_4;                    // 0x04
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char field_a;          // 0x0a
    unsigned char field_b;
    tagSYM *field_c;                // 0x0c
    tagSYM *field_10;               // 0x10
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;              // 0x20
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;                   // 0x38
    int field_3c;
    int field_40;
    int field_44;                   // 0x44
};

// A node of the PAS list returned by ItfGetPas.
struct tagPAS {
    tagPAS *next;               // 0x00
    tagSYM *sym;                    // 0x04
};

tagPAS *__fastcall ItfGetPas(unsigned index);

extern const unsigned long RegAttrib[];
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T v; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

// Whether a kind is an operand; the mask is returned by value, which keeps the original's `and edx, 0xffe`.
static __forceinline int LeafMask(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10084a70 forced 0,1,4,5,6,9,10,11,12,13,14,15,16,17,18,19,20,21,22,24,25,2,3,26,43,7,8,27,28,29,30,31,32,33,37,38,39,42,34,36,40,41,35/23; prio _leaf$1 1; prio _t$1 2; prio _pass$1 3; prio __tls_index$1 4; prio __tls_array$1 last; reg _leaf$1 eax; reg _t$1 esi; reg _pass$1 edi; reg __tls_index$1 ebx; copyprop L46#1 off; copyprop L46#4 off; copyprop L46#13 off; reg _op$1 eax; reg _wide$1 ecx
void __fastcall SsaOptInitializeInstr(Tuple *t, int flag)
{
    Tuple *leaf = t->src;
    t->field_14 = 0;
    int pass = 0;
    while (leaf || (!pass++ && (leaf = t->dst))) {
            if (LeafMask(leaf)) {
                leaf->prev = 0;
                leaf->field_14 = 0;
            }
            if (leaf->kind == 3) {
                for (tagSYM *sym = ((tagSYM *)leaf->field_24)->field_c; sym; sym = sym->field_10)
                    sym->field_a |= 0x80;
            }
            if (!flag) {
                if (leaf->kind == 1)
                    ++tlsContext.tls_114a8;
                else if (leaf->kind == 2) {
                    tagSYM *sym = (tagSYM *)leaf->field_24;
                    if (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6)
                        ++tlsContext.tls_114a8;
                    else if (NoCodeGenPass.v) {
                        if (!(sym->field_44 & 4)) {
                            leaf = leaf->next;
                            continue;
                        }
                        ++tlsContext.tls_114a8;
                    }
                }
            } else if ((1 << leaf->kind) & 0x66) {
                if (leaf->kind == 1) {
                    tagSYM *sym = (tagSYM *)leaf->field_28;
                    if (!sym || sym->kind != 1 || !(RegAttrib[sym->field_20] & 4))
                        ++tlsContext.tls_114a8;
                } else {
                    ++tlsContext.tls_114a8;
                }
            }
            leaf = leaf->next;
    }

    if (t->kind == 0x12) {
        // The original keeps the number twice, as read and cut to 16 bits, and cuts it again for the last test;
        // the __assume keeps the first copy alive until there.
        unsigned wide = t->field_48;
        unsigned short op = (unsigned short)(short)wide;
        if (op == 0xdb || op == 0x11e || (op = (unsigned short)(short)wide, __assume(wide != 0), op == 0x14c)) {
            for (Tuple *p = t->dst; p; p = p->next) {
                if (p->kind != 0xb)
                    continue;
                tagPAS *node = ItfGetPas((unsigned)p->field_24);
                tagPAS *outer = 0;
                while (node) {
                    tagSYM *sym = node->sym;
                    if (sym->kind == 0xc) {
                        outer = node;
                        node = (tagPAS *)sym->field_38;
                        if (!node) {
                            node = outer->next;
                            continue;
                        }
                        sym = node->sym;
                    }
                    do {
                        sym->field_a |= 0x80;
                        sym = sym->field_10;
                    } while (sym);
                    node = node->next;
                    if (!node && outer) {
                        node = outer->next;
                        outer = 0;
                    }
                }
            }
        }
    }
}
