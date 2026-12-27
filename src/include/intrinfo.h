#pragma once
// What the compiler knows about each of its 3,086 intrinsic functions, by number (intrinfo.obj; src/intrinfo has the tables).
struct tagINTR_INFO {
    unsigned __int64 flags;             // the low 4 bits are the kind; 0x20: its arguments are listed in Diff_arg_intrinsics
    unsigned long type;                 // of the result and the arguments; 0: none
    const char *name;                   // of the function in the C library, if there is one
    char field_10;
};
extern const tagINTR_INFO Intrin_attrs[3086];

// The types of an intrinsic function whose arguments differ from its result.
struct tagINTR_ARGS {
    unsigned short number;              // of the intrinsic function; 0 ends the table
    unsigned long types[9];             // no entry gives the last three: the compiler clears them together
};
extern const tagINTR_ARGS Diff_arg_intrinsics[450];
