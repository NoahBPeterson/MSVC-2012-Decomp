// Checking the attributes of an inlinee after canonicalisation.
struct tagFUNC;
class Tuple;

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value_;
public:
    operator T() const { return value_; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern __declspec(thread) int tls_1073c;
void __fastcall PogoInlineWarn(tagFUNC *f, Tuple *t, char *msg);

// @ 0x1017f980 forced 0,6,7,1,2,5/3,4
int __fastcall InlCheckInlineeAttribsPostCanon(tagFUNC *f, Tuple *t, int a, int b)
{
    if (a == 0 || b == 0)
        return 1;
    if (NoCodeGenPass == 0 && tls_1073c == 2)
        PogoInlineWarn(f, t, "EH/UDT conflict");
    return 0;
}
