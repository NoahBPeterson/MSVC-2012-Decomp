// build: ltcg
// Select a dependence rewrite for SchmdBreakDep. True dependences fold
// the producer into a memory use. Anti-dependences undo the later update.
#include <limits.h>
#include "accessors.h"
#include "tuple.h"
#include "sym.h"
#include "context.h"

struct tagDAGNODE;
struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;
    tagDAGNODE *producer;
    tagDAGNODE *consumer;
    union {
        unsigned flags;
        struct { unsigned char flow : 1, anti : 1, output : 1; };   // the same word, bit by bit
    };
    unsigned short stall;
    unsigned char action : 5;
    unsigned char removeNode : 1;
};
struct tagDAGNODE {
    char pad_0[8];
    tagDAGEDGE *edges;
    char pad_c[0x10];
    Tuple *atom;
    char pad_20[8];
    unsigned short breakable;
    char pad_2a[0x16];
    unsigned char flags;
};

// Read again at each use, as the original does.
CHECKED_READ(kind)
CHECKED_READ(next)
CHECKED_READ(field_38)
struct SchedGlobal { char pad[0x398]; unsigned char flags_398; };
// The thread block through its address: the original computes it again for each of these reads.
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
Tuple *SchmdFindAGI(Tuple *, Tuple *, tagSYM **);
tagDAGEDGE *DagMakeDep(tagDAGNODE *, tagDAGNODE *, unsigned);
tagDAGEDGE *DagMakeOrUpdateDep(tagDAGNODE *, tagDAGNODE *, unsigned);

// The edge of `node` that comes from `on`, if there is one. The whole-program build needs its body: it then knows
// that both arguments stay in their registers.
__declspec(noinline) tagDAGEDGE *DagBackwardDep(tagDAGNODE *on, tagDAGNODE *node)
{
    tagDAGEDGE *e;
    for (e = node->edges; e; e = e->next) {
        if (e->producer == on)
            break;
    }
    return e;
}

// The tests are macros: the profile of the original knows each use of them apart, which a shared inline function does not.
#define USES_STACK_POINTER(op) (Read_kind(op) == KIND_REG && (op)->reg->field_20 == 5)

// The first operand of kind k in the list that starts at first.
#define FIND_OPERAND(op, first, k) \
    for (op = (first); op && op->kind != (k); op = op->next)

static __forceinline unsigned exponent(Tuple *op)
{
    return op->operandFlags & 15;
}

#define IS_SIMPLE_ADDRESS(op) ((op)->opcode == 0x4fe || ((op)->opcode == 0x501 && !exponent(op)))
#define IS_VALID_SCALE(n) ((n) == 1 || (n) == 2 || (n) == 4 || (n) == 8)

// The original computes a sum again for each use of it, as a macro does.
#define MAGNITUDE(n) ((n) < 0 ? -(n) : (n))

static __forceinline int rejectRewrite(tagDAGEDGE *edge)
{
    edge->action = 0;
    return 0;
}

