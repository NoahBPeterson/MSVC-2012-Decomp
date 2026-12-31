// Break a scheduling dependence by folding the other instruction into
// the base, index, scale or displacement of a memory operand.
#include "tuple.h"
#include "accessors.h"
enum tagMEMPOOL : int;
struct tagSYM;

// Read again at each use, as the original does.
CHECKED_READ(exponent)

struct tagDAGNODE {
    char pad_0[0x1c];
    Tuple *atom;
    char pad_20[6];
    unsigned short count;
};
struct tagDAGEDGE {
    char pad_0[8];
    tagDAGNODE *producer, *consumer;
    char pad_10[6];
    unsigned char action : 5;
    unsigned char removeNode : 1;
};

void DagRemoveDep(tagDAGEDGE *);
void SchRemoveDag(tagDAGNODE *);
void DagMakeForwardControlDep(tagDAGNODE *);
void SchmdUpdateProLogList(Tuple *, Tuple *);
unsigned long MapOpcode(unsigned long);

// The steps that several actions share are macros, not inline functions: the
// recorded profile knew each use apart, and c2 laid each out by its own counts.

// The first operand of kind k in the list that starts at first.
#define FIND_OPERAND(op, first, k) \
    for (op = (first); op && op->kind != (k); op = op->next)

static __forceinline int scale(Tuple *op)
{
    int factor = 1 << Read_exponent(op);
    __assume(factor != 0);      // keeps the factor a value of its own: the original does not fold it into the sum
    return factor;
}

static __forceinline void setExponent(Tuple *op, unsigned exponent)
{
    __assume(op != 0);
    op->exponent = exponent;
}

static __forceinline unsigned exponentOf(unsigned factor)
{
    return factor == 1 ? 0 : factor == 2 ? 1 : factor == 4 ? 2 : 3;
}

// instruction adds amount to a register (or subtracts it) that is the base or
// the index of mem: correct the displacement for it (op is += or -=).
#define ADJUST(mem, op, instruction, amount) \
    { \
        int change = amount; \
        if (mem->src && instruction->dst->reg == mem->src->reg) \
            mem->displacement op change; \
        if (mem->dst && instruction->dst->reg == mem->dst->reg) \
            mem->displacement op change * scale(mem); \
    }

static __forceinline void appendRegister(Tuple *mem, Tuple *instruction, Tuple *source)
{
    Tuple *copy = Tuple::Copy(source->src->next, (tagMEMPOOL)0);
    Tuple::AppendSrc(instruction, copy);
    if (mem->dst)
        mem->src = copy;
    else {
        setExponent(mem, 0);
        mem->dst = copy;
    }
    mem->opcode_u32 = MapOpcode(0x4ff);
}

// Take the operand op of a memory operand off instruction.
#define UNLINK_OPERAND(instruction, op) \
    if (op) { \
        op->operandFlags &= ~0x80u; \
        Tuple::UnlinkSrc(instruction, op); \
        Tuple::Free(op); \
        op = 0; \
    }

// Give the memory operand of instruction a copy of source as its operand op.
#define COPY_OPERAND(instruction, op, source) \
    if (source) { \
        op = Tuple::Copy(source, (tagMEMPOOL)0); \
        op->operandFlags |= 0x80; \
        Tuple::AppendSrc(instruction, op); \
        op->operandFlags |= 0x40; \
    }

