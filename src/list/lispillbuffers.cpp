// build: /Zc:wchar_t-
// Writes the finished listing buffers to a temporary file once they hold more than ten million bytes.
class rwlock {
public:
    void Release();
};
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int) throw();
    ~AutoWriteLock() throw() { if (held) lock->Release(); }
};
class AutoReadLock {
    rwlock *lock;
    bool held;
public:
    AutoReadLock(rwlock *, char *, int) throw();
    ~AutoReadLock() throw() { if (held) lock->Release(); }
};
struct _iobuf;
struct tagSYMBOL;
extern rwlock *ListingBufferSpillLock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    T value;
};
extern LockedAccess<_iobuf *, ListingBufferSpillLock> ListingBufferSpillFile;
class LISTER_BUFFER {
public:
    static LockedAccess<unsigned, ListingBufferSpillLock> TotalListingBufferByteCount;      // of all buffers in memory
};
extern "C" __declspec(dllimport) unsigned short *__cdecl _wtempnam(const unsigned short *, const unsigned short *) throw();
extern "C" __declspec(dllimport) int __cdecl _wfopen_s(_iobuf **, const unsigned short *, const unsigned short *) throw();
extern "C" __declspec(dllimport) void __cdecl free(void *) throw();
unsigned short *pwcsdup(const unsigned short *, int) throw();
unsigned short *__NMSG_TEXT(unsigned) throw();
__declspec(noreturn) void io_fatal(int, unsigned short *, unsigned short *) throw();
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *)) throw();
void sub_1005efc0(void *, tagSYMBOL *);
void LiSpillBuffer(tagSYMBOL *);
// @ 0x10064550 forced 0,14/1,2,3,4,5,6,9,10,11,12,13,7,8; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ??0AutoReadLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; frame align pad
void LiSpillBuffers()
{
    if (LISTER_BUFFER::TotalListingBufferByteCount.value > 10000000) {
        AutoWriteLock guard(ListingBufferSpillLock, 0, 0);
        if (LISTER_BUFFER::TotalListingBufferByteCount.value > 10000000) {
            if (!ListingBufferSpillFile.value) {
                unsigned short *name = _wtempnam(0, L"AsmTempFile");
                if (name && !_wfopen_s(&ListingBufferSpillFile.value, name, L"w+bTD") && ListingBufferSpillFile.value)
                    free(name);
                else {
                    if (!name)
                        name = pwcsdup(L"AsmTempFile", 8);
                    io_fatal(0x53, __NMSG_TEXT(0xd2), name);
                }
            }
            {
                AutoReadLock symbols(global_symtab_lock, 0, 0);
                walk_syms_with_context(0, (void *)LiSpillBuffer, sub_1005efc0);
            }
            LISTER_BUFFER::TotalListingBufferByteCount.value = 0;
        }
    }
}
