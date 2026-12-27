// When a switch becomes a table of addresses, for speed and for size (Switch_Parameters[optimize for size]).
extern const unsigned Switch_Parameters[2][4];

// @ 0x10016360 data
const unsigned Switch_Parameters[2][4] = {
    { 6, 4, 3, 0xff },          // [0]: the fewest cases; [2]: the widest gap between two
    { 10, 4, 3, 0 },
};
