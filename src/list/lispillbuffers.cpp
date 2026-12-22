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
extern unsigned g_103e7f58;
extern _iobuf *g_103e7f5c;
extern unsigned short g_10028340[];
extern unsigned short g_10028358[];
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
    if (g_103e7f58 > 10000000) {
        AutoWriteLock guard(ListingBufferSpillLock, 0, 0);
        if (g_103e7f58 > 10000000) {
            if (!g_103e7f5c) {
                unsigned short *name = _wtempnam(0, g_10028340);
                if (name && !_wfopen_s(&g_103e7f5c, name, g_10028358) && g_103e7f5c)
                    free(name);
                else {
                    if (!name)
                        name = pwcsdup(g_10028340, 8);
                    io_fatal(0x53, __NMSG_TEXT(0xd2), name);
                }
            }
            {
                AutoReadLock symbols(global_symtab_lock, 0, 0);
                walk_syms_with_context(0, (void *)LiSpillBuffer, sub_1005efc0);
            }
            g_103e7f58 = 0;
        }
    }
}
