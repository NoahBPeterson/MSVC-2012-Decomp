// Resets line-number tracking state when neither flag prevents it.
extern __declspec(thread) int tls_6a8;
extern __declspec(thread) int tls_dd30;
extern __declspec(thread) int tls_11538;
extern __declspec(thread) int tls_1153c;
extern __declspec(thread) int tls_11540;
extern __declspec(thread) int tls_11544;
extern __declspec(thread) int tls_11548;
extern __declspec(thread) int tls_1154c;
extern __declspec(thread) int tls_11554;

// @ 0x10194ed0 exact
void __fastcall LinResetInfo()
{
    if (!tls_dd30 && !tls_6a8) {
        tls_1153c = 0;
        tls_11538 = 0;
        tls_11548 = 0;
        tls_11554 = 0;
    }
    tls_11540 = 0;
    tls_1154c = 0;
    tls_11544 = 1;
}
