struct tagSYM;
class Tuple;
enum BASE_TYPE_ID_TYPE;

struct ptrInfo {
    int field_0;
    int field_4;
    int pad[6];
    tagSYM *sym;   // 0x20
};

struct Table {
    int pad[0x38 / 4];
    int field_38;
};
struct CompileUnit {
    int pad[0x8c / 4];
    Table *table;   // 0x8c
};

struct callStubInfo *__fastcall sub_102342d0();

struct DPCCodeEmitter {
    int pad[0xd8 / 4];
    int field_d8;
protected:
    template <int N> int __thiscall GenNoOp(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    static unsigned __fastcall GetSymHLSLSize(tagSYM *);
    static unsigned __fastcall GetMathOpPtrToSize(Tuple *);
};

// @ 0x10227d20 forced 0,1,4,5,3,2,6,7
template <int N>
int __thiscall DPCCodeEmitter::GenNoOp(unsigned a, const ptrInfo &p, Tuple *t, unsigned b, BASE_TYPE_ID_TYPE c, unsigned d)
{
    int result = 0;
    CompileUnit *cu = (CompileUnit *)sub_102342d0();
    if (a == cu->table->field_38)
        result = 1;
    else if (a > (unsigned)field_d8) {
        unsigned size = GetSymHLSLSize(p.sym);
        if (size < GetMathOpPtrToSize(t))
            result = 1;
    } else if (!p.field_0 || !p.field_4)
        result = 1;
    return result;
}

template int __thiscall DPCCodeEmitter::GenNoOp<3>(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
