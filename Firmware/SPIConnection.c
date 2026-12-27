#include "SPIConnection.h"


/////////////////////////////////////Init SPI///////////////////////////////////
#define ENC_DEBUG

SChar8 PIC30FSPIInit(void) {

    IFS0bits.SPI1IF = 0;
    IEC0bits.SPI1IE = 0;
    IPC2bits.SPI1IP = 0x07;
    //    IPC2 = 0x4447;
    //9.82Mhz at 29.48Mhz Fosc,Prescale 3:1
    SPI1CON = 0x0537; //16bit
    //        SPI1CON = 0x013B; //8bit

    SPI1STATbits.SPIROV = 0;
    SPI1STAT = 0x8000;

    /////////// Configs for ENC424J600
    //    u16 conf1 = FRAME_ENABLE_OFF & FRAME_SYNC_OUTPUT &
    //            ENABLE_SDO_PIN & SPI_MODE16_ON & SPI_SMP_OFF & //SPI_MODE16_ON
    //            SLAVE_ENABLE_OFF & CLK_POL_ACTIVE_HIGH & SPI_CKE_ON &
    //            MASTER_ENABLE_ON & SEC_PRESCAL_4_1 & PRI_PRESCAL_1_1;
    //
    //    u16 conf2 = SPI_ENABLE & SPI_IDLE_STOP & SPI_RX_OVFLOW;
    //
    //    //    CloseSPI1();
    //    ConfigIntSPI1(SPI_INT_DIS);
    //    OpenSPI1(conf1, conf2);

    return 0; //success
}

/////////////////////////////////////Writer/////////////////////////////////////

void PIC30FSPIWriteOpcode(UChar8 vOpcode) {
#ifdef ENC_DEBUG
    PC_Debug_SPI_Level(vOpcode, (UInt16*) "WriteOpcode CMD ");
#endif

    SPI1STATbits.SPIROV = 0;
    LATDbits.LATD2 = 0; //CS high active
    __delay32(MinDelay12Cycles); // 750nSec

    dummy = SPI1BUF;
    SPI1STATbits.SPIROV = 0;
    SPI1BUF = ((UInt16) vOpcode) << 8;
    while (SPI1STATbits.SPITBF); // wait to write compelet
    dummy = SPI1BUF;

    __delay32(400); // 750nSec
    LATDbits.LATD2 = 1;
    __delay32(MinDelay12Cycles); // 750nSec
}

void PIC30FSPIWriteAByte(UChar8 vOpcode, UChar8 wData) {
#ifdef ENC_DEBUG
    PC_Debug_SPI_Level(vOpcode, (UInt16*) "Write8 CMD ");
#endif
    //    PC_Debug_SPI_Level((((UInt16) vOpcode) << 8) | wData, (UInt16*) "Write8 wData[0] ");
    SPI1STATbits.SPIROV = 0;
    LATDbits.LATD2 = 0; //CS high active
    __delay32(MinDelay12Cycles); // 750nSec

    //    PC_Debug_SPI_Level((((UInt16) vOpcode) << 8) | ((UChar8*) & wData)[0], (UInt16*) "Write16 opcode|wData[0] ");
    dummy = SPI1BUF;
    SPI1STATbits.SPIROV = 0;
    SPI1BUF = (((UInt16) vOpcode) << 8) | wData;
    while (SPI1STATbits.SPITBF); // wait to write compelet
    dummy = SPI1BUF;
    //    SPI1BUF = ((UChar8*) & wData)[0];
    //    while (SPI1STATbits.SPITBF); // wait to write compelet
    //    dummy = SPI1BUF;
    __delay32(400); // 750nSec
    LATDbits.LATD2 = 1;
    __delay32(MinDelay12Cycles); // 750nSec

}

void PIC30FSPIWriteTwoByte(UChar8 vOpcode, UInt16 wData) {
#ifdef ENC_DEBUG
    PC_Debug_SPI_Level(vOpcode, (UInt16*) "Write16 CMD ");
#endif

    SPI1STATbits.SPIROV = 0;
    LATDbits.LATD2 = 0; //CS high active
    __delay32(MinDelay12Cycles); // 750nSec

    //    PC_Debug_SPI_Level((((UInt16) vOpcode) << 8) | ((UChar8*) & wData)[0], (UInt16*) "Write16 opcode|wData[0] ");
    dummy = SPI1BUF;
    SPI1STATbits.SPIROV = 0;
    SPI1BUF = (((UInt16) vOpcode) << 8) | ((UChar8*) & wData)[0];
    while (SPI1STATbits.SPITBF); // wait to write compelet
    dummy = SPI1BUF;
    //    SPI1BUF = ((UChar8*) & wData)[0];
    //    PC_Debug_SPI_Level(((UChar8*) & wData)[0], (UInt16*) "Write16 wData[0] ");
    //    while (SPI1STATbits.SPITBF); // wait to write compelet
    //    dummy = SPI1BUF;
    SPI1BUF = ((UInt16) ((UChar8*) & wData)[1]) << 8;
    //    PC_Debug_SPI_Level(((UChar8*) & wData)[1], (UInt16*) "Write16        wData[1] ");
    while (SPI1STATbits.SPITBF); // wait to write compelet
    dummy = SPI1BUF;

    __delay32(400); // 750nSec
    LATDbits.LATD2 = 1;
    __delay32(MinDelay12Cycles); // 750nSec

}

