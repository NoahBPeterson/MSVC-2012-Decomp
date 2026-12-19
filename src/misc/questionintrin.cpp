// Converts a ternary question tuple into an intrinsic call when enabled.
class Tuple;

class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    T value;
};

int __fastcall InDPStubProcessing();
int __fastcall MscQuestionToAbs(Tuple *t, int flag, Tuple **out);

extern __declspec(thread) int tls_dcf4;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// @ 0x1018ece0 open 84% other: whole body; original relies on LTCG dropping MscQuestionToAbs's unused edx argument (omits saving edx in edi)
int __fastcall MscQuestionToIntrinsic(Tuple *t, int flag, Tuple **out)
{
    if (!InDPStubProcessing() && tls_dcf4 && !FWvmSafe.value)
        return MscQuestionToAbs(t, flag, out) != 0;
    return 0;
}
