// build: /Zc:wchar_t-
// The COFF writer's fatal error exit.
class rwlock;
extern rwlock *global_symtab_lock;

// Only the values 0 and 14 of COFF_ERROR appear in coff_fatal; the others are not named in the public tables.
enum COFF_ERROR {
    ce_none = 0,
    ce_14 = 14,
};

class ValidateNoWorkerWrite;

unsigned short *__fastcall __NMSG_TEXT(unsigned);
__declspec(noreturn) void __fastcall io_fatal(int, unsigned short *, unsigned short *);
void __fastcall assert(const unsigned short *, int);

// Wrappers whose first member is the guarded value.
template <class T, class V>
class AccessControlled {
public:
    T value;
};

template <class T, rwlock *&Lock>
class LockedAccess {
public:
    T value;
};

extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Obj_name;
extern LockedAccess<unsigned short *, global_symtab_lock> CoffTmpFile;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

// Two asserts, on 0 and on any value but 14, each at its own line; then the compiler is ended with io_fatal
// for CoffTmpFile when Ltcg is set, and otherwise for Obj_name.
// @ 0x101b6350 forced 0,1,2,4,5,6,7,8,3
void __fastcall coff_fatal(COFF_ERROR e, unsigned short * const, int)
{
    if (e != ce_none) {
        if (e != ce_14)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coff.c", 0x7f8);
    } else
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coff.c", 0x7f5);
    if (Ltcg.value != 0)
        io_fatal(0x55, __NMSG_TEXT(0xd2), CoffTmpFile.value);
    else
        io_fatal(0x55, __NMSG_TEXT(0xd2), Obj_name.value);
}
