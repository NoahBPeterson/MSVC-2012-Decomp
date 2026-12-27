// The filter used by the COM wrappers in utccom: decide whether an SEH exception is worth reporting.
struct _EXCEPTION_POINTERS;
extern int g_10304a2c;              // AbortInProgress
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e777c;              // DontTrapExceptions
extern int __tls_index;
extern __declspec(thread) int tls_dcac;
void __fastcall DisplayExceptionInformation(unsigned long, _EXCEPTION_POINTERS *);

// @ 0x10224380 exact
int __fastcall ComExceptFilter(unsigned long code, _EXCEPTION_POINTERS *info)
{
    if (g_10304a2c && code == 0xe06d5032)
        return 1;
    if (code == 0x80000003 || code == 0xe06d5032)
        return 0;
    if (!g_103e777c.value) {
        tls_dcac = 0;
        DisplayExceptionInformation(code, info);
        return code != 0xc0000005;
    }
    return 0;
}