// The actions, as SchmdDepIsBreakable numbers them. Below 16 the consumer's memory
// operand takes in what the producer does to its base or index:
//   1, 3    add or subtract of a constant        11, 12  increment, decrement
//   2       add of a register                    4       multiply by 1, 2, 4 or 8, as the scale
//   5, 6    lea: the whole address               7..10   lea as base or index only
// From 16 on the producer's operand is corrected for what the consumer does to the
// register afterwards, so that the two can change places:
//   16, 17  add or subtract of a constant        21, 22  increment, decrement
//   18      add of a register                    19, 20  lea of the base, of the index
// @ 0x100e5fa0 forced counts entry=21200 fill bi@5.0=0:0:0 bi@301.0=0:0:0 bi@329.0=0:0:0 L5#1=15000/6200 L7#1=8000/33200 L7#2=13200/20000 switch@L14=0:1000,2:300,4:750,5:750,6:50,7:50,8:175,9:175,10:450,11:200,15:5000,16:500,18:10000,19:900,20:850,21:250 L16#2=0/1000 L16#3=800/200 L31#2=100/400 L34#1=0/850 L34#2=450/400 L37#2=170/80 L59#2=1500/0 L61#1=1500/0 L73#1=0/140 L73#2=100/40 L74#1=30/70 L88#2=350/20 L105#2=10000/10 L111#2=900/0 L123#1=21200/0 L125#1=18200/3000; speed off; reg _node$1#1 edx; reg _instruction$1 ecx; reg _addr$1#2 ecx; reg _addr$1#6 ecx; reg _addr$1#8 ecx
int __fastcall SchmdBreakDep(tagDAGEDGE *edge)
{
    tagDAGNODE *node = edge->producer;
    Tuple *producer = node->atom;
    Tuple *consumer = edge->consumer->atom;
    Tuple *instruction = edge->action < 16 ? consumer : producer;
    Tuple *op, *mem;
    FIND_OPERAND(op, instruction->src, 6);
    mem = op;
    if (!mem) {
        FIND_OPERAND(op, instruction->dst, 6);
        mem = op;
    }

    switch (edge->action) {
    case 1:
        ADJUST(mem, +=, producer, producer->src->next->access)
        break;
    case 3:
        ADJUST(mem, -=, producer, producer->src->next->access)
        break;
    case 11:
        ADJUST(mem, +=, producer, 1)
        break;
    case 12:
        ADJUST(mem, -=, producer, 1)
        break;
    case 16:
        ADJUST(mem, -=, consumer, consumer->src->next->access)
        break;
    case 17:
        ADJUST(mem, +=, consumer, consumer->src->next->access)
        break;
    case 21:
        ADJUST(mem, -=, consumer, 1)
        break;
    case 22:
        ADJUST(mem, +=, consumer, 1)
        break;
    case 2:
        appendRegister(mem, consumer, producer);
        break;
    case 18:
        appendRegister(mem, producer, consumer);
        break;
    case 4: {
        unsigned factor = producer->src->next->access;
        if (!mem->dst) {
            mem->dst = mem->src;
            setExponent(mem, exponentOf(factor));
            mem->src = 0;
        } else {
            setExponent(mem, exponentOf(scale(mem) * factor));
        }
        // fall through
    }
    case 5:
    case 6: {
        Tuple *addr;
        FIND_OPERAND(addr, producer->src, 5);
        UNLINK_OPERAND(consumer, mem->src)
        UNLINK_OPERAND(consumer, mem->dst)
        COPY_OPERAND(consumer, mem->src, addr->src)
        COPY_OPERAND(consumer, mem->dst, addr->dst)
        mem->opcode_u32 = MapOpcode(addr->opcode_u32);
        setExponent(mem, Read_exponent(addr));
        mem->field_2c = addr->field_2c;
        mem->displacement += addr->displacement;
        break;
    }
    case 7:
    case 8: {
        Tuple *addr;
        FIND_OPERAND(addr, producer->src, 5);
        if (addr->src) {
            mem->src->sym = addr->src->sym;
            mem->src->reg = addr->src->reg;
        } else {
            mem->src->sym = addr->dst->sym;
            mem->src->reg = addr->dst->reg;
        }
        mem->field_2c = addr->field_2c;
        mem->displacement += addr->displacement;
        break;
    }
    case 9:
    case 10: {
        Tuple *addr;
        FIND_OPERAND(addr, producer->src, 5);
        mem->field_2c = addr->field_2c;
        mem->displacement += addr->displacement * (1 << Read_exponent(mem));
        if (addr->src) {
            mem->dst->sym = addr->src->sym;
            mem->dst->reg = addr->src->reg;
        } else {
            tagSYM *sym = addr->dst->sym;
            mem->dst->sym = sym;
            tagSYM *reg = addr->dst->reg;
            mem->dst->reg = reg;
            setExponent(mem, Read_exponent(mem) + Read_exponent(addr));
        }
        break;
    }
    case 19: {
        Tuple *addr;
        FIND_OPERAND(addr, consumer->src, 5);
        mem->displacement -= addr->displacement;
        break;
    }
    case 20: {
        Tuple *addr;
        FIND_OPERAND(addr, consumer->src, 5);
        int displacement = mem->displacement;
        displacement -= (1 << Read_exponent(mem)) * addr->displacement;
        mem->displacement = displacement;
        break;
    }
    default:
        // Only the actions assigned by SchmdDepIsBreakable are dispatched here.
        __assume(0);
    }

    DagRemoveDep(edge);
    if (edge->removeNode)
        SchRemoveDag(node);
    else if (!node->count)
        DagMakeForwardControlDep(node);
    SchmdUpdateProLogList(producer, consumer);
    consumer->flags &= ~4;
    producer->flags &= ~4;
    return 1;
}
