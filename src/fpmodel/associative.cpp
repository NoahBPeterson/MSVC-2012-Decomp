// fpmodel.obj: which tuple operations stay associative under the floating-point model.

enum FPMOperation { FPM_OPERATION_UNKNOWN = 0 };

unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);

// Whether a tuple operation of the given opcode is associative: a couple of opcodes defer to the operation
// gate, the rest follow the opcode ranges.
// @ 0x101a60a0 forced 0,1,8,2,3,4,5,6,7,9
unsigned char __fastcall FPMIsTupAssociative(unsigned long opcode)
{
    if (opcode == 0x52c || opcode == 0x52e)
        return FPMOperationIsAllowed((FPMOperation)1);
    if (opcode <= 0x530)
        return 0;
    if (opcode > 0x533) {
        if (opcode <= 0x53e)
            return 0;
        if (opcode > 0x540)
            return 0;
    }
    return 1;
}
