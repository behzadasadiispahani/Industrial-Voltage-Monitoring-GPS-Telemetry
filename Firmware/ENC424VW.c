#include "ENC424VW.h"

/////////////////////////EGPDATA , EGPRDPT, EGPWRPT/////////////////////////////

SChar8 ENC424VWWriteSRAM_EGPDATA(UChar8* Buf, UInt16 BufLen) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Write EGPDATA ");
#endif
    PIC30FSPIWriteNByte(0x2A, Buf, BufLen);
    return 0;
}

SChar8 ENC424VWReadSRAM_EGPDATA(UChar8* Buf, UInt16 BufLen) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Read EGPDATA ");
#endif
    PIC30FSPIReadNByte(0x28, Buf, BufLen);
    //    PC_Debug(BufLen, (UInt16*) "TX Buff Len is ");
    //    PC_Debug(0x0D0A, (UInt16*) "TX Buff is ");
    //    PC_Debug_Buffer(Buf, BufLen);
    //    PC_Debug(0x0D0A, (UInt16*) "\r\n");
    //    PC_Debug(0x0D0A, (UInt16*) "\r\n");
    return 0;
}

SChar8 ENC424VWWriteSRAM_GeneralBufReadPT(UInt16 Value) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Write EGPRDPT ");
#endif
    PIC30FSPIWriteTwoByte(0x60, Value);
    return 0;
}

SChar8 ENC424VWReadSRAM_GeneralBufReadPT(UInt16* RetVal) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Read EGPRDPT ");
#endif

    PIC30FSPIReadTwoByte(0x62, RetVal); //Test it

#ifdef ENC_DEBUG
    PC_Debug(*RetVal, (UInt16*) "R EGPRDPT is ");
#endif

    return 0;
}

SChar8 ENC424VWWriteSRAM_GeneralBufWritePT(UInt16 Value) {
#ifdef ENC_DEBUG
    PC_Debug(Value, (UInt16*) "Write EGPWRPT ");
#endif

    PIC30FSPIWriteTwoByte(0x6C, Value);
    return 0;
}

SChar8 ENC424VWReadSRAM_GeneralBufWritePT(UInt16* RetVal) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Read EGPWRPT ");
#endif

    PIC30FSPIReadTwoByte(0x6E, RetVal); //Test it

#ifdef ENC_DEBUG
    PC_Debug(*RetVal, (UInt16*) "R EGPWRPT is ");
#endif
    return 0;
}

/////////////////////////ERXDATA , ERXRDPT, ERXWRPT/////////////////////////////

SChar8 ENC424VWWriteSRAM_ERXDATA(UChar8* Buf, UInt16 BufLen) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Write ERXDATA ");
#endif

    PIC30FSPIWriteNByte(0x2E, Buf, BufLen);
    return 0;
}

SChar8 ENC424VWReadSRAM_ERXDATA(UChar8* Buf, UInt16 BufLen) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Read ERXDATA ");
#endif

    PIC30FSPIReadNByte(0x2C, Buf, BufLen);

#ifdef ENC_DEBUG
    //    PC_Debug(BufLen, (UInt16*) "RX Buff Len is ");
    //    PC_Debug(0x0D0A, (UInt16*) "RX Buff is ");
    //    PC_Debug_Buffer(Buf, BufLen);
    //    PC_Debug(0x0D0A, (UInt16*) "\r\n");
    //    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif
    return 0;
}

SChar8 ENC424VWWriteSRAM_RXBufReadPT(UInt16 Value) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Write ERXRDPT ");
#endif

    PIC30FSPIWriteTwoByte(0x64, Value);
    return 0;
}

SChar8 ENC424VWReadSRAM_RXBufReadPT(UInt16* RetVal) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Read ERXRDPT ");
#endif

    PIC30FSPIReadTwoByte(0x66, RetVal); //Test it

#ifdef ENC_DEBUG
    PC_Debug(*RetVal, (UInt16*) "R ERXRDPT is ");
#endif

    return 0;
}

SChar8 ENC424VWWriteSRAM_RXBufWritePT(UInt16 Value) {
#ifdef ENC_DEBUG
    PC_Debug(Value, (UInt16*) "Write ERXWRPT ");
#endif

    PIC30FSPIWriteTwoByte(0x70, Value);
    return 0;
}

SChar8 ENC424VWReadSRAM_RXBufWritePT(UInt16* RetVal) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Read ERXWRPT ");
#endif

    PIC30FSPIReadTwoByte(0x72, RetVal); //Test it

#ifdef ENC_DEBUG
    PC_Debug(*RetVal, (UInt16*) "R ERXWRPT is ");
#endif

    return 0;
}

/////////////////////////EUDADATA , EUDARDPT, EUDAWRPT//////////////////////////

SChar8 ENC424VWWriteSRAM_EUDADATA(UChar8* Buf, UInt16 BufLen) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Write EUDADATA ");
#endif

    PIC30FSPIWriteNByte(0x32, Buf, BufLen);
    return 0;
}

SChar8 ENC424VWReadSRAM_EUDADATA(UChar8* Buf, UInt16 BufLen) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Read EUDADATA ");
#endif

    PIC30FSPIReadNByte(0x30, Buf, BufLen);

#ifdef ENC_DEBUG
    PC_Debug(BufLen, (UInt16*) "EUDA Buff Len is ");
    PC_Debug(0x0D0A, (UInt16*) "EUDA Buff is ");
    PC_Debug_Buffer(Buf, BufLen);
    PC_Debug(0x0D0A, (UInt16*) "\r\n");
    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif
    return 0;
}

SChar8 ENC424VWWriteSRAM_UDABufReadPT(UInt16 Value) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Write EUDARDPT ");
#endif

    PIC30FSPIWriteTwoByte(0x68, Value);
    return 0;
}

SChar8 ENC424VWReadSRAM_UDABufReadPT(UInt16* RetVal) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Read EUDARDPT ");
#endif

    PIC30FSPIReadTwoByte(0x6A, RetVal); //Test it

#ifdef ENC_DEBUG
    PC_Debug(*RetVal, (UInt16*) "R EUDARDPT is ");
#endif
    return 0;
}

SChar8 ENC424VWWriteSRAM_UDABufWritePT(UInt16 Value) {
#ifdef ENC_DEBUG
    PC_Debug(Value, (UInt16*) "Write EUDAWRPT ");
#endif

    PIC30FSPIWriteTwoByte(0x74, Value);
    return 0;
}

SChar8 ENC424VWReadSRAM_UDABufWritePT(UInt16* RetVal) {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Read EUDAWRPT ");
#endif

    PIC30FSPIReadTwoByte(0x76, RetVal); //Test it

#ifdef ENC_DEBUG
    PC_Debug(*RetVal, (UInt16*) "R EUDAWRPT is ");
#endif
    return 0;
}



