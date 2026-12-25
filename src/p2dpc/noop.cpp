struct tagSYM;
class Tuple;
enum BASE_TYPE_ID_TYPE { BT_VOID = 0, BT_FLOAT, BT_INT, BT_UINT, BT_BOOL, BT_DOUBLE };
struct ptrInfo {
    unsigned kind;
    unsigned field_4;
    char pad[0x18];
    tagSYM *sym;                                    // 0x20
};
struct Resource {
    char pad[0x38];
    unsigned id;                                    // 0x38
};
struct Context {
    char pad[0x8c];
    Resource *resource;                             // 0x8c
};
extern "C" Context *__fastcall sub_102342d0();

class DPCCodeEmitter {
    char pad[0xd8];
    unsigned limit;                                 // 0xd8
protected:
    static unsigned GetSymHLSLSize(tagSYM *);
    static unsigned GetTupHLSLSize(Tuple *);
    template <int N> int GenNoOp(unsigned a, const ptrInfo &pi, Tuple *t, unsigned, BASE_TYPE_ID_TYPE, unsigned);
};

// @ 0x10227c70 exact
template <int N>
int DPCCodeEmitter::GenNoOp(unsigned a, const ptrInfo &pi, Tuple *t, unsigned, BASE_TYPE_ID_TYPE, unsigned)
{
    int result = 0;
    if (a == sub_102342d0()->resource->id) {
        result = 1;
    } else if (a <= limit) {
        if (!pi.kind || !pi.field_4)
            result = 1;
    } else {
        unsigned size = GetSymHLSLSize(pi.sym);
        if (size < GetTupHLSLSize(t))
            result = 1;
    }
    return result;
}

template int DPCCodeEmitter::GenNoOp<1>(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