void PIC30FSPIWriteThreeByte(UChar8 vOpcode, UInt32 dwData) {
#ifdef ENC_DEBUG
    PC_Debug_SPI_Level(vOpcode, (UInt16*) "Write32 CMD ");
#endif

    SPI1STATbits.SPIROV = 0;
    LATDbits.LATD2 = 0; //CS high active
    __delay32(MinDelay12Cycles); // 750nSec

    dummy = SPI1BUF;
    SPI1STATbits.SPIROV = 0;
    SPI1BUF = (((UInt16) vOpcode) << 8) | ((UChar8*) & dwData)[0];
    while (SPI1STATbits.SPITBF); // wait to write compelet
    dummy = SPI1BUF;
    //    SPI1BUF = ((UChar8*) & dwData)[0];
    //    while (SPI1STATbits.SPITBF); // wait to write compelet
    //    dummy = SPI1BUF;
    SPI1BUF = (((UInt16) ((UChar8*) & dwData)[1])) << 8 | ((UChar8*) & dwData)[2];
    while (SPI1STATbits.SPITBF); // wait to write compelet
    dummy = SPI1BUF;
    //    SPI1BUF = ((UChar8*) & dwData)[2];
    //    while (SPI1STATbits.SPITBF); // wait to write compelet
    //    dummy = SPI1BUF;

    __delay32(400); // 750nSec
    LATDbits.LATD2 = 1;
    __delay32(MinDelay12Cycles); // 750nSec

}

/**
 * For writing More than 3 byte, use odd buffer
 * @param vOpcode
 * @param vData
 * @param wDataLen
 */
void PIC30FSPIWriteNByte(UChar8 vOpcode, UChar8* vData, UInt16 vDataLen) {
    if (vDataLen < 2)return;
    vDataLen /= 2;

#ifdef ENC_DEBUG
    PC_Debug_SPI_Level(vOpcode, (UInt16*) "WriteN CMD ");
#endif

    SPI1STATbits.SPIROV = 0;
    LATDbits.LATD2 = 0; //CS high active
    __delay32(MinDelay12Cycles); // 750nSec

    dummy = SPI1BUF;
    SPI1STATbits.SPIROV = 0;
    dummy = (((UInt16) vOpcode) << 8) | ((UChar8*) vData)[0];
    //    PC_Debug_SPI_Level(dummy, (UInt16*) "WriteN d ");
    SPI1BUF = dummy;
    while (SPI1STATbits.SPITBF); // wait to write compelet
    dummy = SPI1BUF;
    vData++;
    while (--vDataLen) {

        dummy = ((UInt16) (((UChar8*) vData)[0])) << 8 | ((UChar8*) vData)[1];
        SPI1BUF = dummy;
        //        PC_Debug_SPI_Level(dummy, (UInt16*) "WriteN d ");

        while (SPI1STATbits.SPITBF); // wait to write compelet
        dummy = SPI1BUF;
        vData += 2;
    }
    dummy = ((UInt16) (((UChar8*) vData)[0])) << 8 | 0x00;
    SPI1BUF = dummy;

    __delay32(400); // 750nSec
    LATDbits.LATD2 = 1;
    __delay32(MinDelay12Cycles); // 750nSec

}

/////////////////////////////////////Reader/////////////////////////////////////

void PIC30FSPIReadAByte(UChar8 vOpcode, UChar8* vData) {
#ifdef ENC_DEBUG
    PC_Debug_SPI_Level(((UInt16) vOpcode) << 8, (UInt16*) "Read8 CMD ");
#endif

    SPI1STATbits.SPIROV = 0;
    dummy = 0;
    LATDbits.LATD2 = 0; //CS high active
    __delay32(MinDelay12Cycles); // 750nSec

    dummy = SPI1BUF;
    SPI1STATbits.SPIROV = 0;
    SPI1BUF = ((UInt16) vOpcode) << 8;
    __delay_us(2);
    while (SPI1STATbits.SPITBF); // wait to write compelet
    while (!SPI1STATbits.SPIRBF); // wait to Read compelet
    dummy = SPI1BUF;
    SPI1STATbits.SPIROV = 0;
    //    Debugging...
    //        PC_Debug_SPI_Level(dummy >> 8, (UInt16*) "Read8 dummy ");
    //        PC_Debug_SPI_Level((UChar8) dummy, (UInt16*) "Read8 dummy ");

    dummy = SPI1BUF;
    *vData = (UChar8) dummy;
    //    PC_Debug_SPI_Level(dummy >> 8, (UInt16*) "Read8 d ");
    //    PC_Debug_SPI_Level((UChar8) dummy, (UInt16*) "Read8 d ");

    __delay32(400); // 750nSec
    LATDbits.LATD2 = 1;
    __delay32(MinDelay12Cycles); // 750nSec

    //    PC_Debug_SPI_Level(*vData, (UInt16*) "Read8 Data ");
}

