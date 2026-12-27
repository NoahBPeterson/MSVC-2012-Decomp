// What is known about the 42 kinds of type, by TupleType::GetIndex(): i, u and f are integers and floating point with their bits, p and up
// pointers, mb blocks of memory with their bytes; then vectors, condition codes, the x87 control word, flags and void.
extern const char *const g_10020b38[42];
extern const int g_10002820[42];

// @ 0x10020b38 data
const char *const g_10020b38[42] = {
    "ill", "i8", "i16", "i24", "i32", "i48", "i64", "u8", "u16", "u24", "u32", "u48", "u64", "f32", "f64", "f80",
    "p32", "up32", "p48", "p64", "mb1", "mb2", "mb4", "mb8", "mb", "gen", "mmx", "xmmx32", "xmmx64", "xmmx",
    "xmmxi32", "xmmxi64", "xmmxi", "xmmxd64", "xmmxd", "ymmx", "ymmxd", "ymmxi", "cc", "cw", "flg", "vd",
};

// Whether a value of the type can live in a register; TyMdCanEnReg is asked first.
// @ 0x10002820 data
const int g_10002820[42] = {
    0, // ill
    1, // i8
    1, // i16
    1, // i24
    1, // i32
    1, // i48
    1, // i64
    1, // u8
    1, // u16
    1, // u24
    1, // u32
    1, // u48
    1, // u64
    1, // f32
    1, // f64
    1, // f80
    1, // p32
    1, // up32
    0, // p48
    1, // p64
    1, // mb1
    1, // mb2
    1, // mb4
    0, // mb8
    0, // mb
    0, // gen
    1, // mmx
    1, // xmmx32
    1, // xmmx64
    1, // xmmx
    1, // xmmxi32
    1, // xmmxi64
    1, // xmmxi
    1, // xmmxd64
    1, // xmmxd
    1, // ymmx
    1, // ymmxd
    1, // ymmxi
    1, // cc
    1, // cw
    1, // flg
    0, // vd
};
