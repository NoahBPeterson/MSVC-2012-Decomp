// Why a loop was not made parallel or not vectorised, by LUR_ANALYSIS_RESULT: the number that /Qpar-report:2 and /Qvec-report:2 print
// (message C5002 and C5012, "due to reason '1200'"), and the words that go with it when the compiler prints more. From 500 on the
// form of the loop, from 1000 on for the parallelizer, 1100 on control flow and conversions, 1200 on the dependence of data, 1300
// on what the loop computes, 1400 on options, 1500 on the check for aliases at run time.
extern const int g_1001d758[107];
extern const wchar_t *const g_1001d908[107];

// @ 0x1001d758 data
const int g_1001d758[107] = {
    0,    // 0: success
    1,    // 1: unknown reason
    500,  // 2: no induction variable found on loop backedge 2
    500,  // 3: no join found in induction variable recurrence
    500,  // 4: cannot determine initial value
    500,  // 5: induction variable increment does not post-dominate all uses
    500,  // 6: not bottom tested canonical form
    500,  // 7: cannot determine condition code
    500,  // 8: unexpected unconditional ztrip branch
    500,  // 9: multiple exits
    500,  // 10: dead stride
    500,  // 11: expected conditional branch
    500,  // 12: one loop per induction variable
    500,  // 13: compare src1 is not good int
    500,  // 14: compare src2 is not good int
    500,  // 15: compare tup is not good
    500,  // 16: loop has no head
    500,  // 17: ztrip branch does not have IV source operand
    500,  // 18: loop has no sink pad
    500,  // 19: cannot determine stride instruction
    500,  // 20: no recurrence found in induction variable cycle
    500,  // 21: cannot determine stride value
    500,  // 22: cannot determine upper bound
    500,  // 23: induction variable join is not at the top of the loop body
    500,  // 24: unacceptable increasing loop
    500,  // 25: unacceptable decreasing loop
    500,  // 26: forcing ztrip on irregular loop
    500,  // 27: induction variable has equiv class
    501,  // 28: no induction variable found on loop backedge 1
    501,  // 29: non region const due to interf
    501,  // 30: non region const
    502,  // 31: complex instruction in induction variable recurrence
    502,  // 32: complex assignment in induction variable recurrence
    502,  // 33: complex control flow in induction variable recurrence
    502,  // 34: multiple strides in induction variable recurrence
    502,  // 35: complex stride in induction variable recurrence
    502,  // 36: unrecognized convert in induction variable recurrence
    503,  // 37: inadmissible instruction
    503,  // 38: no-execute catch in loop
    504,  // 39: c++ object creation in loop
    1000, // 40: untracked memory referece
    1000, // 41: in bad DD nest
    1000, // 42: DD edge found
    1000, // 43: cleanup loop
    1000, // 44: function call
    1001, // 45: store to scalar
    1002, // 46: inner loop already parallelized
    1003, // 47: side-effecting intrinsic
    1004, // 48: sink pad
    1005, // 49: #pragma loop(no_parallel)
    1006, // 50: function has OpenMP
    1007, // 51: signed 32-bit induction variable required
    1007, // 52: signed 32-bit bounds required
    1008, // 53: not enough work
    1009, // 54: do-while loop
    1100, // 55: contains a branch
    1100, // 56: non-vectorizable control flow
    1101, // 57: non-vectorizable convert
    1102, // 58: non-vectorizable instruction
    1102, // 59: non-vectorizable intrinsic
    1103, // 60: non-vectorizable shift
    1103, // 61: non-vectorizable shift amount
    1104, // 62: needs scalar expansion
    1105, // 63: complex reduction
    1105, // 64: non-vectorizable reduction memory opcode
    1106, // 65: outer loop
    1200, // 66: contains a call
    1200, // 67: data dependece back edge
    1200, // 68: data dependence information not available for this loop
    1200, // 69: untracked memory reference
    1201, // 70: variant symbol base
    1202, // 71: only handle 32 or 64 bit non-contiguous memory accesses
    1203, // 72: non-vectorizable or constant memory access
    1300, // 73: no computation in loop
    1300, // 74: empty loop
    1300, // 75: memset detected
    1301, // 76: stride not 1
    1302, // 77: no zero trip test
    1303, // 78: low trip count
    1304, // 79: different sizes in loops
    1305, // 80: vector type in loop
    1305, // 81: non-vectorizable loop type
    1305, // 82: multibyte type in loop
    1305, // 83: vector ARM type in loop
    1305, // 84: spurious assignment in loop
    1305, // 85: spurious assignment in loop 2
    1400, // 86: #pragma loop(no_vector)
    1401, // 87: /kernel specified
    1401, // 88: /d2Qvec- specified
    1401, // 89: /d2Qvec-sse2only specified
    1402, // 90: /arch:IA32 specified
    1403, // 91: /favor:ATOM doesn't vectorize doubles
    1404, // 92: compiling for size
    1500, // 93: RTC: multi dimensional array
    1501, // 94: RTC: aggregate
    1502, // 95: RTC: variant symbolic offset
    1503, // 96: RTC: multiple symbolic offsets 1
    1503, // 97: RTC: multiple symbolic offsets 2
    1503, // 98: RTC: multiple symbolic offsets 3
    1503, // 99: RTC: multiple symbolic offsets 4
    1503, // 100: RTC: multiple symbolic offsets 5
    1504, // 101: RTC: too many runtime checks
    1505, // 102: RTC: non linear coefficient 1
    1505, // 103: RTC: non linear coefficient 2
    1505, // 104: RTC: count-down coefficient 1
    1505, // 105: RTC: count-down coefficient 2
    1505, // 106: RTC: too many induction variables
};