// The original was compiled with a profile that is lost. The counts in the marker are not measured: they were solved for
// from the block order of the original (which block follows which, and in what order c2 placed the chains of blocks).
// @ 0x100e67b0 forced counts entry=113199000 fill L55#1=4881/200 L106#6=14182/269 L106#8=755/479 L110#2=1/0 @479=20 @480=49000 L114#2=632/1749 L114#3=1603/907 L130#1=28187/253 L6#1=50/53 L6#2=53/50 L9#1=62873/115 L144#1=53/50 L147#1=12942000/0 L106#1=414/1319 L106#3=100000/0 L106#7=799/1537 L110#1=1016/1077 L111#1=241/4394 L114#1=705/1526 L116#1=977/1775 L121#1=1533/1441 L106#9=919/838 L131#1=1952/113 L131#2=664/1979 L116#2=1127/893 L134#1=12000/0 L92#1=951/320 L92#2=187/18215 L92#4=53/50 L92#3=50/53 L75#1=14000/0 L44#1=287/111885 L44#2=113543/292 L49#1=86/33355 L49#2=62282/161 L51#1=283/109199 L51#2=167/64272 L53#1=261/965 L55#2=1247/195 L55#5=1221/997 L55#6=6130/157 L53#2=23000/0 L58#1=576/611 L64#1=16201/294 L66#1=53/50 L55#3=1133/237 L55#4=59/65 L51#3=53/50 L51#4=206/38279 L58#2=110/2933 L58#3=112/8549 L59#1=274/20959 L64#2=6361/108 L59#2=50/53 L59#3=53/50 L37#1=697/2163 L30#2=256/51229 L30#3=53/50 L14#1=1146/1081 L16#1=211/145 L20#1=1000/943 L23#1=293/2540 L23#2=17000/0 L217#1=386000/0 L218#1=250000/0 L220#1=44/7951205 L175#1=53/50 L180#1=1167/1234 L180#2=10685/173 L183#1=126/51487 L183#2=6214219/191 L186#1=241/1590136 L186#2=290/9476091 L154#2=89/174 L154#4=2152/761 L178#1=50/53 L178#2=13057/32 L47#1=289/165330 L47#2=40/19 L188#1=10/72000 L188#2=71990/10 bi@597.0=0:0:0 bi@109.0=0:0:0 v@2=2:3860,4:1603,6:3761,8:3886,10:3786,11:15377580 v@1=2:3835,4:3661,6:3810,8:3911,10:113,12:30942,13:8449; speed off; prio _delta$2 120; recalc t1791 off; reg s2121 eax; reg s2122 al; reg t1674 edi; reg t1735 ecx; reg t1771 cl; reg t1688 dl; reg t1736 eax; spill k1#17
int __fastcall SchmdDepIsBreakable(tagDAGEDGE *edge)
{
    int delta = 0;
    tagDAGNODE *consumer = edge->consumer;
    Tuple *producerOp = edge->producer->atom;
    Tuple *consumerOp = consumer->atom;
    if ((edge->producer->flags & 0x20) || (consumer->flags & 0x20))
        return 0;
    tagSYM *reg;
    if (edge->flags & 1) {
        Tuple *mem;
        switch (producerOp->opcode) {
        case 3:
            mem = SchmdFindAGI(producerOp, consumerOp, &reg);
            if (!mem)
                return 0;
            if (Read_kind(Read_next(producerOp->src)) == 7) {
                edge->action = 1;
                delta = Read_next(producerOp->src)->field_28;
            } else {
                if (Read_kind(Read_next(producerOp->src)) != KIND_REG)
                    return 0;
                delta = 0;
                if (!IS_SIMPLE_ADDRESS(mem))
                    return 0;
                edge->action = 2;
            }
            break;
        case 0x75:
            mem = SchmdFindAGI(producerOp, consumerOp, &reg);
            if (!mem || USES_STACK_POINTER(producerOp->dst))
                return 0;
            edge->action = 12;
            delta = -1;
            break;
        case 0xf7:
            mem = SchmdFindAGI(producerOp, consumerOp, &reg);
            if (!mem)
                return 0;
            edge->action = 11;
            delta = 1;
            break;
        case 0x114: {
            mem = SchmdFindAGI(producerOp, consumerOp, &reg);
            if (!mem || mem->field_2c)
                return 0;
            Tuple *op;
            FIND_OPERAND(op, producerOp->src, 5);
            Tuple *addr = op;
            if (!addr || !State()->favorSpeed)
                return 0;
            if (addr->src && USES_STACK_POINTER(addr->src) && !addr->dst)
                return 0;
            if (IS_SIMPLE_ADDRESS(mem)) {
                if ((MAGNITUDE(mem->field_38) < 128 || MAGNITUDE(addr->field_38) < 128) &&
                    MAGNITUDE(mem->field_38 + Read_field_38(addr)) > 128)
                    return 0;
                edge->action = 5;
            } else if (mem->src && Read_kind(mem->src) == KIND_REG && mem->src->reg == reg) {
                if (!IS_SIMPLE_ADDRESS(addr))
                    return 0;
                edge->action = 7;
            } else {
                unsigned shift = addr->opcode == 0x4fe ? 0 :
                                 addr->opcode == 0x501 ? exponent(addr) : 99;
                shift += exponent(mem);
                if (shift > 3)
                    return 0;
                edge->action = 9;
            }
            delta = addr->field_38;
            break;
        }
        case 0x163: {
            mem = SchmdFindAGI(producerOp, consumerOp, &reg);
            if (!mem || Read_kind(Read_next(producerOp->src)) != 7)
                return 0;
            int factor = Read_next(producerOp->src)->field_28;
            if (!mem->dst && IS_VALID_SCALE(factor))
                edge->action = 4;
            else {
                if (mem->src)
                    return 0;
                // An unsupported product leaves the old action intact here.
                int product = (int)((1u << exponent(mem)) * factor);
                if (IS_VALID_SCALE(product))
                    edge->action = 4;
            }
            break;
        }
        case 0x29e:
            mem = SchmdFindAGI(producerOp, consumerOp, &reg);
            if (!mem || USES_STACK_POINTER(producerOp->dst) || Read_kind(Read_next(producerOp->src)) != 7)
                return 0;
            edge->action = 3;
            delta = (int)(0u - Read_next(producerOp->src)->field_28);
            break;
        default:
            return 0;
        }

        // The register-add action is recognized above, then explicitly rejected. So is a displacement that appears, or
        // that outgrows its signed byte.
        if (edge->action == 2 ||
            (!mem->field_2c && !State()->favorSpeed && !mem->field_38 && delta) ||
            (MAGNITUDE(Read_field_38(mem)) < 128 &&
             MAGNITUDE(Read_field_38(mem) + delta) >= 128))
            return rejectRewrite(edge);

        edge->removeNode = 0;
        if (edge->anti || edge->output) {
            if (producerOp->opcode != 0x114)
                return rejectRewrite(edge);
            Tuple *addr = producerOp->src;
            if (addr->src && (addr->src->kind != KIND_REG || addr->src->reg == reg))
                return rejectRewrite(edge);
            if (addr->dst && addr->dst->reg == reg)
                return rejectRewrite(edge);

            // Preserve the other dependence on a new edge and use the paired action.
            tagDAGEDGE *other = DagMakeDep(edge->producer, consumer, edge->flags & ~1u);
            if (other->output)
                other->stall = 1;
            ++edge->consumer->breakable;
            edge->flags = 1;
            ++edge->action;
            return 1;
        }

        // Carry the producer's prerequisites over to the consumer.
        for (tagDAGEDGE *p = edge->producer->edges; p; p = p->next) {
            if (p->flow && !DagBackwardDep(p->producer, consumer)) {
                tagDAGEDGE *added = DagMakeDep(p->producer, consumer, 1);
                added->stall = edge->stall;
                if (((SchedGlobal *)tlsContext.module)->flags_398 & 0x40)
                    p->stall = 1;
            } else if (p->flags & 0x80000) {
                DagMakeOrUpdateDep(p->producer, consumer, 0x80000);
            }
        }
        ++edge->consumer->breakable;
        return 1;
    }

    if (!(edge->flags & 2))
        return 0;
    // Only the address calculation is eligible with the generic stall model.
    if ((((SchedGlobal *)tlsContext.module)->flags_398 & 0x40) && consumerOp->opcode != 0x114)
        return 0;

    Tuple *mem;
    switch (consumerOp->opcode) {
    case 3:
        mem = SchmdFindAGI(consumerOp, producerOp, &reg);
        if (!mem || USES_STACK_POINTER(consumerOp->dst) || Read_kind(Read_next(consumerOp->src)) != 7)
            return 0;
        edge->action = 16;
        delta = (int)(0u - Read_next(consumerOp->src)->field_28);
        break;
    case 0x75:
        mem = SchmdFindAGI(consumerOp, producerOp, &reg);
        if (!mem)
            return 0;
        edge->action = 22;
        delta = 1;
        break;
    case 0xf7:
        mem = SchmdFindAGI(consumerOp, producerOp, &reg);
        if (!mem || USES_STACK_POINTER(consumerOp->dst))
            return 0;
        edge->action = 21;
        delta = -1;
        break;
    case 0x114: {
        mem = SchmdFindAGI(consumerOp, producerOp, &reg);
        if (!mem)
            return 0;
        Tuple *op;
        FIND_OPERAND(op, consumerOp->src, 5);
        Tuple *addr = op;
        if (!addr || addr->field_2c)
            return 0;
        if (!(addr->opcode == 0x4fe && addr->src->reg == reg) &&
            !(addr->opcode == 0x501 && addr->dst->reg == reg && !exponent(addr)))
            return 0;
        __int64 offset = mem->field_38;
        if (mem->src && mem->src->reg == reg) {
            offset -= addr->field_38;
            if (offset > INT_MAX || offset < INT_MIN)
                return 0;
            edge->action = 19;
        } else {
            if (!mem->dst || mem->dst->reg != reg)
                return 0;
            // The scaled product wraps to 32 bits before the wide subtraction.
            int amount = (int)((1u << exponent(mem)) * addr->field_38);
            offset -= amount;
            if (offset > INT_MAX || offset < INT_MIN)
                return 0;
            edge->action = 20;
        }
        delta = (int)(0u - addr->field_38);
        break;
    }
    case 0x29e:
        mem = SchmdFindAGI(consumerOp, producerOp, &reg);
        if (!mem || Read_kind(Read_next(consumerOp->src)) != 7)
            return 0;
        delta = Read_next(consumerOp->src)->field_28;
        edge->action = 17;
        break;
    default:
        return 0;
    }

    // A displacement that would become negative on the stack pointer is refused as well.
    if ((unsigned char *)reg != ((unsigned char * &)tlsContext.registers) + 0x1f4 ||
        (int)((unsigned)mem->field_38 + delta) >= 0) {
        if (!tlsContext.favorSpeed && (edge->action == 18 || (!mem->field_2c && !mem->field_38 && delta)))
            return rejectRewrite(edge);
        if (!edge->output) {
            edge->removeNode = 0;
            ++consumer->breakable;
            return 1;
        }
    }
    return rejectRewrite(edge);
}
