#include "Debug.h"

#define SPI_LEVEL_DEBUGGING

SChar8 PC_Debug_Buffer(UChar8* Buf, UInt16 BufLen) {
    UChar8 buff[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

    putsUART2((UInt16 *) "\r\n");
    UInt16 i = 0;
    for (i = 0; i < BufLen; i++) {
        if (i % 8 == 0)
            putsUART2((UInt16 *) "  ");
        if (i % 16 == 0)
            putsUART2((UInt16 *) "\r\n");

        sprintf((Char8*) buff, (Char8*) "0x%2.2X ", Buf[i]);
        putsUART2((UInt16*) buff);
    }
    putsUART2((UInt16 *) "\r\n");
    return 0;
}

SChar8 PC_Debug(UInt16 Value, UInt16* Text) {
    putsUART2((UInt16 *) "\r\n");
    putsUART2(Text);

    if (Value == 0x0D0A || Value == 0x0A0D) return 0;

    UInt16 crlcount = 0;
    Char8 buf[32];
    UChar8 bufferlen = 32;
    while (crlcount < bufferlen) {
        buf[crlcount++] = '\0';
    }
    //    sprintf(buf, "\r\n\tRegNo:%4.4X\tReturn:%4.4X\n\r", Reg & 0x7FFF, value);
    sprintf(buf, " %2.2X", Value);
    putsUART2((UInt16 *) buf);
    return 0;
}

SChar8 PC_Debug_SPI_Level(UInt16 Value, UInt16* Text) {



#ifdef SPI_LEVEL_DEBUGGING
    putsUART2((UInt16 *) "\r\n");
    putsUART2(Text);

    if (Value == 0x0D0A || Value == 0x0A0D) return 0;
    UInt16 crlcount = 0;
    Char8 buf[32];
    UChar8 bufferlen = 32;

    while (crlcount < bufferlen) {
        buf[crlcount++] = '\0';
    }
    //    sprintf(buf, "\r\n\tRegNo:%4.4X\tReturn:%4.4X\n\r", Reg & 0x7FFF, value);
    sprintf(buf, " %2.2X", Value);
    putsUART2((UInt16 *) buf);
#endif


    return 0;
}
