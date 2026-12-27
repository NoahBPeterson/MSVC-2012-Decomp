#include "tuple.h"
#include "context.h"

// The reference list and spill chain both run from later positions to earlier ones.
struct tagSYM {
    TupleType type;
    char pad_4[8];
    tagSYM *symbol;
    char pad_10[0x14];
    unsigned long size;
    long offset;
    char pad_2c[0x38];
};
struct Position {
    unsigned number : 29;
    unsigned flags : 3;
};
struct Reference {
    Position position;
    unsigned char kind : 3;
};
struct Spill {
    Position position;
    unsigned flags;
    unsigned long regId;
    Spill *next;
};
struct tagLSRAINTERVAL {
    tagSYM *symbol;
    Reference start, end;
    unsigned long regId;
    int field_18;
    int count;
    int field_20;
    Reference *refs;
    Spill *spills;
};

tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
void NColMdInsertCandStore(Tuple *, tagSYM *, tagSYM *);
void NColMdInsertCandLoad(Tuple *, tagSYM *, tagSYM *);

// @ 0x1019d130 forced 0,1,2,3,5,6,7,8,4~
void LsraInsertReloads(tagLSRAINTERVAL *iv)
{
    tagSYM *sym = iv->symbol;
    unsigned long regId = iv->regId;
    Spill *spill = iv->spills;
    for (int i = 0; i < iv->count; ++i) {
        if (iv->refs[i].kind == 2)
            continue;
        unsigned pos = iv->refs[i].position.number;
        while (spill && pos < spill->position.number) {
            regId = spill->regId;
            spill = spill->next;
        }
        Tuple *instruction = tlsContext.tls_ed3c[pos];
        tagSYM *reg = SymMakeEquiv(&tlsContext.registers[regId], sym->type, sym->size, 0);
        NColMdInsertCandLoad(instruction, sym, reg);
    }
}

// @ 0x1019c1c0 exact
void LsraInsertStores(tagLSRAINTERVAL *iv)
{
    tagSYM *sym = iv->symbol;
    unsigned long regId = iv->regId;
    Spill *spill = iv->spills;
    for (int i = 0; i < iv->count; ++i) {
        if (iv->refs[i].kind != 2)
            continue;
        unsigned pos = iv->refs[i].position.number;
        while (spill && pos < spill->position.number) {
            regId = spill->regId;
            spill = spill->next;
        }
        Tuple *instruction = tlsContext.tls_ed3c[pos];
        tagSYM *reg = SymMakeEquiv(&tlsContext.registers[regId], sym->type, sym->size, 0);
        NColMdInsertCandStore(instruction, sym, reg);
    }
}

inline unsigned short Tuple::get_tupleTypeSize()
{
    return (unsigned short)type.bits & 0xfff;
}

static __forceinline void ColorOperands(Tuple *op, tagLSRAINTERVAL *iv, unsigned long regId)
{
    for (; op; op = op->next)
        if (op->kind == KIND_REG && op->sym->symbol == iv->symbol)
            op->reg = SymMakeEquiv(&tlsContext.registers[regId], op->type,
                                   op->get_tupleTypeSize(), op->sym->offset);
}

// @ 0x10147e70 forced 0,1,2,6,7,8,9,10,11,12,13,20,21,22,14,15,16,17,18,19~,3,4,5
void LsraColorInterval(tagLSRAINTERVAL *iv)
{
    unsigned long regId = iv->regId;
    Spill *spill = iv->spills;
    for (int i = 0; i < iv->count; ++i) {
        unsigned pos = iv->refs[i].position.number;
        while (spill && pos < spill->position.number) {
            regId = spill->regId;
            spill = spill->next;
        }
        Tuple *instruction = tlsContext.tls_ed3c[pos];
        if (iv->refs[i].kind != 2)
            ColorOperands(instruction->src, iv, regId);
        else
            ColorOperands(instruction->dst, iv, regId);
    }
}
