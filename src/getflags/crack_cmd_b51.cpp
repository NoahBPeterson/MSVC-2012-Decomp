// build: ltcg /Ob1
// getflags.obj: matches one word of the command line against the table of switches. tailmatch is here, below its caller,
// so that the link knows which registers it leaves alone.
typedef unsigned short WChar;

struct cmdtab {
    WChar *name;              // +0
    int field_4;              // +4
    unsigned char code;       // +8
    unsigned char flags;      // +9
    char field_a[2];
};

extern cmdtab g_102f9928[];
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103f9894;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103f9898;

unsigned short *__cdecl nextword();
void __fastcall substr(const cmdtab *, const WChar *, int);

// Its marker is in strings.cpp.
__declspec(noinline) int __fastcall tailmatch(const WChar *a, const WChar *b, int)
{
    int result = 0;
    const WChar *pb = b;
    const WChar *next = a + 1;
    if (!*next)
        return 1;
    const WChar *pa;
    do {
        pa = next;
        next = pa + 1;
    } while (*next);
    while (pb[1])
        ++pb;
    while (*pb == *pa) {
        --pb;
        --pa;
    }
    if (pa == a && pb >= b)
        result = 1;
    return result;
}

// The profile in the marker is a guess: most words of the table are refused at a letter, and the switch tests 0, -, #, * in
// that order. The spilled value is the letter *p of the last case: its stack slot stays, unused. Nobody reads the last
// argument of substr and tailmatch.
// @ 0x100f9730 forced 0,1,2,3,4,5,6,7,8,9,15,16,17,12,10,11,19,21,18,13,14,20/22,23,24; conv ?substr@@YIXPBUcmdtab@@PBGH@Z dead=2; speed off; counts entry=1000 L3=1/99 L5=1/99 v@1=0:900,2:300,4:0,6:400,7:9000 fill; spill t238; order 9 3 < 2
int __fastcall crack_cmd(const cmdtab *cmd, WChar *arg, WChar *(__cdecl *get)(void), int flag)
{
    cmdtab *entry = g_102f9928;
    if (arg) {
        g_103f9894.value = (unsigned short *)(arg);
        for (; entry->flags; ++entry) {
            WChar *p = arg;
            WChar *q = entry->name;
            for (;;) {
                WChar c = *q;
                switch (c) {
                case 0:
                    if (*p)
                        break;
                    if (entry->flags & 0x20) {
                        WChar *word = nextword();
                        g_103f9898.value = (unsigned short *)(word);
                        substr(entry, word, flag);
                    } else if (entry->flags == 8) {
                        substr(entry, arg, flag);
                    } else {
                        substr(entry, 0, flag);
                    }
                    return entry->code;
                case '-':
                    if ('-' != *p)
                        break;
                    ++p;
                    ++q;
                    continue;
                case '#':
                    if (!*p) {
                        WChar *word = nextword();
                        g_103f9898.value = (unsigned short *)(word);
                        substr(entry, word, flag);
                    } else {
                        substr(entry, p, flag);
                    }
                    return entry->code;
                case '*':
                    if (!*p || !tailmatch(q, p, flag))
                        break;
                    substr(entry, p, flag);
                    return entry->code;
                default:
                    if (*q++ == *p++)
                        continue;
                    break;
                }
                break;
            }
        }
    }
    return 0;
}
