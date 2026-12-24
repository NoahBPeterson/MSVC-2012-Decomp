// The exception handler that _SEH_prolog4 installs: hands the module's cookie to the shared one in the runtime DLL.

struct ExceptionRecord;
struct RegistrationRecord;
struct ThreadContext;

extern "C" {
extern unsigned __security_cookie;
void __fastcall __security_check_cookie(unsigned cookie);
int __cdecl _except_handler4_common(unsigned *cookie, void (__fastcall *check)(unsigned), ExceptionRecord *record,
                                    RegistrationRecord *frame, ThreadContext *context, void *dispatcher);

// @ 0x101b5a09 exact
int __cdecl _except_handler4(ExceptionRecord *record, RegistrationRecord *frame, ThreadContext *context,
                             void *dispatcher)
{
    return _except_handler4_common(&__security_cookie, __security_check_cookie, record, frame, context, dispatcher);
}
}
