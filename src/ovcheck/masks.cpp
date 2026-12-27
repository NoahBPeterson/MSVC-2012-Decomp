// Masks by the size of an integer in bytes (from 1 on), for the checks of constants for overflow.
extern const unsigned __int64 g_100018e0[8], g_10001928[8];

// The sign bit.
// @ 0x100018e0 data
const unsigned __int64 g_100018e0[8] = {
    0x80, 0x8000, 0x800000, 0x80000000, 0x8000000000, 0x800000000000,
    0x80000000000000, 0x8000000000000000
};

// All bits.
// @ 0x10001928 data
const unsigned __int64 g_10001928[8] = {
    0xff, 0xffff, 0xffffff, 0xffffffff, 0xffffffffff, 0xffffffffffff, 0xffffffffffffff, 0xffffffffffffffff
};
