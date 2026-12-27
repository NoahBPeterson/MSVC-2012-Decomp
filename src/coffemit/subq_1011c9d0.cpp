// @ 0x1011c9d0 forced 0,1,2,4,11,17,18,20,22,23,24,25,27,28,29,30,5,6,8,9,10,12,14,16,13,3,7,15/21,19,26; speed on; reg _n$1 ebx; reg t393 ecx; reg t388 ecx; reg t389 ecx; reg t390 ecx; reg t396 ecx; prio _file$1 last; reg _file$1#1 eax; reg _file$1#2 edx
// build: /Zc:wchar_t-
// SectionPutNbytes: appends bytes to the current section's Ifile and keeps its checksum up to date.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DATABUF {
    DATABUF *next;          // 0x00
    unsigned pos;           // 0x04
    unsigned cap;           // 0x08
    char *buf;              // 0x0c
    unsigned field_10;      // 0x10
    unsigned char flags;    // 0x14
};
struct IfileState {
    char field_0[0x4d];
    unsigned char flags;    // 0x4d
};
struct tagIFILE {
    DATABUF *first;         // 0x00
    unsigned long size;     // 0x04
    char field_8[8];
    IfileState *state;      // 0x10
};
struct tagCOFF_VIRTSECT {
    char field_0[0x1c];
    unsigned long field_1c;  // 0x1c
};

extern __declspec(thread) tagIFILE *tls_58ec;
extern __declspec(thread) volatile int tls_58f0;
extern __declspec(thread) tagCOFF_VIRTSECT *tls_58e4;

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;
DATABUF *IfileAllocFixedBuf(unsigned long, int);
void *p2malloc(unsigned);
void __fastcall IFileUpdateCurUsed(tagIFILE *, unsigned);
void IfilePutNbytes(const char *, unsigned, int);
extern "C" __declspec(dllimport) unsigned __cdecl SigForPbCb(const unsigned char *, unsigned, unsigned);
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

static __forceinline void SmallCopy(char *dest, const char *src, unsigned bytes)
{
    if (bytes > 8)
        memcpy(dest, src, bytes);
    else
        while (bytes--)
            *dest++ = *src++;
}

static __forceinline void BufPutNbytes(DATABUF *buf, const char *p, unsigned n)
{
    if (n == 0)
        return;
    unsigned pos = buf->pos;
    unsigned room = buf->cap - pos;
    buf->flags &= ~0x20;
    if (n > room)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xc68);
    SmallCopy(buf->buf + pos, p, n);
    buf->pos += n;
}

static __forceinline void UpdateCheckSum(DATABUF *buf, unsigned n)
{
    if (tls_58f0) {
        const char *data = buf->buf + buf->pos - n;
        if (tls_58f0 != 1)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x79e);
        if (tls_58e4)
            tls_58e4->field_1c = SigForPbCb((const unsigned char *)data, n, tls_58e4->field_1c);
    }
}

void __fastcall SectionPutNbytes(const char *p, unsigned n)
{
    if (n == 0)
        return;
    tagIFILE *file = tls_58ec;
    if (file->state && (file->state->flags & 2)) {
        file->size += n;
        return;
    }
    DATABUF *buf = file->first;
    if (!buf) {
        unsigned size;
        if (n < 0x28) {
            size = 0x28;
            _ReadWriteBarrier();    // keeps the store in this branch: without it c2 stores 0x28 before the test
        } else
            size = n;
        buf = (DATABUF *)g_103e6fb4.value(sizeof(DATABUF));
        if (size) {
            buf->buf = (char *)p2malloc(size);
            buf->cap = size;
        }
        buf->flags &= ~1;
        file->first = buf;
        buf->next = buf;
    }
    unsigned avail = buf->cap - buf->pos;
    if (avail < n) {
        IfilePutNbytes(p, avail, 0);
        n -= avail;
        p += avail;
        unsigned cap = buf->cap * 2;
        if (cap >= 0x1f4)
            cap = 0x1f4;
        if (cap <= n)
            cap = n;
        buf = IfileAllocFixedBuf(cap, 0);
        buf->next = file->first->next;
        file->first->next = buf;
        file->first = buf;
    }
    BufPutNbytes(buf, p, n);
    UpdateCheckSum(buf, n);
    IFileUpdateCurUsed(file, n);
}
