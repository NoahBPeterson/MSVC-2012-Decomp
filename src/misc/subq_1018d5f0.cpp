// build: /Zc:wchar_t-
// @ 0x1018d5f0 forced 0,2,3,4,5,6,14,7,8,9,10,11,13,15,16,1/12; codemotion L22 on
// TupleType MscGetIntrinReturnType(int) from misc.obj.
class TupleType {
public:
    unsigned bits;
    TupleType() { }
    void Clear() { bits = 0; }
    TupleType(const TupleType &t) : bits(t.bits) { }
};
struct tagINTR_INFO {
    __int64 flags;
    TupleType type;
    int field_c;
    int field_10;
    int field_14;
};
struct tagINTR_ARGS {
    short number;
    TupleType ret;
    TupleType args[8];
};
extern const tagINTR_INFO Intrin_attrs[];
extern const tagINTR_ARGS Diff_arg_intrinsics[];
extern TupleType g_103e8170;
extern __declspec(thread) char tls_8[];
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

// One result object with one store for both table lookups: the original delays the save of edi past the early results.
TupleType __fastcall MscGetIntrinReturnType(int intrin)
{
    TupleType result;
    if (intrin == 0x17c) {
        result = g_103e8170;
    } else {
        char *state = tls_8;
        __assume(state != 0);
        if (*(int *)(state + 0x123ec) != 0 || intrin == 0x21b || intrin == 0x220) {
            result.Clear();
        } else {
            unsigned bits;
            if ((Intrin_attrs[intrin].flags & 0x20) == 0) {
                bits = Intrin_attrs[intrin].type.bits;
            } else {
                int k = 0;
                while (Diff_arg_intrinsics[k].number && Diff_arg_intrinsics[k].number != intrin)
                    k++;
                if (Diff_arg_intrinsics[k].number != intrin)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x18ef);
                bits = Diff_arg_intrinsics[k].ret.bits;
            }
            result.bits = bits;
        }
    }
    return result;
}
