// Ltcg status reporting, mbyte tracing, and comdat queries.

struct tagSCOPE;
struct tagSYMBOL {
    char pad_0[0xc];
    tagSCOPE *field_c;        // 0x0c
    char pad_10[0x10];        // 0x10..0x1f
    union {
        unsigned char field_20;   // 0x20, byte flags
        unsigned field_20dword;   // the same dword, bit 0x20000000
    };
};
struct tagSCOPE {
    char pad[0x4b];
    unsigned char field_4b;   // 0x4b
    char pad2[0x16];          // 0x4c..0x61
    unsigned char field_62;   // 0x62
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f74;        // next free byte in the mbyte buffer
extern AccessControlled<char *, ValidateNoWorkerWrite> g_103e7f88;      // mbyte buffer
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f8c;        // mbyte tracing enabled
extern AccessControlled<unsigned __int64, ValidateNoWorkerWrite> g_103e7f78;  // status values for the COM notification
extern AccessControlled<unsigned __int64, ValidateNoWorkerWrite> g_103e7f80;
void __fastcall UtcCOMUpdateStatus(unsigned long a, unsigned long b);

// Takes the next free position of the mbyte buffer.
static inline int NextMbytePos()
{
    return g_103e7f74.value++;
}

// Writes a byte string into the mbyte buffer, or just skips over it when tracing is off.
// @ 0x101007e0 exact
void __fastcall LtcgWriteMbyte(const char *bytes, int count)
{
    if (g_103e7f8c.value) {
        while (count--)
            g_103e7f88.value[NextMbytePos()] = *bytes++;
    } else {
        g_103e7f74.value += count;
    }
}

// Reports the current link status through the COM notifier.
// @ 0x10194a90 forced frame align pad
void __fastcall LtcgUpdateStatus(void)
{
    // The upper halves are read as well, and not used.
    unsigned total = (volatile unsigned &)g_103e7f78.value;
    volatile unsigned last = ((unsigned *)&g_103e7f78.value)[1];
    unsigned current = g_103e7f80.value;
    (void)((volatile unsigned *)&g_103e7f80.value)[1];
    UtcCOMUpdateStatus(current, total);
}

// Whether a symbol is a comdat, and which kind of it.
// @ 0x101997d0 forced 0,1,2,3,6,5,4; reg t152 ecx; headmerge L6#1 off
// register sym dies in); with it the two loads of the store block stand in the other order and the epilogue is
// shared instead of repeated
void __fastcall LtcgGetSymComdat(tagSYMBOL *sym, int *out, unsigned char *outByte)
{
    if (sym->field_20 & 0x20) {
        *out = 1;
        if (sym->field_20dword & 0x20000000) {
            *outByte = 2;
        } else if (sym->field_c->field_4b == 7) {
            *outByte = sym->field_c->field_62;
        } else {
            *outByte = 2;
        }
    } else {
        *out = 0;
    }
}
