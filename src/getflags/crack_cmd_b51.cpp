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
extern WChar *g_103f9894;
extern WChar *g_103f9898;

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

// Two switches, not one: the original tests 0 and - before # and *.
// @ 0x100f9730 open 92% regalloc: the instructions agree but for c, which gets a stack slot and a second movzx here and ebx in the original (one int for both switches removes that, and the ebp frame with it), and arg and entry in edi and esi. Tried: conv substr dead=2 (nobody reads its third argument; q then is in ecx), frame align pad, a caller that passes nextword; block order left to the profile. Also tried: one switch over `WChar c = *q` with conv substr dead=2 puts c in ebx, arg in edi and entry in esi, and leaves only the ebp frame with its unused slot, a register for the nextword result and one mov ecx, esi; frame align pad adds nothing there, and inline helpers that return the letter, the flag or the tailmatch result do not bring the frame
int __fastcall crack_cmd(const cmdtab *cmd, WChar *arg, WChar *(__cdecl *get)(void), int)
{
    cmdtab *entry = g_102f9928;
    if (arg) {
        g_103f9894 = arg;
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
                        p = nextword();
                        g_103f9898 = p;
                    } else if (entry->flags == 8) {
                        substr(entry, arg, (int)q);
                        return entry->code;
                    } else {
                        substr(entry, 0, (int)q);
                        return entry->code;
                    }
                    substr(entry, p, (int)q);
                    return entry->code;
                case '-':
                    if ('-' != *p)
                        break;
                    ++p;
                    ++q;
                    continue;
                default:
                    switch (c) {
                case '#':
                    if (!*p) {
                        p = nextword();
                        g_103f9898 = p;
                    }
                    substr(entry, p, (int)q);
                    return entry->code;
                case '*':
                    if (!*p || !tailmatch(q, p, (int)q))
                        break;
                    substr(entry, p, (int)q);
                    return entry->code;
                default:
                    if (*q++ == *p++)
                        continue;
                    break;
                    }
                    break;
                }
                break;
            }
        }
    }
    return 0;
}
