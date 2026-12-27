// The constant types that a header of the original defines for every file: the base type in bits 12 and up, the size in bytes below. No
// code reads these two sets. In getflags.obj the compiler has put two of the variables into gaps between the switch tables.
// (Base type 1 is signed, 2 unsigned, 3 and 4 are pointers, 5 floating point, 6 memory, 12 to 14 vectors.)
extern unsigned g_102f98ac, g_102f9924, g_102fa1f8[39], g_102fa298[41];

// @ 0x102f98ac data
unsigned g_102f98ac = 0xd010;
// @ 0x102f9924 data
unsigned g_102f9924 = 0xf008;

// @ 0x102fa1f8 data
unsigned g_102fa1f8[39] = {
    0x4004, // up32
    0x2004, // u32
    0x1003, // i24
    0x3008, // p64
    0x6001, // mb1
    0x1001, // i8
    0xc004, // xmm, 4
    0x6008, // mb8
    0xe010, // ymm, 16
    0x5004, // f32
    0x6004, // mb4
    0xd020, // xmm of floats, 32
    0x1008, // i64
    0x2002, // u16
    0x1006, // i48
    0x2001, // u8
    0x7000, // base type 7, 0
    0x9000, // base type 9, 0
    0x6002, // mb2
    0x2006, // u48
    0x2003, // u24
    0x8000, // base type 8, 0
    0x6000, // mb0
    0x3004, // p32
    0xb000, // base type 11, 0
    0x2008, // u64
    0xe004, // ymm, 4
    0xc010, // xmm, 16
    0x1004, // i32
    0xe008, // ymm, 8
    0x3006, // p48
    0xd008, // xmm of floats, 8
    0xc020, // xmm, 32
    0xe020, // ymm, 32
    0xc008, // xmm, 8
    0x5008, // f64
    0x1002, // i16
    0xa002, // base type 10, 2
    0x500a, // f80
};

// The whole set, for the file of DoStartupInits.
// @ 0x102fa298 data
unsigned g_102fa298[41] = {
    0xd010, // xmm of floats, 16
    0xf008, // base type 15, 8
    0x4004, // up32
    0x2004, // u32
    0x1003, // i24
    0x3008, // p64
    0x6001, // mb1
    0x1001, // i8
    0xc004, // xmm, 4
    0x6008, // mb8
    0xe010, // ymm, 16
    0x5004, // f32
    0x6004, // mb4
    0xd020, // xmm of floats, 32
    0x1008, // i64
    0x2002, // u16
    0x1006, // i48
    0x2001, // u8
    0x7000, // base type 7, 0
    0x9000, // base type 9, 0
    0x6002, // mb2
    0x2006, // u48
    0x2003, // u24
    0x8000, // base type 8, 0
    0x6000, // mb0
    0x3004, // p32
    0xb000, // base type 11, 0
    0x2008, // u64
    0xe004, // ymm, 4
    0xc010, // xmm, 16
    0x1004, // i32
    0xe008, // ymm, 8
    0x3006, // p48
    0xd008, // xmm of floats, 8
    0xc020, // xmm, 32
    0xe020, // ymm, 32
    0xc008, // xmm, 8
    0x5008, // f64
    0x1002, // i16
    0xa002, // base type 10, 2
    0x500a, // f80
};
