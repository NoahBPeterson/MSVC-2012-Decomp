// Notes which instruction set extensions may be used, and the name of the option for them.
enum tagCPUIDENUM { CPUID_NONE };
class ArchExtensionSupport {
    bool field_0;
    bool field_1;
    bool field_2;
    bool field_3;
    bool field_4;
    bool field_5;
    const char *name;
public:
    void SetArchSupport(tagCPUIDENUM arch, unsigned);
};
// @ 0x100f99a0 forced 0,1,2,3,4,8,10/5,6,7,9
void ArchExtensionSupport::SetArchSupport(tagCPUIDENUM arch, unsigned)
{
    field_1 = false;
    field_2 = false;
    field_3 = false;
    field_4 = false;
    switch ((int)arch) {
    case 0:
        field_0 = true;
        name = "IA32";
        break;
    case 2:
    case 3:
        field_1 = true;
        name = "SSE";
        break;
    case 5:
        field_3 = true;
        field_2 = true;
        field_1 = true;
        name = "SSE42";
        break;
    case 7:
        field_4 = true;
        field_3 = true;
        field_2 = true;
        field_1 = true;
        name = "AVX";
        break;
    default:
        field_2 = true;
        field_1 = true;
        name = "SSE2";
        break;
    }
    field_5 = true;
}
