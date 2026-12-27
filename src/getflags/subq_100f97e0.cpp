// build: /Zc:wchar_t-
// getflags: command-line cracking for the back end.
// @ 0x100f97e0 forced 0,26,40,55,56,41,42,43,44,1,2,3,4,5,6,7,8,17,18,19,20,21,9,10,11,14,12,13,15,27,38,39,45,16,22/46,47,48,49,53,50,51,30,23,52,36,25,54,24,28,29,31,32,33,34,35,37; conv ?tailsubstr@@YIHPBG0H@Z dead=2; order 5 3 < 1
typedef unsigned short WChar;

struct cmdtab {
    const WChar *m_name;    // 0
    void *m_target;         // 4
    char m_ret;             // 8
    unsigned char m_kind;   // 9
    unsigned short m_pad;   // a
};

struct letter {
    int ch;                 // 0
    int kind;               // 4
    void *target;           // 8
};

struct subentry {
    const WChar *name;      // 0
    int field_4;            // 4
    int *target;            // 8
    int value;              // c
};

struct s_list {
    int count;              // 0
    void *items[200];       // 4
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103f9894;

int __fastcall tailsubstr(const WChar *a, const WChar *b, int);
int __fastcall getnumber(const WChar *text);
WChar *__fastcall p2wcsdup(const WChar *s);
__declspec(noreturn) void __cdecl fatal(int, ...);
__declspec(noreturn) void __fastcall assert(const WChar *file, int line);
extern "C" unsigned __cdecl wcslen(const WChar *);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(wcslen, _ReadWriteBarrier)

void __fastcall substr(const cmdtab *e, const WChar *arg, int)
{
    // Three parts, not one switch: the original tests for 0x23 first.
    int kind = e->m_kind;
    if (kind == 0x23) {
        WChar flag = *arg;
        if (flag == 0)
            return;
        for (;;) {
            letter *row = (letter *)e->m_target;
            for (; row->ch != 0; row++) {
                if (flag == (char)row->ch) {
                    switch (row->kind) {
                    case 1:
                        *(int *)row->target = 1;
                        break;
                    case 5:
                        *(int *)row->target = 0;
                        break;
                    case 0x24:
                        *(int *)row->target = getnumber(arg);
                        while (*arg >= '0' && *arg <= '9')
                            arg++;
                        arg--;
                        break;
                    default:
                        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\getflags.c", 0xf8);
                    }
                    break;
                }
            }
            if (row->ch == 0)
                fatal(0x30, *arg, ((WChar *)g_103f9894.value));
            arg++;
            flag = *arg;
            if (flag == 0)
                return;
            _ReadWriteBarrier();        // the original leaves with a je and goes back with a jmp
        }
    } else if (kind > 0x23) {
        switch (kind) {
        case 0x24:
            *(int *)e->m_target = getnumber(arg);
            break;
        case 0x26: {
            s_list *l = (s_list *)e->m_target;
            if (l->count >= 200)
                fatal(0x5e, e->m_name, arg);
            l->items[l->count++] = (void *)arg;
            break;
        }
        case 0x27:
            if (*(int *)e->m_target != 0) {
                WChar *name = p2wcsdup(e->m_name);
                name[wcslen(name) - 1] = 0;
                fatal(0x5d, name, *(int *)e->m_target, arg);
            }
            // volatile: read again, as in case 0x22, whose code the original uses for this.
            *(const WChar **)*(void *const volatile *)&e->m_target = arg;
            break;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\getflags.c", 0x111);
        }
    } else {
        switch (kind) {
        case 1:
            *(int *)e->m_target = 1;
            break;
        case 5:
            *(int *)e->m_target = 0;
            break;
        case 0x22:
            *(const WChar **)e->m_target = arg;
            break;
        case 8: {
            subentry *p = (subentry *)e->m_target;
            while (p->name) {
                if (tailsubstr(p->name, arg, 0)) {
                    if (p->field_4 != 8)
                        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\getflags.c", 0x109);
                    *p->target = p->value;
                    return;
                }
                p++;
            }
            fatal(0x30, *arg, ((WChar *)g_103f9894.value));
        }
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\getflags.c", 0x111);
        }
    }
}
