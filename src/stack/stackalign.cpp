// build: /O2
// Propagate the maximum stack alignment over the symbols of a function (stack.obj).
#include "internal.h"

extern __declspec(thread) int tls_index;

struct AlignState {
    char pad_0[0x10];
    void *first;                                // +0x10
};
struct StackThreadState {
    char field_8[0x11534 - 8];
    AlignState *module;                         // 0x11534
};
extern __declspec(thread) StackThreadState tls_8;

struct AlignSym {
    TupleType type;                             // +0
    int field_4;                                // +4
    unsigned char byte_8;                       // +8
    char pad_9[2];
    unsigned char byte_b;                       // +0xb
    AlignSym *field_c;                          // +0xc
    char pad_10[0x30 - 0x10];
    unsigned char byte_30;                      // +0x30
    char pad_31[0x64 - 0x31];
};

struct AlignList {
    void *next;                                 // +0
    void *innerEnd;                             // +4
    char pad_8[0xc - 8];
    AlignSym inner;                             // +0xc
};

struct AlignFunc {
    char pad_0[0x4c];
    int field_4c;                               // +0x4c
    char pad_50[0xc];
    unsigned char byte_5c;                      // +0x5c
};

extern TupleType g_103f3398;
extern TupleType g_103f339c;
extern TupleType g_103f33a0;

static __forceinline unsigned short SizeOf(AlignSym *s) { __assume(s != 0); return (unsigned short)s->type.bits & 0xfff; }

static __forceinline unsigned BaseOf(AlignSym *s) { return s->type.bits >> 12 & 0x1f; }

// One of the three vector types themselves, or a type of their kind that is no larger.
#define IS_VECTOR(t) ((t).bits == g_103f3398.bits || (t).bits == g_103f339c.bits || (t).bits == g_103f33a0.bits || \
    (BaseOf(s) == 0xc && SizeOf(s) <= 0x10) || \
    (BaseOf(s) == 0xd && SizeOf(s) <= 0x10) || \
    (BaseOf(s) == 0xe && SizeOf(s) <= 0x10))

static __forceinline int Alignment(AlignSym *s)
{
    return (int)((unsigned __int64)1 << (unsigned char)(s->byte_30 - 1));
}

// @ 0x10092af0 forced 0,23,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,24,25,29,30,31,26,35,27,28,34~,32,33/36; counts entry=1000 L5#1=500/500 L9#1=1000/5000 L10#1=5000/200000 L11#1=10000/190000 L11#2=190000/10 L13#1=169000/1000 L13#2=700/300 L13#3=150/150 L13#4=50/100 L15#1=100/169900 L16#1=169000/900 L18#1=10/169000 L18#2=10/169000 L18#3=10/169000 L18#4=168900/100 L18#5=50/50 L18#6=168800/100 L18#7=50/50 L18#8=168700/100 L18#9=50/50 L20#1=10/100 L24#1=100/50 L27#1=1000/0 fill; reg t501 edx
void __fastcall StkSetStackAlignment(tagFUNC *func)
{
    AlignFunc *f = (AlignFunc *)func;
    int align = 16;
    int max = f->field_4c;
    max = max > align ? max : align;
    f->field_4c = max;
    StackThreadState *state = &tls_8;
    __assume(state != 0);
    for (AlignList *o = (AlignList *)state->module->first; o; o = (AlignList *)o->next) {
        for (AlignSym *s = &o->inner; (void *)s < o->innerEnd; ++s) {
            if (s->byte_8 == 0x10 || s->field_c != s)
                continue;
            if (s->byte_8 != 3 && s->byte_8 != 4 && s->byte_8 != 5 && s->byte_8 != 6)
                continue;
            if (!(s->byte_b & 0x10)) {
                if (s->field_c->field_4 != 0)
                    continue;
                if (!(IS_VECTOR(s->type)))
                    continue;
                if (!(s->byte_b & 4))
                    continue;
            }
            int wanted = Alignment(s);
            align = align > wanted ? align : wanted;
        }
    }
    if (max < align) {
        f->byte_5c |= 1;
        f->field_4c = align;
    }
}
