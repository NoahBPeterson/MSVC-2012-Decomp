struct tagSYM;
class Tuple;
enum BASE_TYPE_ID_TYPE { BT_INVALID };
struct ptrInfo {
    unsigned kind;
    unsigned field_4;
    char pad[0x18];
    tagSYM *sym;
};
struct Resource {
    char pad[0x38];
    unsigned id;
};
struct Context {
    char pad[0x8c];
    Resource *resource;
};
extern "C" Context *__fastcall sub_102342d0();

class DPCCodeEmitter {
    char pad[0xd8];
    unsigned limit;
protected:
    static unsigned GetSymHLSLSize(tagSYM *);
    static unsigned GetTupHLSLSize(Tuple *);
    template<int N> int GenNoOp(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
};

// @ 0x10227e90 forced 0,1,4,3,2,5,6
template<> int DPCCodeEmitter::GenNoOp<0>(unsigned a, const ptrInfo &pi, Tuple *t, unsigned,
                                         BASE_TYPE_ID_TYPE, unsigned)
{
    int result = 0;
    if (a == sub_102342d0()->resource->id) {
        result = 1;
    } else if (a > limit) {
        unsigned size = GetSymHLSLSize(pi.sym);
        if (size < GetTupHLSLSize(t))
            result = 1;
    } else if (!pi.kind) {
        result = 1;
    }
    return result;
}

// @ 0x10227cd0 forced 0,1,3,4,5,2,6
template<> int DPCCodeEmitter::GenNoOp<2>(unsigned a, const ptrInfo &pi, Tuple *, unsigned,
                                         BASE_TYPE_ID_TYPE, unsigned)
{
    int result = 0;
    if (a == sub_102342d0()->resource->id)
        result = 1;
    else if (a > limit)
        GetSymHLSLSize(pi.sym);
    else if (!pi.kind || !pi.field_4)
        result = 1;
    return result;
}

template<int N> int DPCCodeEmitter::GenNoOp(unsigned a, const ptrInfo &pi, Tuple *, unsigned mode,
                                           BASE_TYPE_ID_TYPE type, unsigned count)
{
    int result = 0;
    if (a == sub_102342d0()->resource->id) {
        result = 1;
    } else if (mode == 1) {
        if (a > limit)
            result = 1;
        else if (pi.kind || (N == 4 ? pi.field_4 == 1 && count > 1 : !pi.field_4))
            result = 1;
    } else if (a <= limit) {
        if (!pi.kind || (N == 4 && !pi.field_4))
            result = 1;
    } else {
        unsigned width = (int)type == 5 ? 8 : 4;
        __assume(width <= 8); // Keep the element width live across the symbol-size query.
        if (GetSymHLSLSize(pi.sym) < width * count)
            result = 1;
    }
    return result;
}

// @ 0x10227d80 exact
template int DPCCodeEmitter::GenNoOp<4>(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x10227e10 exact
template int DPCCodeEmitter::GenNoOp<5>(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
