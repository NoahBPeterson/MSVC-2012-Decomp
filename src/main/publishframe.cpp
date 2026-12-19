// Publishes frame metrics from the current function into BottomUpInformation.
struct tagFUNC {
    char pad_00[0x6c];
    int field_6c; // 0x6c
    int field_70; // 0x70
};

class BottomUpInformation {
public:
    char pad_00[0x30];
    int field_30; // 0x30
    int field_34; // 0x34

    void PublishFrame();

private:
    bool CanWriteRealValue();
};

extern __declspec(thread) tagFUNC *tls_dccc;

// @ 0x1004f610 open 83% other: whole body; original relies on LTCG keeping ecx intact across CanWriteRealValue (omits mov ecx, esi before the second call)
void BottomUpInformation::PublishFrame()
{
    if (CanWriteRealValue())
        field_34 = tls_dccc->field_6c;
    if (CanWriteRealValue())
        field_30 = tls_dccc->field_70;
}
