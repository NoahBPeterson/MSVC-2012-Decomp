// Returns the source PAS index for a call or intrinsic tuple.
class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;    // 0x0c
    char pad_0d[0x3b];
    unsigned short op;     // 0x48
};

extern __declspec(thread) int tls_dcf4;
extern int FWvmSafe;

unsigned int __fastcall MscGetSrcPasIndex(Tuple *t);

// @ 0x101ac950 open 54% other: whole body; original reads tls_dcf4 via add eax, 8 TLS struct offset and keeps two separate comparisons for 0xb6a..0xb73 instead of unsigned range fold
unsigned int __fastcall CgiGetSrcPasIndex(Tuple *t)
{
    if (!tls_dcf4 || FWvmSafe)
        return 0;
    if (t->kind == 0x12) {
        int op = (int)t->op;
        if (op >= 0xb6a) {
            if (op <= 0xb73)
                return 1;
        }
    }
    return MscGetSrcPasIndex(t);
}
