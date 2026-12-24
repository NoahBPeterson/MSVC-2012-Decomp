// Decide whether prefetches are worth inserting for the pointers of a loop (lur.obj).
struct tagLOOP {
    char field_0[8];
    tagLOOP *outer;                                // 0x8
    char field_c[0x40];
    unsigned char flags_4c;                        // 0x4c
};

struct ThreadState {
    char pad[0xdd08];
    int field_dd08;                                // 0xdd08
    char pad2[0x105c];
    __int64 field_ed68;                            // 0xed68
    char pad3[0x19cc];
    int field_1073c;                               // 0x1073c
    char pad4[0x1cb4];
    int field_123f4;                               // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

template <class T, class V> class AccessControlled {
    T value;
public:
    operator T() const { return value; }
};
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> NoPrefetch;

void __fastcall LurInsertPrefetchsForPointers(tagLOOP *l, int distance);

// @ 0x10088650 forced 0,1,2,3,4,8,16,17,18,19,20,21,23,24,25,26,27,28,29,5,6,7,22/9,10,11,12,13,14,15; frame align pad
void __fastcall LurInsertPrefetchs(tagLOOP *l, __int64 a, __int64 b, __int64 c)
{
    if (tls_0.field_123f4 != 0 || tls_0.field_dd08 == 0 || NoPrefetch != 0 || (l->flags_4c & 0x10))
        return;

    if (c != 0 && c < 6)
        return;
    if (tls_0.field_1073c == 2 && b < 6)
        return;
    if (tls_0.field_1073c == 2 && a * b < tls_0.field_ed68)
        return;

    tagLOOP *p = l;
    do {
        if (p->flags_4c & 1)
            return;
        p = p->outer;
    } while (p);

    LurInsertPrefetchsForPointers(l, (c > 200) | (b > 200));
}
