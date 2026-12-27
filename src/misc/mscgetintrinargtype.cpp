// build: /Zc:wchar_t-
// The types of an intrinsic's arguments, eight of them.
class TupleType { public: unsigned bits; };
struct tagINTR_INFO {
    __int64 flags;
    TupleType type;
    int field_c;
    int field_10;
    int field_14;
};
struct tagINTR_ARGS {
    short number;
    int field_4;
    TupleType args[8];
};
extern const tagINTR_INFO Intrin_attrs[];
extern const tagINTR_ARGS Diff_arg_intrinsics[];
char *getmem(unsigned pool, unsigned size);
__declspec(noreturn) void assert(const unsigned short *file, int line);
// @ 0x1018e210 forced 0,1,2,11,3,4,5,6,7,9,10/8
TupleType *MscGetIntrinArgType(int number)
{
    TupleType *types = (TupleType *)getmem(8, 8 * sizeof(TupleType));
    if (!(Intrin_attrs[number].flags & 0x20)) {
        for (int i = 0; i < 8; i++)
            types[i] = Intrin_attrs[number].type;
    } else {
        int k = 0;
        while (Diff_arg_intrinsics[k].number && Diff_arg_intrinsics[k].number != number)
            k++;
        if (Diff_arg_intrinsics[k].number != number)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x18c6);
        for (int i = 0; i < 8; i++)
            types[i] = Diff_arg_intrinsics[k].args[i];
    }
    return types;
}