// @ 0x1001d908 data
const wchar_t *const g_1001d908[107] = {
    L"success",
    L"unknown reason",
    L"no induction variable found on loop backedge 2",
    L"no join found in induction variable recurrence",
    L"cannot determine initial value",
    L"induction variable increment does not post-dominate all uses",
    L"not bottom tested canonical form",
    L"cannot determine condition code",
    L"unexpected unconditional ztrip branch",
    L"multiple exits",
    L"dead stride",
    L"expected conditional branch",
    L"one loop per induction variable",
    L"compare src1 is not good int",
    L"compare src2 is not good int",
    L"compare tup is not good",
    L"loop has no head",
    L"ztrip branch does not have IV source operand",
    L"loop has no sink pad",
    L"cannot determine stride instruction",
    L"no recurrence found in induction variable cycle",
    L"cannot determine stride value",
    L"cannot determine upper bound",
    L"induction variable join is not at the top of the loop body",
    L"unacceptable increasing loop",
    L"unacceptable decreasing loop",
    L"forcing ztrip on irregular loop",
    L"induction variable has equiv class",
    L"no induction variable found on loop backedge 1",
    L"non region const due to interf",
    L"non region const",
    L"complex instruction in induction variable recurrence",
    L"complex assignment in induction variable recurrence",
    L"complex control flow in induction variable recurrence",
    L"multiple strides in induction variable recurrence",
    L"complex stride in induction variable recurrence",
    L"unrecognized convert in induction variable recurrence",
    L"inadmissible instruction",
    L"no-execute catch in loop",
    L"c++ object creation in loop",
    L"untracked memory referece",
    L"in bad DD nest",
    L"DD edge found",
    L"cleanup loop",
    L"function call",
    L"store to scalar",
    L"inner loop already parallelized",
    L"side-effecting intrinsic",
    L"sink pad",
    L"#pragma loop(no_parallel)",
    L"function has OpenMP",
    L"signed 32-bit induction variable required",
    L"signed 32-bit bounds required",
    L"not enough work",
    L"do-while loop",
    L"contains a branch",
    L"non-vectorizable control flow",
    L"non-vectorizable convert",
    L"non-vectorizable instruction",
    L"non-vectorizable intrinsic",
    L"non-vectorizable shift",
    L"non-vectorizable shift amount",
    L"needs scalar expansion",
    L"complex reduction",
    L"non-vectorizable reduction memory opcode",
    L"outer loop",
    L"contains a call",
    L"data dependece back edge",
    L"data dependence information not available for this loop",
    L"untracked memory reference",
    L"variant symbol base",
    L"only handle 32 or 64 bit non-contiguous memory accesses",
    L"non-vectorizable or constant memory access",
    L"no computation in loop",
    L"empty loop",
    L"memset detected",
    L"stride not 1",
    L"no zero trip test",
    L"low trip count",
    L"different sizes in loops",
    L"vector type in loop",
    L"non-vectorizable loop type",
    L"multibyte type in loop",
    L"vector ARM type in loop",
    L"spurious assignment in loop",
    L"spurious assignment in loop 2",
    L"#pragma loop(no_vector)",
    L"/kernel specified",
    L"/d2Qvec- specified",
    L"/d2Qvec-sse2only specified",
    L"/arch:IA32 specified",
    L"/favor:ATOM doesn't vectorize doubles",
    L"compiling for size",
    L"RTC: multi dimensional array",
    L"RTC: aggregate",
    L"RTC: variant symbolic offset",
    L"RTC: multiple symbolic offsets 1",
    L"RTC: multiple symbolic offsets 2",
    L"RTC: multiple symbolic offsets 3",
    L"RTC: multiple symbolic offsets 4",
    L"RTC: multiple symbolic offsets 5",
    L"RTC: too many runtime checks",
    L"RTC: non linear coefficient 1",
    L"RTC: non linear coefficient 2",
    L"RTC: count-down coefficient 1",
    L"RTC: count-down coefficient 2",
    L"RTC: too many induction variables",
};
