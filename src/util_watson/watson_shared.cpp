// The path of the error reporting program, and the memory shared with it.
extern "C" {
__declspec(dllimport) long __stdcall RegOpenKeyExW(unsigned, const unsigned short *, unsigned, unsigned, unsigned *);
__declspec(dllimport) long __stdcall RegQueryValueExW(unsigned, const unsigned short *, unsigned, unsigned *, unsigned char *, unsigned *);
__declspec(dllimport) long __stdcall RegCloseKey(unsigned);
__declspec(dllimport) unsigned __stdcall ExpandEnvironmentStringsW(const unsigned short *, unsigned short *, unsigned);
__declspec(dllimport) void *__stdcall CreateFileMappingW(void *, void *, unsigned, unsigned, unsigned, const unsigned short *);
__declspec(dllimport) void *__stdcall MapViewOfFile(void *, unsigned, unsigned, unsigned, unsigned);
__declspec(dllimport) int __stdcall CloseHandle(void *);
}

const unsigned HKEY_LOCAL_MACHINE = 0x80000002, KEY_READ = 0x20019, REG_SZ = 1, REG_EXPAND_SZ = 2;
const unsigned MAX_PATH = 0x104;

extern unsigned short g_1003d450[];             // the registry key of the program
extern unsigned short g_1003d4c0[];             // the value with its path
extern unsigned short g_103fbab8[MAX_PATH];     // the path
struct SecurityAttributes { unsigned length; void *descriptor; int inherit; };
extern SecurityAttributes g_103fba50;
extern void *g_103fba3c;                        // the file mapping
extern void *g_103fba40;                        // its view

// @ 0x10224020 exact
bool sub_10224020()
{
    // The zero stands first: with "path != 0" the compiler knows the answer and drops the test.
    unsigned short *path = g_103fbab8;
    unsigned key;
    if (0 != path && RegOpenKeyExW(HKEY_LOCAL_MACHINE, g_1003d450, 0, KEY_READ, &key) == 0) {
        unsigned type;
        unsigned size = MAX_PATH * sizeof(unsigned short);
        long error = RegQueryValueExW(key, g_1003d4c0, 0, &type, (unsigned char *)path, &size);
        RegCloseKey(key);
        path[MAX_PATH - 1] = 0;
        if (error == 0) {
            if (type == REG_EXPAND_SZ) {
                unsigned length = ExpandEnvironmentStringsW(path, path, MAX_PATH);
                if (length > MAX_PATH || length == 0)
                    return false;
                return true;
            }
            if (type == REG_SZ)
                return true;
        }
    }
    return false;
}
// @ 0x102240c0 exact
bool sub_102240c0()
{
    g_103fba3c = CreateFileMappingW((void *)-1, &g_103fba50, 4, 0, 0x9c9c, 0);
    if (g_103fba3c == 0)
        return false;
    g_103fba40 = MapViewOfFile(g_103fba3c, 6, 0, 0, 0);
    if (g_103fba40 == 0) {
        CloseHandle(g_103fba3c);
        g_103fba3c = 0;
        return false;
    }
    return true;
}
