// The numbers that divide by 3 to 12 with a multiplication and a shift (Hacker's Delight, chapter 10), worked out beforehand: signed
// and unsigned, for 64 and 32 bits.
struct umag64 {
    unsigned __int64 multiplier;
    int add;
    int shift;
};
struct smag64 {
    unsigned __int64 multiplier;
    int shift;
};
struct umag {
    unsigned multiplier;
    int add;
    int shift;
};
struct smag {
    int multiplier;
    int shift;
};

extern const umag64 g_100016b0[10];
extern const smag64 g_10001750[10];
extern const umag g_100017f0[10];
extern const smag g_10001868[10];

// @ 0x100016b0 data
const umag64 g_100016b0[10] = {
    { 0xaaaaaaaaaaaaaaab, 0, 1 }, // 3
    { 0x0, 0, 0 }, // 4: a shift does it
    { 0xcccccccccccccccd, 0, 2 }, // 5
    { 0xaaaaaaaaaaaaaaab, 0, 2 }, // 6
    { 0x2492492492492493, 1, 3 }, // 7
    { 0x0, 0, 0 }, // 8: a shift does it
    { 0xe38e38e38e38e38f, 0, 3 }, // 9
    { 0xcccccccccccccccd, 0, 3 }, // 10
    { 0x2e8ba2e8ba2e8ba3, 0, 1 }, // 11
    { 0xaaaaaaaaaaaaaaab, 0, 3 }, // 12
};

// @ 0x10001750 data
const smag64 g_10001750[10] = {
    { 0x5555555555555556, 0 }, // 3
    { 0x0, 0 }, // 4: a shift does it
    { 0x6666666666666667, 1 }, // 5
    { 0x2aaaaaaaaaaaaaab, 0 }, // 6
    { 0x4924924924924925, 1 }, // 7
    { 0x0, 0 }, // 8: a shift does it
    { 0x1c71c71c71c71c72, 0 }, // 9
    { 0x6666666666666667, 2 }, // 10
    { 0x2e8ba2e8ba2e8ba3, 1 }, // 11
    { 0x2aaaaaaaaaaaaaab, 1 }, // 12
};

// @ 0x100017f0 data
const umag g_100017f0[10] = {
    { 0xaaaaaaab, 0, 1 }, // 3
    { 0x0, 0, 0 }, // 4: a shift does it
    { 0xcccccccd, 0, 2 }, // 5
    { 0xaaaaaaab, 0, 2 }, // 6
    { 0x24924925, 1, 3 }, // 7
    { 0x0, 0, 0 }, // 8: a shift does it
    { 0x38e38e39, 0, 1 }, // 9
    { 0xcccccccd, 0, 3 }, // 10
    { 0xba2e8ba3, 0, 3 }, // 11
    { 0xaaaaaaab, 0, 3 }, // 12
};

// @ 0x10001868 data
const smag g_10001868[10] = {
    { 0x55555556, 0 }, // 3
    { 0x0, 0 }, // 4: a shift does it
    { 0x66666667, 1 }, // 5
    { 0x2aaaaaab, 0 }, // 6
    { 0x92492493, 2 }, // 7
    { 0x0, 0 }, // 8: a shift does it
    { 0x38e38e39, 1 }, // 9
    { 0x66666667, 2 }, // 10
    { 0x2e8ba2e9, 1 }, // 11
    { 0x2aaaaaab, 1 }, // 12
};