void PIC30FSPIReadTwoByte(UChar8 vOpcode, UInt16* vData) {
#ifdef ENC_DEBUG
    PC_Debug_SPI_Level(((UInt16) vOpcode) << 8, (UInt16*) "Read16 CMD ");
#endif

    SPI1STATbits.SPIROV = 0;
    dummy = 0;
    LATDbits.LATD2 = 0; //CS high active
    __delay32(MinDelay12Cycles); // 750nSec

    dummy = SPI1BUF;
    SPI1STATbits.SPIROV = 0;
    SPI1BUF = ((UInt16) vOpcode) << 8;
    __delay_us(2);
    while (SPI1STATbits.SPITBF); // wait to write compelet
    while (!SPI1STATbits.SPIRBF); // wait to Read compelet
    dummy = SPI1BUF;
    SPI1STATbits.SPIROV = 0;
    //    Debugging...
    //    PC_Debug_SPI_Level(dummy >> 8, (UInt16*) "Read16 dummy ");
    //    PC_Debug_SPI_Level((UChar8) dummy, (UInt16*) "Read16 dummy ");


    dummy = SPI1BUF;
    *vData = (UInt16) dummy;
    //    PC_Debug_SPI_Level(dummy >> 8, (UInt16*) "Read16 d ");
    //    PC_Debug_SPI_Level((UChar8) dummy, (UInt16*) "Read16 d ");

    SPI1BUF = 0x0000;
    __delay_us(2);
    while (SPI1STATbits.SPITBF); // wait to write compelet
    while (!SPI1STATbits.SPIRBF); // wait to Read compelet
    SPI1STATbits.SPIROV = 0;
    dummy = SPI1BUF;
    *vData |= dummy & 0xFF00;
    //    PC_Debug_SPI_Level(dummy >> 8, (UInt16*) "Read16 d ");
    //    PC_Debug_SPI_Level((UChar8) dummy, (UInt16*) "Read16 d ");


    __delay32(400); // 750nSec
    LATDbits.LATD2 = 1;
    __delay32(MinDelay12Cycles); // 750nSec

    //    PC_Debug_SPI_Level(*vData, (UInt16*) "Read16 Data ");
}

void PIC30FSPIReadNByte(UChar8 vOpcode, UChar8* vData, UInt16 vDataLen) {
    if (vDataLen < 2)return;
    vDataLen--;
    UChar8 odd = vDataLen % 2;
    vDataLen /= 2;

#ifdef ENC_DEBUG
    PC_Debug_SPI_Level(((UInt16) vOpcode) << 8 | vOpcode, (UInt16*) "ReadN CMD ");
#endif

    SPI1STATbits.SPIROV = 0;
    dummy = 0;
    LATDbits.LATD2 = 0; //CS high active
    __delay32(MinDelay12Cycles); // 750nSec

    dummy = SPI1BUF;
    SPI1STATbits.SPIROV = 0;
    SPI1BUF = ((UInt16) vOpcode) << 8 | vOpcode;
    __delay_us(2);
    while (SPI1STATbits.SPITBF); // wait to write compelet
    while (!SPI1STATbits.SPIRBF); // wait to Read compelet
    dummy = SPI1BUF;
    SPI1STATbits.SPIROV = 0;
    //    Debugging...
    //    PC_Debug_SPI_Level(dummy >> 8, (UInt16*) "ReadN dummy ");
    //    PC_Debug_SPI_Level((UChar8) dummy, (UInt16*) "ReadN dummy ");

    dummy = SPI1BUF;
    //    *vData++ = (UChar8) (dummy >> 8);
    //    PC_Debug_SPI_Level(dummy >> 8, (UInt16*) "ReadN d ");
    *vData++ = (UChar8) dummy;
    //    PC_Debug_SPI_Level((UChar8) dummy, (UInt16*) "ReadN d ");

    SPI1BUF = 0x0000;
    __delay_us(2);
    while (SPI1STATbits.SPITBF); // wait to write compelet
    while (!SPI1STATbits.SPIRBF); // wait to Read compelet

    SPI1STATbits.SPIROV = 0;
    while (vDataLen--) {
        dummy = SPI1BUF;
        *vData++ = (UChar8) (dummy >> 8);
        *vData++ = (UChar8) dummy;
        //        PC_Debug_SPI_Level(dummy >> 8, (UInt16*) "ReadN d ");
        //        PC_Debug_SPI_Level((UChar8) dummy, (UInt16*) "ReadN d ");
        SPI1BUF = 0x0000;
        __delay_us(2);
        while (SPI1STATbits.SPITBF); // wait to write compelet
        while (!SPI1STATbits.SPIRBF); // wait to Read compelet

        SPI1STATbits.SPIROV = 0;
    }
    if (odd) {
        //read one more byte
        dummy = SPI1BUF;
        *vData++ = (UChar8) (dummy >> 8);
        //        PC_Debug_SPI_Level(dummy >> 8, (UInt16*) "ReadN d ");
    }

    __delay32(400); // 750nSec
    LATDbits.LATD2 = 1;
    __delay32(MinDelay12Cycles); // 750nSec
}

