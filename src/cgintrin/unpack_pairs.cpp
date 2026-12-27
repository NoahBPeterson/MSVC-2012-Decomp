// _mm_set_*: in which order the values are joined two by two with unpack instructions, until one register holds them all
// (CgiMMCombineArgsUsingUnpack). The last pair is joined by the instruction itself.
extern const signed char g_1001b2d0[2], g_1001b2d4[6], g_1003ee3c[14], g_1003ee4c[6], g_1003ee54[14], g_1003ee64[30];

// 2 values
// @ 0x1001b2d0 data
const signed char g_1001b2d0[2] = { 1, 0 };
// 4
// @ 0x1001b2d4 data
const signed char g_1001b2d4[6] = { 3, 1,  2, 0,  3, 2 };
// 8 in a YMM register
// @ 0x1003ee3c data
const signed char g_1003ee3c[14] = { 2, 0,  3, 1,  3, 2,  6, 4,  7, 5,  7, 6,  7, 3 };
// 4 in a YMM register
// @ 0x1003ee4c data
const signed char g_1003ee4c[6] = { 1, 0,  3, 2,  3, 1 };
// 8
// @ 0x1003ee54 data
const signed char g_1003ee54[14] = { 7, 3,  5, 1,  7, 5,  6, 2,  4, 0,  6, 4,  7, 6 };
// 16
// @ 0x1003ee64 data
const signed char g_1003ee64[30] = {
    15, 7,  11, 3,  15, 11,  13, 5,  9, 1,  13, 9,  15, 13,
    14, 6,  10, 2,  14, 10,  12, 4,  8, 0,  12, 8,  14, 12,  15, 14,
};
