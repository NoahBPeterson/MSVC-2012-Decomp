// The names of the functions where a program starts (is_entrypoint_helper).
extern const char *const g_1000165c[5], *const g_10001a28[6];

// @ 0x1000165c data
const char *const g_1000165c[5] = {
    "main", "_main", "wmain", "_wmain", 0,
};

// The same with the one of a DLL.
// @ 0x10001a28 data
const char *const g_10001a28[6] = {
    "main", "_main", "wmain", "_wmain", "DllMain", 0,
};
